/* ============================================================
 * bas2c — BASIC (fine '80 / inizi '90) -> C leggibile
 * FASE 1 (console): REM  LET/=  PRINT  GOTO  IF..THEN n  END
 * Uso:  bas2c input.bas -o output.c
 * ============================================================ */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <stdarg.h>

#define MAXLINES 8192
#define MAXLINE  2048
#define MAXVARS  1024
#define MAXBODY  (1<<20)

typedef struct { long num; char text[MAXLINE]; } Line;
typedef struct { char name[64]; int is_str; } Var;

static Line lines[MAXLINES]; 
static int nlines=0;
static char* _bas_data[4096];
static int _bas_data_count=0;
static int _bas_data_idx=0;

static Var  vars[MAXVARS];   static int nvars=0;
#define MAXARRAYS 64
typedef struct { char name[64]; long size; } ArrDef;
static ArrDef arrays[MAXARRAYS]; static int narrays=0;
#define MAXDEFFN 32
typedef struct { char name[64]; char params[8][64]; int nparams; char body[8192]; } DefFn;
static DefFn defns[MAXDEFFN]; static int ndefns=0;
static char defparams[8][64]; static int ndefparams=0;
static int find_deffn(const char*nm){ for(int i=0;i<ndefns;i++) if(!strcasecmp(defns[i].name,nm)) return i; return -1; }
static int find_array(const char*nm){ for(int i=0;i<narrays;i++) if(!strcasecmp(arrays[i].name,nm)) return i; return -1; }
static void add_array(const char*nm,long sz){
  if(find_array(nm)>=0)return;
  if(narrays>=MAXARRAYS){ fprintf(stderr,"troppi array\n"); exit(1); }
  strcpy(arrays[narrays].name,nm); arrays[narrays].size=sz; narrays++;
}
static char body[MAXBODY];   static int blen=0;
static char expb[MAXLINE*4];
static const char *P; static int etype;
static int cur_i=0;
#define MAXLOOP 256
static struct { char var[64]; int id; } lstack[MAXLOOP]; static int lsp=0;
static int loop_idc=0;
#define MAXWHILE 64
static struct { int id; } wstack[MAXWHILE]; static int wsp=0;
static int while_idc=0;
#define MAXIF 64
static struct { int ifline, elseline, endline; } ifblk[MAXIF];
static int nifblk=0;

static void bemit(const char*s){ size_t n=strlen(s);
  if(blen+(int)n<MAXBODY){ memcpy(body+blen,s,n); blen+=(int)n; body[blen]=0; } }
static void bemif(const char*fmt,...){ char t[MAXLINE*2]; va_list ap;
  va_start(ap,fmt); vsnprintf(t,sizeof t,fmt,ap); va_end(ap); bemit(t); }

static int  findline(long n){ for(int i=0;i<nlines;i++) if(lines[i].num==n) return i; return -1; }
static Var* findvar(const char*n){ for(int i=0;i<nvars;i++) if(!strcmp(vars[i].name,n)) return &vars[i]; return NULL; }
static void addvar(const char*n,int s){ if(findvar(n))return;
  if(nvars>=MAXVARS){ fprintf(stderr,"troppe variabili\n"); exit(1);}
  snprintf(vars[nvars].name,sizeof vars[nvars].name,"%s",n); vars[nvars].is_str=s; nvars++; }

static void skipsp(void){ while(*P==' '||*P=='\t') P++; }
static int  is_name_char(int c){ return isalnum(c)||c=='.'||c=='_'; }

/* ---- parser espressioni (precedenza: OR<AND<NOT<cmp<+ -<* /) ---- */
static void parse_or(void); static void parse_and(void); static void parse_not(void);
static void parse_cmp(void); static void parse_add(void); static void parse_mul(void);

static const char*builtin_fn(const char*name){
  if(!strcasecmp(name,"SIN"))return "sin";
  if(!strcasecmp(name,"COS"))return "cos";
  if(!strcasecmp(name,"TAN"))return "tan";
  if(!strcasecmp(name,"ATN"))return "atan";
  if(!strcasecmp(name,"ABS"))return "fabs";
  if(!strcasecmp(name,"SQR"))return "sqrt";
  if(!strcasecmp(name,"EXP"))return "exp";
  if(!strcasecmp(name,"LOG"))return "log";
  if(!strcasecmp(name,"INT"))return "floor";
  return NULL;
}

