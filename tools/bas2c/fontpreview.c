#include "basrt_drm.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void panel(const char*name,int i,int n){
  int w,h,ng; bas_font_info(&w,&h,&ng);
  bas_cls();
  bas_color(15); bas_locate(1,1); bas_print_str(name);
  bas_color(11); bas_locate(2,1); bas_print_str("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
  bas_color(10); bas_locate(3,1); bas_print_str("abcdefghijklmnopqrstuvwxyz");
  bas_color(14); bas_locate(4,1); bas_print_str("0123456789 !@#$%^&*()_+-=");
  bas_color(13); bas_locate(5,1); bas_print_str("[]{};:'\",.<>/?\\|`~");
  bas_color(7);  bas_locate(7,1);
  bas_print_str("\xda\xc4\xc4\xc4\xc4\xc4\xbf  \xc9\xcd\xcd\xcd\xcd\xbb  \xb0\xb1\xb2\xdb");
  bas_locate(8,1);
  bas_print_str("\xb3 OK \xb3  \xba OK \xba  \xc0\xc4\xc4\xc4\xc4\xc4\xd9");
  bas_color(9);  bas_locate(10,1); bas_print_str("THE QUICK BROWN FOX 0123");
  bas_color(8);  bas_locate(11,1); bas_print_str("the quick brown fox 0123");
  bas_color(12); bas_locate(13,1);
  char b[96]; snprintf(b,sizeof b,"%dx%d  glifi=%d   [%d/%d]",w,h,ng,i,n);
  bas_print_str(b);
  bas_color(6); bas_locate(14,1); bas_print_str("Invio=prossimo  q=esci");
  bas_flush();
}

int main(int argc,char**argv){
  if(argc<2){ fprintf(stderr,"uso: fontpreview file.bfnt ...\n"); return 2; }
  if(bas_init()!=0){ fprintf(stderr,"bas_init fallito\n"); return 1; }
  int n=argc-1;
  for(int i=1;i<argc;i++){
    if(bas_font_load(argv[i])!=0){ fprintf(stderr,"skip %s\n",argv[i]); continue; }
    const char*base=strrchr(argv[i],'/'); base=base?base+1:argv[i];
    char nm[128]; snprintf(nm,sizeof nm,"%.*s",(int)(sizeof nm-1),base);
    char*dot=strrchr(nm,'.'); if(dot) *dot=0;
    panel(nm,i,n);
    fprintf(stderr,"[%d/%d] %s\n",i,n,nm);
    int c=getchar();
    if(c=='q'||c=='Q'||c==EOF) break;
  }
  return 0;
}