static void parse_atom(void){
  skipsp();
  if(*P=='"'){ P++; strcat(expb,"\"");
    while(*P && *P!='"'){ char c=*P++;
      if(c=='"'||c=='\\'){ char t[3]={'\\',c,0}; strcat(expb,t); }
      else { char t[2]={c,0}; strcat(expb,t); } }
    if(*P=='"') P++;
    strcat(expb,"\""); etype=1; return; }
  if(isdigit((unsigned char)*P)||*P=='.'){
    while(isdigit((unsigned char)*P)||*P=='.'){ char t[2]={*P++,0}; strcat(expb,t);}
    etype=0; return; }
  if(isalpha((unsigned char)*P)){
    char name[64]; int k=0;
    while(is_name_char(*P)&&k<63) name[k++]=*P++;
    name[k]=0; int s=0;
    if(*P=='$'){ s=1; P++; } else if(*P=='%'){ P++; }
    { int ispar=0; for(int pi=0;pi<ndefparams;pi++) if(!strcasecmp(defparams[pi],name)){ispar=1;break;}
      if(ispar && !s){ strcat(expb,name); etype=0; return; } }
    if(!strcasecmp(name,"RND") && !s){
      const char*q=P; while(*q==' ')q++;
      if(*q=='('){
        int len=strlen(expb);
        P=q+1; parse_or(); skipsp();
        if(*P==')')P++;
        expb[len]=0;
      }
      strcat(expb,"bas_rnd()");
      etype=0; return; }
    { const char*q=P; while(*q==' ')q++;
      if(*q=='('){
        if(s){
          // Funzioni stringa: LEFT$, RIGHT$, MID$, CHR$, SPACE$, STR$
          char funcname[128];
          snprintf(funcname,sizeof(funcname),"%s$",name);
          if(!strcasecmp(funcname,"LEFT$") || !strcasecmp(funcname,"RIGHT$") ||
             !strcasecmp(funcname,"MID$") || !strcasecmp(funcname,"CHR$") ||
             !strcasecmp(funcname,"SPACE$") || !strcasecmp(funcname,"STR$")){
            // È una funzione stringa, salta addvar
          } else {
            addvar(name,s);
            strcat(expb, "s_"); strcat(expb,name); etype=s; return;
          }
        } else if(find_array(name)>=0){
          P=q+1;
          strcat(expb,"a_"); strcat(expb,name); strcat(expb,"[(int)(");
          parse_or(); skipsp();
          if(*P==')')P++;
          strcat(expb,")]");
          etype=0; return; }
        if(!strcasecmp(name,"SGN")){
          P=q+1;
          int st=strlen(expb);
          parse_or(); skipsp();
          if(*P==')')P++;
          char arg[MAXLINE*4]; strcpy(arg,expb+st); expb[st]=0;
          strcat(expb,"(("); strcat(expb,arg); strcat(expb,")>0?1:((");
          strcat(expb,arg); strcat(expb,")<0?-1:0))");
          etype=0; return; }
        { const char*fn=builtin_fn(name);
          if(fn){
            P=q+1;
            strcat(expb,fn); strcat(expb,"(");
            parse_or(); skipsp();
            if(*P==')')P++;
            strcat(expb,")");
            etype=0; return; } }
        if(s){
          // Funzioni stringa
          if(!strcasecmp(name,"LEFT")){
            P=q+1; strcat(expb,"bas_left(");
            parse_or(); skipsp();
            if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
            if(*P==')')P++;
            strcat(expb,")"); etype=1; return; }
          if(!strcasecmp(name,"RIGHT")){
            P=q+1; strcat(expb,"bas_right(");
            parse_or(); skipsp();
            if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
            if(*P==')')P++;
            strcat(expb,")"); etype=1; return; }
          if(!strcasecmp(name,"MID")){
            P=q+1; strcat(expb,"bas_mid(");
            parse_or(); skipsp();
            if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
            if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
            if(*P==')')P++;
            strcat(expb,")"); etype=1; return; }
          if(!strcasecmp(name,"CHR")){
            P=q+1; strcat(expb,"bas_chr(");
            parse_or(); skipsp();
            if(*P==')')P++;
            strcat(expb,")"); etype=1; return; }
          if(!strcasecmp(name,"SPACE")){
            P=q+1; strcat(expb,"bas_space(");
            parse_or(); skipsp();
            if(*P==')')P++;
            strcat(expb,")"); etype=1; return; }
          if(!strcasecmp(name,"STR")){
            P=q+1; strcat(expb,"bas_str(");
            parse_or(); skipsp();
            if(*P==')')P++;
            strcat(expb,")"); etype=1; return; }
        }

          if(!s){
            if(!strcasecmp(name,"LEN")){
              P=q+1; strcat(expb,"bas_len(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=0; return; }
            if(!strcasecmp(name,"ASC")){
              P=q+1; strcat(expb,"bas_asc(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=0; return; }
            if(!strcasecmp(name,"VAL")){
              P=q+1; strcat(expb,"bas_val(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=0; return; }
          }

        { char nms[64]; strcpy(nms,name); int k=strlen(nms);
          if(k>1 && nms[k-1]=='$'){
            nms[k-1]=0;
            if(!strcasecmp(nms,"LEFT")){
              P=q+1; strcat(expb,"bas_str_left(");
              parse_or(); skipsp();
              if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
            if(!strcasecmp(nms,"RIGHT")){
              P=q+1; strcat(expb,"bas_str_right(");
              parse_or(); skipsp();
              if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
            if(!strcasecmp(nms,"MID")){
              P=q+1; strcat(expb,"bas_str_mid(");
              parse_or(); skipsp();
              if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
              if(*P==','){P++;strcat(expb,",");parse_or();skipsp();}
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
            if(!strcasecmp(nms,"CHR")){
              P=q+1; strcat(expb,"bas_str_chr(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
            if(!strcasecmp(nms,"SPACE")){
              P=q+1; strcat(expb,"bas_str_space(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
            if(!strcasecmp(nms,"STR")){
              P=q+1; strcat(expb,"bas_str_str(");
              parse_or(); skipsp();
              if(*P==')')P++;
              strcat(expb,")"); etype=1; return; }
          }
          if(!strcasecmp(name,"LEN")){
            P=q+1; strcat(expb,"bas_str_len(");
            parse_or(); skipsp();
            if(*P==')')P++;
            strcat(expb,")"); etype=0; return; }
          if(!strcasecmp(name,"ASC")){
            P=q+1; strcat(expb,"bas_str_asc(");
            parse_or(); skipsp();
            if(*P==')')P++;
            strcat(expb,")"); etype=0; return; }
          if(!strcasecmp(name,"VAL")){
            P=q+1; strcat(expb,"bas_str_val(");
            parse_or(); skipsp();
            if(*P==')')P++;
            strcat(expb,")"); etype=0; return; }
        }
        { int di=find_deffn(name);
          if(di>=0){
            P=q+1;
            strcat(expb,name); strcat(expb,"(");
            int first=1;
            for(;;){
              skipsp();
              if(*P==')')break;
              if(!first)strcat(expb,",");
              first=0;
              parse_or();
              skipsp();
              if(*P==','){P++;continue;}
              break;
            }
            if(*P==')')P++;
            strcat(expb,")");
            etype=0; return; } }
      } }
    addvar(name,s);
    strcat(expb, s?"s_":"n_"); strcat(expb,name); etype=s; return; }
  if(*P=='('){ P++; strcat(expb,"("); parse_or(); skipsp();
    if(*P==')') P++;
    strcat(expb,")"); return; }
  if(*P=='-'||*P=='+'){ char t[2]={*P++,0}; strcat(expb,t); parse_atom(); return; }
  if(*P){ char t[2]={*P++,0}; strcat(expb,t); } etype=0;
}
static void parse_pow(void){
  int st=strlen(expb);
  parse_atom(); skipsp();
  if(*P=='^'){
    P++;
    char base[MAXLINE*4]; strcpy(base,expb+st); expb[st]=0;
    strcat(expb,"pow(("); strcat(expb,base); strcat(expb,"),");
    parse_pow();
    strcat(expb,")");
  }
}
static void parse_mul(void){ parse_pow(); for(;;){ skipsp();
  if(*P=='*'){P++;strcat(expb,"*");parse_pow();}
  else if(*P=='/'){P++;strcat(expb,"/");parse_pow();}
  else if(!strncasecmp(P,"MOD",3)&&!is_name_char(P[3])){
    P+=3;
    char lhs[MAXLINE*4]; strcpy(lhs,expb); expb[0]=0;
    strcat(expb,"fmod(("); strcat(expb,lhs); strcat(expb,"),");
    parse_pow();
    strcat(expb,")");
  }
  else break; } }
static void parse_add(void){ 
  parse_mul(); 
  for(;;){ skipsp();
    if(*P=='+'){
      int left_is_string=(etype==1);
      P++;
      if(left_is_string){
        // Concatenazione stringhe
        char left[MAXLINE*4];
        strcpy(left,expb);
        expb[0]=0;
        strcat(expb,"bas_concat(");
        strcat(expb,left);
        strcat(expb,",");
        parse_mul();
        strcat(expb,")");
        etype=1;
      } else {
        strcat(expb,"+");
        parse_mul();
      }
    }
    else if(*P=='-'){P++;strcat(expb,"-");parse_mul();}
    else break; 
  } 
}
static void parse_cmp(void){ 
  parse_add(); 
  int was_string=(etype==1);  // cattura DOPO parse_add
  skipsp();
  if(*P=='='||*P=='<'||*P=='>'){ 
    if(was_string && *P=='=' && P[1]!='='){
      // Confronto stringhe con =
      P++;
      char left[MAXLINE*4];
      strcpy(left,expb);
      expb[0]=0;
      strcat(expb,"(strcmp(");
      strcat(expb,left);
      strcat(expb,",");
      parse_add();
      strcat(expb,")==0)");
    } else if(was_string && *P=='<' && P[1]=='>' && P[2]!='='){
      // Confronto stringhe con <>
      P+=2;
      char left[MAXLINE*4];
      strcpy(left,expb);
      expb[0]=0;
      strcat(expb,"(strcmp(");
      strcat(expb,left);
      strcat(expb,",");
      parse_add();
      strcat(expb,")!=0)");
    } else {
      char op[4];
      if(*P=='='){P++;strcpy(op,"==");}
      else if(*P=='<'&&P[1]=='>'){P+=2;strcpy(op,"!=");}
      else if(*P=='<'&&P[1]=='='){P+=2;strcpy(op,"<=");}
      else if(*P=='>'&&P[1]=='='){P+=2;strcpy(op,">=");}
      else if(*P=='<'){P++;strcpy(op,"<");}
      else {P++;strcpy(op,">");}
      strcat(expb,op); 
      parse_add();
    }
    etype=0; 
  } 
}
static void parse_not(void){ skipsp();
  if(!strncasecmp(P,"NOT",3)&&!is_name_char(P[3])){P+=3;strcat(expb,"!");parse_not();etype=0;}
  else parse_cmp(); }
static void parse_and(void){ parse_not(); skipsp();
  while(!strncasecmp(P,"AND",3)&&!is_name_char(P[3])){P+=3;strcat(expb,"&&");parse_not();skipsp();etype=0;} }
static void parse_or(void){ parse_and(); skipsp();
  while(!strncasecmp(P,"OR",2)&&!is_name_char(P[2])){P+=2;strcat(expb,"||");parse_and();skipsp();etype=0;} }
static void parse_expr(void){ expb[0]=0; etype=0; parse_or(); }

static int match_kw(const char*t,const char*kw){ int n=strlen(kw);
  if(strncasecmp(t,kw,n)) return 0;
  char c=t[n];
  return !isalpha((unsigned char)c)&&c!='_'&&c!='$'&&c!='%'; }

static void gen_print(const char*p){
  P=p; int sup=0;
  for(;;){ skipsp();
    if(!*P)break;
    if(*P==';'){ sup=1; P++; continue; }
    if(*P==','){ bemit("  bas_print_tab();\n"); sup=1; P++; continue; }
    parse_expr();
    if(etype==1) bemif("  bas_print_str(%s);\n",expb);
    else         bemif("  bas_print_num(%s);\n",expb);
    sup=0; skipsp();
    if(*P==';'){ sup=1; P++; }
    else if(*P==','){ bemit("  bas_print_tab();\n"); sup=1; P++; }
    else break; }
  if(!sup) bemit("  bas_print_newline();\n");
}

#define MAXLABELS 256
static struct { char name[64]; long line; } labtab[MAXLABELS];
static int nlabels=0;

static long find_label(const char*name){
  for(int i=0;i<nlabels;i++) if(!strcasecmp(labtab[i].name,name)) return labtab[i].line;
  return -1;
}

/* registra le etichette "nome:" e le toglie dal testo della riga */
static void collect_labels(void){
  for(int i=0;i<nlines;i++){
    char*text=lines[i].text;
    if(isalpha((unsigned char)text[0])||text[0]=='_'){
      const char*q=text; char nm[64]; int k=0;
      while(is_name_char(*q)&&k<63)nm[k++]=*q++;
      nm[k]=0;
      if(*q==':'){
        if(nlabels<MAXLABELS){ strcpy(labtab[nlabels].name,nm); labtab[nlabels].line=lines[i].num; nlabels++; }
        q++; while(*q==' '||*q=='\t')q++;
        memmove(text,q,strlen(q)+1);
      }
    }
  }
}

static void next_label(char*buf){
  if(cur_i+1<nlines) sprintf(buf,"L_%ld",lines[cur_i+1].num);
  else strcpy(buf,"L_END");
}

static int parse_point(char*xb,char*yb){
  skipsp();
  if(*P!='(') return -1;
  P++;
  parse_expr(); strcpy(xb,expb); skipsp();
  if(*P!=',') return -1;
  P++;
  parse_expr(); strcpy(yb,expb); skipsp();
  if(*P!=')') return -1;
  P++;
  return 0;
}

static const char*find_else(const char*s){
  int inq=0;
  for(const char*p=s;*p;p++){
    if(*p=='"')inq=!inq;
    if(!inq && (p==s||!is_name_char(p[-1])) && match_kw(p,"ELSE"))return p;
  }
  return NULL;
}

/* emette il C di uno statement singolo (ramo IF), senza etichetta di riga */
static void gen_input(const char*t){
  const char*p=t+5; while(*p==' ')p++;
  char prompt[512]="? ";
  if(*p=='"'){
    p++; int k=0;
    while(*p&&*p!='"'&&k<500){ char c=*p++; if(c=='\\'||c=='"')continue; prompt[k++]=c; }
    prompt[k]=0;
    if(*p=='"')p++;
    while(*p==' ')p++;
    if(*p==';'||*p==',')p++;
    while(*p==' ')p++;
  }
  int nv=0;
  for(;;){
    while(*p==' '||*p==',')p++;
    if(!*p)break;
    if(!isalpha((unsigned char)*p))break;
    char name[64]; int k=0;
    while(is_name_char(*p)&&k<63)name[k++]=*p++;
    name[k]=0; int s=0;
    if(*p=='$'){s=1;p++;} else if(*p=='%'){p++;}
    addvar(name,s);
    if(s) bemif("  bas_input_str(\"%s\",s_%s);\n",prompt,name);
    else  bemif("  bas_input_num(\"%s\",&n_%s);\n",prompt,name);
    nv++;
    while(*p==' ')p++;
    if(*p==','){p++;continue;}
    break;
  }
  if(!nv) bemif("  ; /* INPUT malformato: %s */\n",t);
}

static void gen_branch(const char*src,int len){
  char b[MAXLINE];
  if(len>=MAXLINE)len=MAXLINE-1;
  memcpy(b,src,len); b[len]=0;
  char*t=b; while(*t==' '||*t=='\t')t++;
  if(!*t)return;
  if(match_kw(t,"REM")||t[0]=='\''){ bemif("  ; /* %s */\n",t); return; }
  if(match_kw(t,"END")||match_kw(t,"STOP")){ bemit("  goto L_END;\n"); return; }
  if(match_kw(t,"RANDOMIZE")){
    const char*p=t+9; while(*p==' ')p++;
    if(*p){ P=p; parse_expr(); bemif("  bas_randomize(%s);\n",expb); }
    else    bemif("  bas_randomize((double)time(NULL));\n");
    return; }
  if(match_kw(t,"RESTORE")){
    bemif("  _bas_data_idx = 0;\n");
    return; }
  if(match_kw(t,"READ")){
    const char*p=t+4; 
    for(;;){
      while(*p==' '||*p==',')p++;
      if(!*p)break;
      char name[64]; int k=0;
      while(is_name_char(*p)&&k<63) name[k++]=*p++;
      name[k]=0; int s=0;
      if(*p=='$'){s=1;p++;} else if(*p=='%'){p++;}
      addvar(name,s);
      if(s) bemif("  strcpy(s_%s, _bas_data[_bas_data_idx++]);\n", name);
      else  bemif("  n_%s = atof(_bas_data[_bas_data_idx++]);\n", name);
      while(*p==' '||*p==',')p++;
      if(!*p)break;
    }
    return; }
  if(match_kw(t,"RESTORE")){
    bemif("  _bas_data_idx = 0;\n");
    return; }
  if(match_kw(t,"READ")){
    const char*p=t+4; 
    for(;;){
      while(*p==' '||*p==',')p++;
      if(!*p)break;
      char name[64]; int k=0;
      while(is_name_char(*p)&&k<63) name[k++]=*p++;
      name[k]=0; int s=0;
      if(*p=='$'){s=1;p++;} else if(*p=='%'){p++;}
      addvar(name,s);
      if(s) bemif("  strcpy(s_%s, _bas_data[_bas_data_idx++]);\n", name);
      else  bemif("  n_%s = atof(_bas_data[_bas_data_idx++]);\n", name);
      while(*p==' '||*p==',')p++;
      if(!*p)break;
    }
    return; }
  if(match_kw(t,"RESTORE")){
    bemif("  _bas_data_idx = 0;\n");
    return; }
  if(match_kw(t,"READ")){
    const char*p=t+4; 
    for(;;){
      while(*p==' '||*p==',')p++;
      if(!*p)break;
      char name[64]; int k=0;
      while(is_name_char((unsigned char)*p)&&k<63) name[k++]=*p++;
      name[k]=0; int s=0;
      if(*p=='$'){s=1;p++;} else if(*p=='%'){p++;}
      if(s) bemif("  strcpy(s_%s, _bas_data[_bas_data_idx++]);\n", name);
      else  bemif("  n_%s = atof(_bas_data[_bas_data_idx++]);\n", name);
      while(*p==' '||*p==',')p++;
      if(!*p)break;
    }
    return; }
  if(match_kw(t,"INPUT")){
    const char*p=t+5; while(*p==' ')p++;
    char prompt[512]="? ";
    if(*p=='"'){
      p++; int k=0;
      while(*p&&*p!='"'&&k<511) prompt[k++]=*p++;
      prompt[k]=0;
      if(*p=='"') p++;
      while(*p==' ')p++;
      if(*p==';'||*p==',') p++;
      while(*p==' ')p++;
    }
    for(;;){
      while(*p==' '||*p==',')p++;
      if(!*p)break;
      char name[64]; int k=0;
      while(is_name_char(*p)&&k<63) name[k++]=*p++;
      name[k]=0; int s=0;
      if(*p=='$'){s=1;p++;} else if(*p=='%'){p++;}
      addvar(name,s);
      if(s) bemif("  bas_input_str(\"%s\",s_%s);\n",prompt,name);
      else  bemif("  bas_input_num(\"%s\",&n_%s);\n",prompt,name);
      while(*p==' '||*p==',')p++;
      if(!*p)break;
    }
    return; }



  if(match_kw(t,"RETURN")){ bemit("  if(bas_rsp>0) goto *bas_ret[--bas_rsp];\n"); return; }
  if(match_kw(t,"GOTO")||match_kw(t,"GO TO")){
    const char*p=t+(match_kw(t,"GO TO")?5:4);
    while(*p==' ')p++;
    long ln=-1;
    if(isdigit((unsigned char)*p)){ ln=strtol(p,NULL,10); if(findline(ln)<0)ln=-1; }
    else { char nm[64]; int k=0; while(is_name_char(*p)&&k<63)nm[k++]=*p++; nm[k]=0; ln=find_label(nm); }
    if(ln>=0) bemif("  goto L_%ld;\n",ln);
    else      bemif("  /* GOTO non risolto */ goto L_END;\n");
    return; }
  if(match_kw(t,"GOSUB")){
    const char*p=t+5; while(*p==' ')p++;
    long ln=-1;
    if(isdigit((unsigned char)*p)){ ln=strtol(p,NULL,10); if(findline(ln)<0)ln=-1; }
    else { char nm[64]; int k=0; while(is_name_char(*p)&&k<63)nm[k++]=*p++; nm[k]=0; ln=find_label(nm); }
    char nlab[64]; next_label(nlab);
    if(ln>=0) bemif("  bas_ret[bas_rsp++]=&&%s;\n  goto L_%ld;\n",nlab,ln);
    else      bemif("  goto L_END;\n");
    return; }
  if(match_kw(t,"CLS")){ bemit("  bas_cls();\n"); return; }
  if(match_kw(t,"COLOR")){ P=t+5; parse_expr(); bemif("  bas_color((int)(%s));\n",expb); return; }
  if(match_kw(t,"PSET")){
    P=t+4; char xb[MAXLINE*4],yb[MAXLINE*4];
    if(parse_point(xb,yb)==0) bemif("  bas_pset_s((int)(%s),(int)(%s));\n",xb,yb);
    else                      bemif("  ; /* PSET? %s */\n",t);
    return; }
  if(match_kw(t,"LINE")){
    P=t+4; skipsp();
    char x1[MAXLINE*4],y1[MAXLINE*4],x2[MAXLINE*4],y2[MAXLINE*4];
    if(*P=='-'){ P++; skipsp();
      char cc[MAXLINE*4]; cc[0]=0;
      if(parse_point(x2,y2)==0){ skipsp();
        if(*P==','){ P++; parse_expr(); strcpy(cc,expb); }
        if(cc[0]) bemif("  bas_color((int)(%s));\n",cc);
        bemif("  bas_line_rel_s((int)(%s),(int)(%s));\n",x2,y2);
      } else bemif("  ; /* LINE relativa? %s */\n",t);
      return; }
    if(parse_point(x1,y1)==0){ skipsp();
      if(*P=='-'){ P++;
        if(parse_point(x2,y2)==0)
          bemif("  bas_line_s((int)(%s),(int)(%s),(int)(%s),(int)(%s));\n",x1,y1,x2,y2);
        else bemif("  ; /* LINE? %s */\n",t);
      } else bemif("  ; /* LINE? %s */\n",t);
    } else bemif("  ; /* LINE? %s */\n",t);
    return; }
  if(match_kw(t,"CIRCLE")){
    P=t+6; char xb[MAXLINE*4],yb[MAXLINE*4];
    if(parse_point(xb,yb)==0){ skipsp();
      if(*P==','){ P++; parse_expr();
        bemif("  bas_circle_s((int)(%s),(int)(%s),(int)(%s));\n",xb,yb,expb);}
    } else bemif("  ; /* CIRCLE? %s */\n",t);
    return; }
  if(match_kw(t,"PRINT")||t[0]=='?'){ gen_print(t+(t[0]=='?'?1:5)); return; }
  if(match_kw(t,"LET")){ t+=3; while(*t==' ')t++; }
  if(isalpha((unsigned char)*t)){
    const char*p=t; char name[64]; int k=0;
    while(is_name_char(*p)&&k<63)name[k++]=*p++;
    name[k]=0; int is_str=0;
    if(*p=='$'){is_str=1;p++;} else if(*p=='%'){p++;}
    while(*p==' ')p++;
    if(*p=='(' && !is_str && find_array(name)>=0){
      p++; P=p; parse_expr();
      char idx[MAXLINE*4]; strcpy(idx,expb);
      skipsp(); if(*P==')')P++; skipsp();
      if(*P=='='){ P++; parse_expr();
        bemif("  a_%s[(int)(%s)] = (%s);\n",name,idx,expb);
        return; }
      bemif("  ; /* array assignment malformato: %s */\n",t);
      return; }
    if(*p=='('){ bemif("  ; /* TODO array: %s */\n",t); return; }
    if(*p=='='){
      p++; P=p; parse_expr(); addvar(name,is_str);
      if(is_str) bemif("  snprintf(s_%s,sizeof s_%s,\"%%s\",%s);\n",name,name,expb);
      else       bemif("  n_%s = (%s);\n",name,expb);
      return; }
  }
  bemif("  ; /* TODO branch: %s */\n",t);
}

static const char*find_then_kw(const char*t){
  int inq=0;
  for(const char*p=t;*p;p++){
    if(*p=='"')inq=!inq;
    if(!inq && (p==t||!is_name_char(p[-1])) && match_kw(p,"THEN"))return p;
  }
  return NULL;
}
static int is_block_if(const char*t){
  if(!match_kw(t,"IF"))return 0;
  const char*th=find_then_kw(t);
  if(!th)return 0;
  th+=4;
  while(*th==' '||*th=='\t')th++;
  return *th==0;
}
static void scan_ifblock(int start,int*elseIdx,int*endIdx){
  int depth=1; *elseIdx=-1; *endIdx=-1;
  for(int i=start;i<nlines;i++){
    const char*t=lines[i].text;
    while(*t==' '||*t=='\t')t++;
    if(match_kw(t,"END IF")||match_kw(t,"ENDIF")){
      depth--;
      if(depth==0){ *endIdx=i; return; }
    } else if(is_block_if(t)){
      depth++;
    } else if(depth==1 && match_kw(t,"ELSE")){
      if(*elseIdx<0)*elseIdx=i;
    }
  }
}
static int find_else_idx(int li){ for(int j=0;j<nifblk;j++) if(ifblk[j].elseline==li)return j; return -1; }
static int find_end_idx(int li){ for(int j=0;j<nifblk;j++) if(ifblk[j].endline==li)return j; return -1; }

/* ===== rilevatore dialetto ===== */
static char d_name[64]="Generic";
static char d_evidence[1024]="";
static void d_ev(const char*e){
  if(strlen(d_evidence)+strlen(e)+3<sizeof(d_evidence)){
    if(d_evidence[0])strcat(d_evidence,", ");
    strcat(d_evidence,e); } }
static int kw_at(const char*p,const char*kw){
  int len=strlen(kw);
  if(strncasecmp(p,kw,len))return 0;
  char c=p[len];
  if(isalnum((unsigned char)c)||c=='_')return 0;
  return 1; }
static int line_has(const char*line,const char*kw){
  int inq=0;
  for(const char*p=line;*p;p++){
    if(*p=='"'){inq=!inq;continue;}
    if(inq)continue;
    if(!isalpha((unsigned char)*p))continue;
    if(p>line){char pv=p[-1];if(isalnum((unsigned char)pv)||pv=='_')continue;}
    if(kw_at(p,kw))return 1; }
  return 0; }
static void detect_dialect(void){
  int am=0,gw=0,qb=0,cbm=0;
  d_evidence[0]=0;
  int s_window=0,s_palette=0,s_menu=0,s_template=0;
  int s_play=0,s_sound=0,s_call=0,s_locate=0,s_linestep=0;
  int s_sub=0,s_function=0,s_select=0,s_loop=0,s_shared=0;
  int s_sys=0,s_linerel=0,s_screenmulti=0;
  for(int i=0;i<nlines;i++){
    const char*t=lines[i].text;
    while(*t==' '||*t=='\t')t++;
    if(!*t)continue;
    if(kw_at(t,"REM")||*t=='\'')continue;
    if(!s_window&&line_has(t,"WINDOW")){s_window=1;am+=3;d_ev("WINDOW");}
    if(!s_palette&&line_has(t,"PALETTE")){s_palette=1;am+=3;d_ev("PALETTE");}
    if(!s_menu&&line_has(t,"MENU")){s_menu=1;am+=2;d_ev("MENU");}
    if(!s_template&&line_has(t,"TEMPLATE")){s_template=1;am+=3;d_ev("TEMPLATE");}
    if(!s_play&&line_has(t,"PLAY")){s_play=1;gw+=2;d_ev("PLAY");}
    if(!s_sound&&line_has(t,"SOUND")){s_sound=1;gw+=2;d_ev("SOUND");}
    if(!s_call&&line_has(t,"CALL")){s_call=1;gw+=2;d_ev("CALL");}
    if(!s_locate&&line_has(t,"LOCATE")){s_locate=1;gw+=1;qb+=1;d_ev("LOCATE");}
    if(!s_sub&&line_has(t,"SUB")){s_sub=1;qb+=3;d_ev("SUB");}
    if(!s_function&&line_has(t,"FUNCTION")){s_function=1;qb+=3;d_ev("FUNCTION");}
    if(!s_select&&line_has(t,"SELECT")){s_select=1;qb+=2;d_ev("SELECT");}
    if(!s_loop&&line_has(t,"LOOP")){s_loop=1;qb+=2;d_ev("LOOP");}
    if(!s_shared&&line_has(t,"SHARED")){s_shared=1;qb+=2;d_ev("SHARED");}
    if(!s_sys&&line_has(t,"SYS")){s_sys=1;cbm+=3;d_ev("SYS");}
    if(!s_linerel&&kw_at(t,"LINE")){
      const char*q=t+4;while(*q==' ')q++;
      if(*q=='-'&&!line_has(t,"STEP")){s_linerel=1;am+=2;d_ev("LINE-relativa");} }
    if(!s_linestep&&line_has(t,"LINE")&&line_has(t,"STEP")){s_linestep=1;gw+=1;d_ev("LINE STEP");}
    if(!s_screenmulti&&line_has(t,"SCREEN")){
      int commas=0,inq2=0;
      for(const char*q=t;*q;q++){if(*q=='"')inq2=!inq2;if(!inq2&&*q==',')commas++;}
      if(commas>=2){s_screenmulti=1;am+=2;d_ev("SCREEN multi-arg");} }
  }
  const char*bn="Generic";int bs=0;
  if(am>bs){bs=am;bn="AmigaBASIC";}
  if(gw>bs){bs=gw;bn="GW-BASIC";}
  if(qb>bs){bs=qb;bn="QuickBASIC";}
  if(cbm>bs){bs=cbm;bn="Commodore";}
  snprintf(d_name,sizeof d_name,"%s",bn);
  fprintf(stderr,"[bas2c] dialetto: %s (punteggio %d)\n",d_name,bs);
  fprintf(stderr,"[bas2c]   Amiga=%d GW=%d QB=%d CBM=%d\n",am,gw,qb,cbm);
  if(d_evidence[0])fprintf(stderr,"[bas2c]   evidenze: %s\n",d_evidence);
}

static void gen_statement(const char*t);

static void gen_line(const Line*L){
  bemif("\nL_%ld:\n",L->num);
  { int ej=find_else_idx(cur_i);
    if(ej>=0){ bemif("  goto L_if%d_end;\nL_if%d_else:\n",ej,ej); return; }
    int xj=find_end_idx(cur_i);
    if(xj>=0){ bemif("L_if%d_end: ;\n",xj); return; } }
  const char*t=L->text; while(*t==' '||*t=='\t')t++;
  if(!*t){ bemit("  ;\n"); return; }
  if(match_kw(t,"REM")||t[0]=='\''){ bemif("  ; /* %s */\n",t); return; }

  // Splitta su : rispettando stringhe
  char buf[MAXLINE*4];
  strncpy(buf, t, sizeof(buf)-1); buf[sizeof(buf)-1]=0;
  char* segments[64]; int nseg=0;
  char* p=buf; int in_str=0;
  segments[nseg++]=p;
  while(*p){
    if(*p=='"') in_str=!in_str;
    if(*p==':' && !in_str){ *p=0; segments[nseg++]=p+1; }
    p++;
  }
  for(int i=0;i<nseg;i++){
    gen_statement(segments[i]);
  }
}

static void gen_statement(const char*t){
  while(*t==' '||*t=='\t') t++;
  if(!*t) return; // segmento vuoto dopo :
  if(match_kw(t,"END")||match_kw(t,"STOP")){ bemit("  goto L_END;\n"); return; }
  if(match_kw(t,"INPUT")){ gen_input(t); return; }

  if(match_kw(t,"GOTO")||match_kw(t,"GO TO")){
    const char*p=t+(match_kw(t,"GO TO")?5:4);
    while(*p==' ')p++;
    long ln=-1;
    if(isdigit((unsigned char)*p)){ ln=strtol(p,NULL,10); if(findline(ln)<0)ln=-1; }
    else { char nm[64]; int k=0; while(is_name_char(*p)&&k<63)nm[k++]=*p++; nm[k]=0; ln=find_label(nm); }
    if(ln>=0) bemif("  goto L_%ld;\n",ln);
    else      bemif("  /* GOTO non risolto */ goto L_END;\n");
    return; }
  if(match_kw(t,"GOSUB")){
    const char*p=t+5; while(*p==' ')p++;
    long ln=-1;
    if(isdigit((unsigned char)*p)){ ln=strtol(p,NULL,10); if(findline(ln)<0)ln=-1; }
    else { char nm[64]; int k=0; while(is_name_char(*p)&&k<63)nm[k++]=*p++; nm[k]=0; ln=find_label(nm); }
    char nlab[64]; next_label(nlab);
    if(ln>=0) bemif("  bas_ret[bas_rsp++]=&&%s;\n  goto L_%ld;\n",nlab,ln);
    else      bemif("  goto L_END;\n");
    return; }
  if(match_kw(t,"RETURN")){
    bemit("  if(bas_rsp>0) goto *bas_ret[--bas_rsp];\n");
    return; }
  if(match_kw(t,"ON")){
    const char*p=t+2; P=p; parse_expr();
    char cond[MAXLINE*4]; strcpy(cond,expb);
    skipsp();
    int is_gosub=0;
    if(!strncasecmp(P,"GOSUB",5)){ P+=5; is_gosub=1; }
    else if(!strncasecmp(P,"GOTO",4)){ P+=4; }
    else { bemif("  ; /* ON senza GOTO/GOSUB: %s */\n",t); return; }
    long tg[64]; int nt=0;
    for(;;){
      skipsp();
      if(!isdigit((unsigned char)*P))break;
      long n=strtol(P,(char**)&P,10);
      if(nt<64)tg[nt++]=n;
      skipsp();
      if(*P==','){P++;continue;}
      break;
    }
    char nlab[64]; next_label(nlab);
    bemif("  switch((int)(%s)){\n",cond);
    for(int i=0;i<nt;i++){
      if(findline(tg[i])<0)continue;
      if(is_gosub) bemif("    case %d: bas_ret[bas_rsp++]=&&%s; goto L_%ld; break;\n",i+1,nlab,tg[i]);
      else         bemif("    case %d: goto L_%ld; break;\n",i+1,tg[i]);
    }
    bemif("  }\n");
    return; }
  if(match_kw(t,"WHILE")){
    const char*p=t+5; P=p; parse_expr();
    int id=while_idc++;
    if(wsp<MAXWHILE){ wstack[wsp].id=id; wsp++; }
    bemif("L_while_%d_head:\n",id);
    bemif("  if(!(%s)) goto L_while_%d_end;\n",expb,id);
    return; }
  if(match_kw(t,"WEND")){
    int id=wsp>0?wstack[--wsp].id:0;
    bemif("  goto L_while_%d_head;\n",id);
    bemif("L_while_%d_end: ;\n",id);
    return; }
  if(match_kw(t,"FOR")){
    const char*p=t+3; while(*p==' ')p++;
    char vn[64]; int k=0;
    while(is_name_char(*p)&&k<63) vn[k++]=*p++;
    vn[k]=0;
    if(*p=='%'||*p=='$')p++;
    while(*p==' ')p++;
    if(*p!='='){ bemif("  ; /* FOR malformato: %s */\n",t); return; }
    p++;
    char ab[MAXLINE*4],bb[MAXLINE*4],sb[MAXLINE*4];
    P=p; parse_expr(); strcpy(ab,expb); skipsp();
    if(strncasecmp(P,"TO",2)){ bemif("  ; /* FOR senza TO: %s */\n",t); return; }
    P+=2; parse_expr(); strcpy(bb,expb); skipsp();
    strcpy(sb,"1");
    if(!strncasecmp(P,"STEP",4)){ P+=4; parse_expr(); strcpy(sb,expb); }
    int id=loop_idc++;
    if(lsp<MAXLOOP){ strcpy(lstack[lsp].var,vn); lstack[lsp].id=id; lsp++; }
    addvar(vn,0);
    bemif("  n_%s = (%s);\n",vn,ab);
    bemif("  bas_lim[%d]=(%s); bas_stp[%d]=(%s);\n",id,bb,id,sb);
    bemif("L_for_%d_head:\n",id);
    bemif("  if(!(bas_stp[%d]>0? n_%s<=bas_lim[%d] : n_%s>=bas_lim[%d])) goto L_for_%d_end;\n",
          id,vn,id,vn,id,id);
    return; }
  if(match_kw(t,"NEXT")){
    const char*p=t+4; while(*p==' ')p++;
    char vn[64]; int k=0;
    while(is_name_char(*p)&&k<63) vn[k++]=*p++;
    vn[k]=0;
    int found=-1;
    if(k>0){ for(int i=lsp-1;i>=0;i--) if(!strcasecmp(lstack[i].var,vn)){ found=i; break; } }
    else found=lsp-1;
    if(found<0){ bemif("  ; /* NEXT senza FOR: %s */\n",t); return; }
    int id=lstack[found].id; strcpy(vn,lstack[found].var); lsp=found;
    bemif("  n_%s += bas_stp[%d];\n",vn,id);
    bemif("  goto L_for_%d_head;\n",id);
    bemif("L_for_%d_end: ;\n",id);
    return; }
  if(match_kw(t,"PRINT")||t[0]=='?'){ gen_print(t+(t[0]=='?'?1:5)); return; }
  if(match_kw(t,"IF")){
    P=t+2; parse_expr(); skipsp();
    if(!strncasecmp(P,"THEN",4)){
      P+=4; skipsp();
      char cond[MAXLINE*4]; strcpy(cond,expb);
      if(*P==0){ /* BLOCK IF */
        if(nifblk<MAXIF){
          int k=nifblk++;
          int ei,xi; scan_ifblock(cur_i+1,&ei,&xi);
          ifblk[k].ifline=cur_i; ifblk[k].elseline=ei; ifblk[k].endline=xi;
          if(ei>=0) bemif("  if (!(%s)) goto L_if%d_else;\n",cond,k);
          else      bemif("  if (!(%s)) goto L_if%d_end;\n",cond,k);
        }
        return;
      }
      const char*elsep=find_else(P);
      const char*lineEnd=P+strlen(P);
      if(isdigit((unsigned char)*P)){
        long n=strtol(P,NULL,10);
        if(elsep){
          const char*ep=elsep+4; while(*ep==' ')ep++;
          if(isdigit((unsigned char)*ep)){
            long m=strtol(ep,NULL,10);
            bemif("  if (%s) goto L_%ld; else goto L_%ld;\n",cond,n,m);
          } else {
            bemif("  if (%s) { goto L_%ld; } else {\n",cond,n);
            gen_branch(ep,(int)(lineEnd-ep));
            bemif("  }\n");
          }
        } else {
          if(findline(n)>=0) bemif("  if (%s) goto L_%ld;\n",cond,n);
          else               bemif("  if (%s) goto L_END;\n",cond);
        }
      } else {
        if(elsep){
          bemif("  if (%s) {\n",cond);
          gen_branch(P,(int)(elsep-P));
          bemif("  } else {\n");
          gen_branch(elsep+4,(int)(lineEnd-(elsep+4)));
          bemif("  }\n");
        } else {
          bemif("  if (%s) {\n",cond);
          gen_branch(P,(int)(lineEnd-P));
          bemif("  }\n");
        }
      }
      return;
    }
    bemif("  ; /* IF senza THEN: %s */\n",t); return; }
    if(match_kw(t,"CLS")){ bemit("  bas_cls();\n"); return; }
  if(match_kw(t,"COLOR")){ const char*p=t+5; while(*p==' ')p++; P=p; parse_expr();
    bemif("  bas_color((int)(%s));\n",expb); return; }
  if(match_kw(t,"PSET")||match_kw(t,"PRESET")){
    const char*p=t+4; while(*p==' ')p++;
    char cx[256],cy[256],cc[256]; cc[0]=0;
    if(*p=='('){ p++; P=p; parse_expr(); strcpy(cx,expb);
      skipsp(); if(*P==',')P++; parse_expr(); strcpy(cy,expb);
      skipsp(); if(*P==')')P++; skipsp();
      if(*P==','){ P++; parse_expr(); strcpy(cc,expb); }
      if(cc[0]) bemif("  bas_color((int)(%s));\n",cc);
      bemif("  bas_pset_s((int)(%s),(int)(%s));\n",cx,cy);
    } else bemif("  ; /* PSET malformato: %s */\n",t);
    return; }
  if(match_kw(t,"LINE")){
    const char*p=t+4; while(*p==' ')p++;
    char x1[256],y1[256],x2[256],y2[256],cc[256]; x1[0]=y1[0]=x2[0]=y2[0]=cc[0]=0;
    int have1=0, box=0;
    if(*p=='('){ p++; P=p; parse_expr(); strcpy(x1,expb);
      skipsp(); if(*P==',')P++; parse_expr(); strcpy(y1,expb);
      skipsp(); if(*P==')')P++; skipsp(); have1=1; p=P; }
    while(*p==' ')p++;
    if(*p=='-')p++;
    while(*p==' ')p++;
    if(*p=='('){ p++; P=p; parse_expr(); strcpy(x2,expb);
      skipsp(); if(*P==',')P++; parse_expr(); strcpy(y2,expb);
      skipsp(); if(*P==')')P++; skipsp(); p=P; }
    while(*p==' ')p++;
    if(*p==','){ p++; P=p; parse_expr(); strcpy(cc,expb); p=P; }
    while(*p==' ')p++;
    if(*p==','){ p++; while(*p==' ')p++; if(*p=='B'||*p=='b') box=1; }
    if(!have1){
      if(!x2[0]){ bemif("  ; /* LINE relativa malformata: %s */\n",t); return; }
      if(cc[0]) bemif("  bas_color((int)(%s));\n",cc);
      bemif("  bas_line_rel_s((int)(%s),(int)(%s));\n",x2,y2);
      return; }
    if(cc[0]) bemif("  bas_color((int)(%s));\n",cc);
    if(box){
      bemif("  bas_line_s((int)(%s),(int)(%s),(int)(%s),(int)(%s));\n",x1,y1,x2,y1);
      bemif("  bas_line_s((int)(%s),(int)(%s),(int)(%s),(int)(%s));\n",x2,y1,x2,y2);
      bemif("  bas_line_s((int)(%s),(int)(%s),(int)(%s),(int)(%s));\n",x2,y2,x1,y2);
      bemif("  bas_line_s((int)(%s),(int)(%s),(int)(%s),(int)(%s));\n",x1,y2,x1,y1);
    } else {
      bemif("  bas_line_s((int)(%s),(int)(%s),(int)(%s),(int)(%s));\n",x1,y1,x2,y2);
    }
    return; }
  if(match_kw(t,"CIRCLE")){
    const char*p=t+6; while(*p==' ')p++;
    char cx[256],cy[256],cr[256],cc[256]; cc[0]=0;
    if(*p=='('){ p++; P=p; parse_expr(); strcpy(cx,expb);
      skipsp(); if(*P==',')P++; parse_expr(); strcpy(cy,expb);
      skipsp(); if(*P==')')P++; skipsp();
      if(*P==','){ P++; parse_expr(); strcpy(cr,expb);
        skipsp(); if(*P==','){ P++; parse_expr(); strcpy(cc,expb); } }
      if(cc[0]) bemif("  bas_color((int)(%s));\n",cc);
      bemif("  bas_circle_s((int)(%s),(int)(%s),(int)(%s));\n",cx,cy,cr);
    } else bemif("  ; /* CIRCLE malformato: %s */\n",t);
    return; }

  if(match_kw(t,"SCREEN")){
    bemif("  bas_cls(); /* SCREEN */\n");
    return; }
  if(match_kw(t,"WINDOW")){
    bemif("  ; /* WINDOW ignorato */\n");
    return; }
  if(match_kw(t,"DEF")){
    const char*p=t+3; while(*p==' ')p++;
    char name[64]; int k=0;
    while(is_name_char(*p)&&k<63)name[k++]=*p++;
    name[k]=0;
    if(strncasecmp(name,"FN",2)==0){
      while(*p==' ')p++;
      char prm[8][64]; int np=0;
      if(*p=='('){
        p++;
        while(*p&&*p!=')'){
          while(*p==' '||*p==',')p++;
          if(*p==')')break;
          char pn[64]; int pk=0;
          while(is_name_char(*p)&&pk<63)pn[pk++]=*p++;
          pn[pk]=0;
          if(np<8&&pk>0)strcpy(prm[np++],pn);
        }
        if(*p==')')p++;
      }
      while(*p==' ')p++;
      if(*p=='='){
        p++;
        ndefparams=np;
        for(int i=0;i<np&&i<8;i++)strcpy(defparams[i],prm[i]);
        P=p; parse_expr();
        if(ndefns<MAXDEFFN){
          strcpy(defns[ndefns].name,name);
          defns[ndefns].nparams=np;
          for(int i=0;i<np;i++)strcpy(defns[ndefns].params[i],prm[i]);
          snprintf(defns[ndefns].body,sizeof(defns[ndefns].body),"%s",expb);
          ndefns++;
        }
        ndefparams=0;
        bemif("  ; /* DEF %s -> funzione C */\n",name);
      } else bemif("  ; /* DEF malformato: %s */\n",t);
      return;
    }
    bemif("  ; /* DEF non FN: %s */\n",t);
    return; }
  if(match_kw(t,"DIM")){
    const char*p=t+3;
    while(*p){
      while(*p==' '||*p==',')p++;
      if(!*p)break;
      char nm[64]; int k=0;
      while(is_name_char(*p)&&k<63)nm[k++]=*p++;
      nm[k]=0;
      while(*p==' ')p++;
      long sz=0;
      if(*p=='('){ p++; sz=strtol(p,(char**)&p,10);
        while(*p&&*p!=')')p++;
        if(*p==')')p++; }
      if(k>0) add_array(nm,sz+1);
    }
    bemif("  ; /* DIM: %s */\n",t+3);
    return; }
  if(match_kw(t,"LET")){ t+=3; while(*t==' ')t++; }
  if(isalpha((unsigned char)*t)){                 /* assegnamento  VAR = expr */
    const char*p=t; char name[64]; int k=0;
    while(is_name_char(*p)&&k<63) name[k++]=*p++;
    name[k]=0; int s=0;
    if(*p=='$'){s=1;p++;} else if(*p=='%'){p++;}
    while(*p==' ')p++;
    if(*p=='(' && !s && find_array(name)>=0){      /* array  a(i) = expr */
      p++; P=p; parse_expr();
      char idx[MAXLINE*4]; strcpy(idx,expb);
      skipsp(); if(*P==')')P++; skipsp();
      if(*P=='='){ P++; parse_expr();
        bemif("  a_%s[(int)(%s)] = (%s);\n",name,idx,expb);
        return; }
      bemif("  ; /* array assignment malformato: %s */\n",t);
      return; }
    if(*p=='='){ p++; P=p; parse_expr(); addvar(name,s);
      if(s) bemif("  snprintf(s_%s,sizeof s_%s,\"%%s\",%s);\n",name,name,expb);
      else  bemif("  n_%s = (%s);\n",name,expb);
      return; } }
  if(match_kw(t,"RESTORE")){
    bemif("  _bas_data_idx = 0;\n");
    return; }
  if(match_kw(t,"READ")){
    const char*p=t+4; 
    for(;;){
      while(*p==' '||*p==',')p++;
      if(!*p)break;
      char name[64]; int k=0;
      while(is_name_char((unsigned char)*p)&&k<63) name[k++]=*p++;
      name[k]=0; int s=0;
      if(*p=='$'){s=1;p++;} else if(*p=='%'){p++;}
      if(s) bemif("  strcpy(s_%s, _bas_data[_bas_data_idx++]);\n", name);
      else  bemif("  n_%s = atof(_bas_data[_bas_data_idx++]);\n", name);
      while(*p==' '||*p==',')p++;
      if(!*p)break;
    }
    return; }
  bemif("  ; /* TODO(fase2): %s */\n",t);
}

int main(int argc,char**argv){
  const char*in=NULL,*outp=NULL;
  for(int i=1;i<argc;i++){
    if(!strcmp(argv[i],"-o")&&i+1<argc) outp=argv[++i];
    else in=argv[i]; }
  if(!in){ fprintf(stderr,"uso: bas2c input.bas [-o output.c]\n"); return 2; }
  FILE*f=fopen(in,"r"); if(!f){ perror(in); return 1; }
  char raw[MAXLINE]; long autonum=100000;
  while(fgets(raw,sizeof raw,f)&&nlines<MAXLINES){
    raw[strcspn(raw,"\r\n")]=0;
    const char*s=raw; while(*s==' '||*s=='\t')s++;
    if(!*s)continue;
    long num; const char*t=s;
    if(isdigit((unsigned char)*s)) num=strtol(s,(char**)&t,10);
    else { autonum+=10; num=autonum; }
    while(*t==' '||*t=='\t')t++;
    lines[nlines].num=num;
    snprintf(lines[nlines].text,MAXLINE,"%s",t);
    nlines++;
    // Parser DATA fallback
    const char* dt = t;
    while(*dt==' ' || *dt=='\t') dt++;
    if(strncasecmp(dt, "DATA", 4) == 0 && !isalpha((unsigned char)dt[4])){
      dt += 4;
      for(;;){
        while(*dt==' ' || *dt=='\t' || *dt==',') dt++;
        if(!*dt || *dt=='\n' || *dt=='\r') break;
        char val[512]; int vk=0;
        if(*dt=='"'){
          dt++;
          while(*dt && *dt!='"' && vk<511) val[vk++] = *dt++;
          val[vk]=0;
          if(*dt=='"') dt++;
        } else {
          while(*dt && *dt!=',' && *dt!='\n' && *dt!='\r' && vk<511) val[vk++] = *dt++;
          val[vk]=0;
        }
        if(_bas_data_count < 4096){
          _bas_data[_bas_data_count] = strdup(val);
          _bas_data_count++;
        }
      }
    }
 }
  fclose(f);
  collect_labels();
  detect_dialect();
  for(int i=0;i<nlines;i++){ cur_i=i; gen_line(&lines[i]); }

  FILE*o= outp? fopen(outp,"w") : stdout;
  if(!o){ perror(outp?outp:"stdout"); return 1; }
  fprintf(o,"/* generato da bas2c — sorgente: %s */\n",in);
  fprintf(o,"#include <stdio.h>\n#include <stdlib.h>\n#include <string.h>\n#include <math.h>\n#include \"basrt.h\"\n\n");
  for(int i=0;i<nvars;i++)
    if(vars[i].is_str) fprintf(o,"char s_%s[256];\n",vars[i].name);
    else               fprintf(o,"double n_%s;\n",vars[i].name);
  for(int i=0;i<narrays;i++)
    fprintf(o,"double a_%s[%ld];\n",arrays[i].name,arrays[i].size);
  for(int i=0;i<ndefns;i++){
    if(defns[i].nparams==0){ fprintf(o,"static double %s(void){ return (%s); }\n",defns[i].name,defns[i].body); }
    else {
      fprintf(o,"static double %s(",defns[i].name);
      for(int k=0;k<defns[i].nparams;k++){ if(k)fprintf(o,","); fprintf(o,"double %s",defns[i].params[k]); }
      fprintf(o,"){ return (%s); }\n",defns[i].body);
    }
  }
  // Emissione dati DATA
  fprintf(o, "static const char* _bas_data[%d] = {\n", _bas_data_count);
  for(int i=0; i<_bas_data_count; i++){
    fprintf(o, "  \"%s\"%s\n", _bas_data[i], (i<_bas_data_count-1)?",":"");
  }
  fprintf(o, "};\n");
  fprintf(o, "static int _bas_data_idx = 0;\n\n");
  
  fprintf(o, "int main(void){\n");
  fprintf(o, "  void *bas_ret[256]; int bas_rsp=0;\n");
  fprintf(o, "  double bas_lim[256], bas_stp[256];\n");
  fprintf(o, "  if (bas_init()!=0){ fprintf(stderr,\"[bas2c] init fallito\\n\"); return 1; }\n");
  if(nlines) fprintf(o,"  goto L_%ld;\n",lines[0].num);
  fwrite(body,1,blen,o);
  fprintf(o,"\nL_END:\n  bas_end();\n  return 0;\n}\n");
  if(outp)fclose(o);
  fprintf(stderr,"[bas2c] %d righe, %d variabili -> %s\n",nlines,nvars,outp?outp:"stdout");
  fprintf(stderr, "[bas2c] DEBUG DATA: count=%d\n", _bas_data_count);
  return 0;
}
