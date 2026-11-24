#include "basrt_drm.h"
#include "font8x8.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>
#include <signal.h>
#include <sys/mman.h>
#include <xf86drm.h>
#include <xf86drmMode.h>
#include <drm_fourcc.h>
#include <stdarg.h>

#define FBW 720
#define FBH 576

static int fd=-1; static uint32_t *fb=NULL; static uint32_t stride32=0;
static size_t fb_size=0; static uint32_t fb_id=0, conn_id=0, crtc_id=0;
static uint8_t *mask=NULL;

static int osx=24, osy=20, corner=22;
static int vx,vy,vw,vh;
static int lw,lh,scale=1,ox,oy;
static uint32_t *canvas=NULL;
static int gcurx=0, gcury=0;

static int cur=15, tcol=0, trow=0, tpad=12, curbold=0;
static volatile sig_atomic_t quit=0;
static struct timespec last;
static int dirty=0;

static uint8_t fw=8, fh=8, fbpr=1; static uint8_t *ufont=NULL;
static uint8_t fwB=8, fhB=8, fbprB=1; static uint8_t *ufontB=NULL;
static char fnameN[128]="ROM CP437 8x8", fnameB[128]="ROM CP437 8x8";

static uint32_t pal[16]={
 0x00000000,0x0000AA,0x00AA00,0x00AAAA,0xAA0000,0xAA00AA,0xAA5500,0xAAAAAA,
 0x555555,0x5555FF,0x55FF55,0x55FFFF,0xFF5555,0xFF55FF,0xFFFF55,0xFFFFFF};

static void on_sig(int s){ (void)s; quit=1; }
static int envi(const char*k,int d){ const char*v=getenv(k); return v?atoi(v):d; }

static void layout(void){
  vx=osx; vy=osy; vw=FBW-2*osx; vh=FBH-2*osy;
  if(vw<64) vw=64; if(vh<64) vh=64;
  if(lw<=0||lh<=0){ lw=vw; lh=vh; }
  scale=vw/lw; int s2=vh/lh; if(s2<scale) scale=s2;
  if(scale<1) scale=1;
  ox=vx+(vw-lw*scale)/2; oy=vy+(vh-lh*scale)/2;
}

static void build_mask(void){
  if(!mask) mask=malloc(FBW*FBH);
  memset(mask,0,FBW*FBH);
  int x0=ox,y0=oy,x1=ox+lw*scale-1,y1=oy+lh*scale-1,r=corner;
  for(int y=y0;y<=y1;y++) for(int x=x0;x<=x1;x++){
    int dx=0,dy=0;
    if(x<x0+r&&y<y0+r){dx=x0+r-x;dy=y0+r-y;}
    else if(x>x1-r&&y<y0+r){dx=x-(x1-r);dy=y0+r-y;}
    else if(x<x0+r&&y>y1-r){dx=x0+r-x;dy=y-(y1-r);}
    else if(x>x1-r&&y>y1-r){dx=x-(x1-r);dy=y-(y1-r);}
    else { mask[y*FBW+x]=1; continue; }
    if(dx*dx+dy*dy<=r*r) mask[y*FBW+x]=1;
  }
}

void bas_set_canvas(int w,int h){
  lw=w; lh=h; layout(); build_mask();
  free(canvas); canvas=calloc((size_t)lw*lh,4);
  tcol=trow=0; dirty=1;
}

void bas_flush(void){
  if(quit){ if(fb&&fb!=MAP_FAILED) munmap(fb,fb_size); if(fd>=0) close(fd); _exit(0); }
  if(!dirty||!canvas) return;
  struct timespec now; clock_gettime(CLOCK_MONOTONIC,&now);
  long ms=(now.tv_sec-last.tv_sec)*1000+(now.tv_nsec-last.tv_nsec)/1000000;
  if(ms<20) return;
  last=now; dirty=0;
  for(int y=0;y<lh;y++){
    const uint32_t *src=canvas+(size_t)y*lw;
    int by=oy+y*scale;
    for(int x=0;x<lw;x++){
      uint32_t c=src[x]; int bx=ox+x*scale;
      for(int j=0;j<scale;j++){
        uint32_t *dst=fb+(size_t)(by+j)*stride32+bx;
        const uint8_t *m=mask+(size_t)(by+j)*FBW+bx;
        for(int i=0;i<scale;i++) if(m[i]) dst[i]=c;
      }
    }
  }
}

static inline void plot(int x,int y){
  if(x<0||y<0||x>=lw||y>=lh) return;
  canvas[(size_t)y*lw+x]=pal[cur]; dirty=1;
}

static int try_font(int slot,const char*env,const char*name);
int bas_init(void){
  osx=envi("BAS2C_OVERSCAN_X",24); osy=envi("BAS2C_OVERSCAN_Y",20);
  corner=envi("BAS2C_CORNER_R",22);
  tpad=envi("BAS2C_TEXT_PAD",12);
  curbold=envi("BAS2C_BOLD",0);
  const char*card=getenv("BAS2C_CARD"); if(!card) card="/dev/dri/card0";
  fd=open(card,O_RDWR|O_CLOEXEC); if(fd<0) return -1;
  drmModeRes*res=drmModeGetResources(fd); if(!res) return -1;
  const char*ec=getenv("BAS2C_CONN_ID");
  if(ec) conn_id=(uint32_t)strtoul(ec,0,0);
  if(!conn_id) for(int i=0;i<res->count_connectors;i++){
    drmModeConnector*c=drmModeGetConnector(fd,res->connectors[i]);
    if(c&&c->connection==DRM_MODE_CONNECTED){conn_id=c->connector_id;drmModeFreeConnector(c);break;}
    if(c) drmModeFreeConnector(c);
  }
  if(!conn_id) return -1;
  const char*ek=getenv("BAS2C_CRTC_ID");
  if(ek) crtc_id=(uint32_t)strtoul(ek,0,0);
  if(!crtc_id){
    drmModeConnector*c=drmModeGetConnector(fd,conn_id);
    if(c&&c->encoder_id){ drmModeEncoder*e=drmModeGetEncoder(fd,c->encoder_id);
      if(e){crtc_id=e->crtc_id;drmModeFreeEncoder(e);} }
    if(c) drmModeFreeConnector(c);
    if(!crtc_id&&res->count_crtcs) crtc_id=res->crtcs[0];
  }
  drmModeFreeResources(res); if(!crtc_id) return -1;

  struct drm_mode_create_dumb creq={0}; creq.width=FBW; creq.height=FBH; creq.bpp=32;
  if(drmIoctl(fd,DRM_IOCTL_MODE_CREATE_DUMB,&creq)<0) return -1;
  stride32=creq.pitch/4; fb_size=creq.size;
  struct drm_mode_fb_cmd2 f={0}; f.width=FBW; f.height=FBH;
  f.pixel_format=DRM_FORMAT_XRGB8888; f.handles[0]=creq.handle; f.pitches[0]=creq.pitch;
  if(drmIoctl(fd,DRM_IOCTL_MODE_ADDFB2,&f)<0) return -1;
  fb_id=f.fb_id;
  struct drm_mode_map_dumb m={0}; m.handle=creq.handle;
  if(drmIoctl(fd,DRM_IOCTL_MODE_MAP_DUMB,&m)<0) return -1;
  fb=mmap(0,fb_size,PROT_READ|PROT_WRITE,MAP_SHARED,fd,m.offset);
  if(fb==MAP_FAILED) return -1;
  memset(fb,0,fb_size);

  struct drm_mode_modeinfo md={0};
  md.clock=27000; md.hdisplay=720; md.hsync_start=732; md.hsync_end=796; md.htotal=864;
  md.vdisplay=576; md.vsync_start=581; md.vsync_end=586; md.vtotal=625; md.vrefresh=50;
  md.flags=DRM_MODE_FLAG_NHSYNC|DRM_MODE_FLAG_NVSYNC; md.type=DRM_MODE_TYPE_USERDEF;
  snprintf(md.name,DRM_DISPLAY_MODE_LEN,"720x576");
  struct drm_mode_crtc sc={0};
  sc.set_connectors_ptr=(uint64_t)(uintptr_t)&conn_id; sc.count_connectors=1;
  sc.crtc_id=crtc_id; sc.fb_id=fb_id; sc.mode_valid=1; sc.mode=md;
  if(drmIoctl(fd,DRM_IOCTL_MODE_SETCRTC,&sc)<0) return -1;

  signal(SIGINT,on_sig); signal(SIGTERM,on_sig);
  lw=0; lh=0; bas_set_canvas(0,0);
  clock_gettime(CLOCK_MONOTONIC,&last);
  
  try_font(0,"BAS2C_FONT","Mx437_ToshibaT300_8x16");
  try_font(1,"BAS2C_FONT_BOLD","Mx437_ToshibaT300_8x8-2y");
  
  fprintf(stderr,"[basrt] fb %dx%d pitch=%u | safe %dx%d @%d,%d | canvas %dx%d scale=%d\n",
          FBW,FBH,stride32*4,vw,vh,vx,vy,lw,lh,scale);
  fprintf(stderr,"[basrt] font N: %s (%dx%d) | font B: %s (%dx%d)\n",
          fnameN,fw,fh,fnameB,fwB,fhB);
  return 0;
}


#define N_CONCAT_BUFS 4
static char _bas_buf_CONCAT[N_CONCAT_BUFS][512];
static int _bas_buf_CONCAT_idx = 0;
const char* bas_concat(const char*a,const char*b){
  char *buf = _bas_buf_CONCAT[_bas_buf_CONCAT_idx];
  _bas_buf_CONCAT_idx = (_bas_buf_CONCAT_idx + 1) % N_CONCAT_BUFS;
  if(!a)a=""; if(!b)b="";
  snprintf(buf,512,"%s%s",a,b);
  return buf;
}




static uint64_t _bas_rng_state = 0x123456789ABCDEF0ULL;
static int _bas_rng_seeded = 0;

static uint64_t _bas_rng_next(void){
  if(!_bas_rng_seeded){
    struct timespec ts; clock_gettime(CLOCK_MONOTONIC, &ts);
    _bas_rng_state = ((uint64_t)ts.tv_sec << 32) ^ (uint64_t)ts.tv_nsec ^ 0x123456789ABCDEF0ULL;
    if(_bas_rng_state == 0) _bas_rng_state = 1;
    _bas_rng_seeded = 1;
  }
  _bas_rng_state ^= _bas_rng_state << 13;
  _bas_rng_state ^= _bas_rng_state >> 7;
  _bas_rng_state ^= _bas_rng_state << 17;
  return _bas_rng_state;
}

double bas_rnd(void){
  return (double)(_bas_rng_next() >> 11) / (double)(1ULL << 53);
}

void bas_randomize(double seed){
  _bas_rng_state = (uint64_t)seed;
  if(_bas_rng_state == 0) _bas_rng_state = 1;
  _bas_rng_seeded = 1;
}


void bas_input_num(const char*prompt,double*out){
  if(prompt&&prompt[0]) printf("%s",prompt);
  fflush(stdout);
  if(out) scanf("%lf",out);
  int ch; while((ch=getchar())!='\n'&&ch!=EOF);
}
void bas_input_str(const char*prompt,char*out){
  if(prompt&&prompt[0]) printf("%s",prompt);
  fflush(stdout);
  if(out){
    if(!fgets(out,256,stdin)) out[0]=0;
    size_t l=strlen(out); if(l&&out[l-1]=='\n') out[l-1]=0;
  }
}

void bas_end(void){
  dirty=1;
  struct timespec zero={0,0}; last=zero; bas_flush();
  if(!getenv("BAS2C_NO_WAIT")){ fprintf(stderr,"[basrt] Invio per uscire...\n"); getchar(); }
  if(fb&&fb!=MAP_FAILED) munmap(fb,fb_size);
  if(fd>=0) close(fd);
}

void bas_cls(void){ if(canvas) memset(canvas,0,(size_t)lw*lh*4); tcol=trow=0; dirty=1; }
void bas_color(int c){ cur=c&15; }
void bas_palette_set(int i,uint8_t r,uint8_t g,uint8_t b){ if(i>=0&&i<16) pal[i]=(r<<16)|(g<<8)|b; }

void bas_pset(int x,int y){ plot(lw/2+x, lh/2-y); }
void bas_line(int x1,int y1,int x2,int y2){
  x1=lw/2+x1; y1=lh/2-y1; x2=lw/2+x2; y2=lh/2-y2;
  int dx=abs(x2-x1),sx=x1<x2?1:-1, dy=-abs(y2-y1),sy=y1<y2?1:-1, e=dx+dy;
  for(;;){ plot(x1,y1); if(x1==x2&&y1==y2)break; int e2=2*e;
    if(e2>=dy){e+=dy;x1+=sx;} if(e2<=dx){e+=dx;y1+=sy;} }
  bas_flush();
}
void bas_circle(int x,int y,int r){
  x=lw/2+x; y=lh/2-y; int cx=0,cy=r,d=1-r;
  while(cx<=cy){
    plot(x+cx,y+cy);plot(x-cx,y+cy);plot(x+cx,y-cy);plot(x-cx,y-cy);
    plot(x+cy,y+cx);plot(x-cy,y+cx);plot(x+cy,y-cx);plot(x-cy,y-cx);
    if(d<0)d+=2*cx+3; else {d+=2*(cx-cy)+5;cy--;} cx++;
  }
  bas_flush();
}

void bas_pset_s(int x,int y){ plot(x,y); gcurx=x; gcury=y; }
void bas_line_s(int x1,int y1,int x2,int y2){
  int dx=abs(x2-x1),sx=x1<x2?1:-1, dy=-abs(y2-y1),sy=y1<y2?1:-1, e=dx+dy;
  for(;;){ plot(x1,y1); if(x1==x2&&y1==y2)break; int e2=2*e;
    if(e2>=dy){e+=dy;x1+=sx;} if(e2<=dx){e+=dx;y1+=sy;} }
  gcurx=x2; gcury=y2;
  bas_flush();
}
void bas_line_rel_s(int x2,int y2){ bas_line_s(gcurx,gcury,x2,y2); }
void bas_circle_s(int x,int y,int r){
  int cx=0,cy=r,d=1-r;
  while(cx<=cy){
    plot(x+cx,y+cy);plot(x-cx,y+cy);plot(x+cx,y-cy);plot(x-cx,y-cy);
    plot(x+cy,y+cx);plot(x-cy,y+cx);plot(x+cy,y-cx);plot(x-cy,y-cx);
    if(d<0)d+=2*cx+3; else {d+=2*(cx-cy)+5;cy--;} cx++;
  }
  bas_flush();
}

void bas_locate(int row,int col){ trow=row-1; tcol=col-1; if(trow<0)trow=0; if(tcol<0)tcol=0; }

static void scroll(void){
  memmove(canvas, canvas+(size_t)fh*lw, (size_t)(lh-fh)*lw*4);
  memset(canvas+(size_t)(lh-fh)*lw, 0, (size_t)fh*lw*4);
}

int bas_font_load_slot(int slot,const char*path){
  FILE*f=fopen(path,"rb"); if(!f) return -1;
  unsigned char hdr[8];
  if(fread(hdr,1,8,f)!=8 || memcmp(hdr,"BFNT",4)){ fclose(f); return -1; }
  int w=hdr[4],h=hdr[5],bpr=hdr[6];
  if(!w||!h||w>32||h>64){ fclose(f); return -1; }
  size_t tot=(size_t)bpr*h*256;
  uint8_t*buf=malloc(tot); if(!buf){ fclose(f); return -1; }
  if(fread(buf,1,tot,f)!=tot){ free(buf); fclose(f); return -1; }
  fclose(f);
  const char*base=strrchr(path,'/'); base=base?base+1:path;
  if(slot==1){ free(ufontB); ufontB=buf; fwB=w; fhB=h; fbprB=bpr;
    snprintf(fnameB,sizeof fnameB,"%.*s",(int)(sizeof fnameB-1),base);
    if(w!=fw||h!=fh) fprintf(stderr,"[basrt] warn: bold %dx%d != normale %dx%d\n",w,h,fw,fh);
  } else { free(ufont); ufont=buf; fw=w; fh=h; fbpr=bpr;
    snprintf(fnameN,sizeof fnameN,"%.*s",(int)(sizeof fnameN-1),base); }
  tcol=trow=0; dirty=1; return 0;
}
int bas_font_load(const char*path){ return bas_font_load_slot(0,path); }

static int try_font(int slot,const char*env,const char*name){
  char pth[1024];
  const char*e=getenv(env);
  if(e&&*e) return bas_font_load_slot(slot,e);
  const char*dir=getenv("BAS2C_FONT_DIR"); if(!dir||!*dir) dir="gen/fonts";
  snprintf(pth,sizeof pth,"%s/%s.bfnt",dir,name);
  if(bas_font_load_slot(slot,pth)==0) return 0;
  const char*home=getenv("HOME");
  if(home){ snprintf(pth,sizeof pth,"%s/workspace/forge/tools/bas2c/gen/fonts/%s.bfnt",home,name);
    if(bas_font_load_slot(slot,pth)==0) return 0; }
  return -1;
}
void bas_font_info(int*w,int*h,int*n){ if(w)*w=fw; if(h)*h=fh; if(n)*n=ufont?256:96; }
void bas_bold(int on){ curbold=on?1:0; }
const char*bas_font_name(int slot){ return slot==1?fnameB:fnameN; }

static void glyph(int px,int py,unsigned char c){
  if(curbold && ufontB){
    const uint8_t*g=ufontB+(size_t)c*fbprB*fhB;
    for(int r=0;r<fhB;r++) for(int b=0;b<fwB;b++)
      if(g[r*fbprB+(b>>3)] & (0x80>>(b&7))) plot(px+b,py+r);
  } else if(ufont){
    const uint8_t*g=ufont+(size_t)c*fbpr*fh;
    for(int r=0;r<fh;r++) for(int b=0;b<fw;b++)
      if(g[r*fbpr+(b>>3)] & (0x80>>(b&7))) plot(px+b,py+r);
  } else {
    if(c<32||c>127) c='?';
    const uint8_t*g=font8x8[c-32];
    for(int r=0;r<8;r++) for(int b=0;b<8;b++)
      if(g[r]&(0x80>>b)) plot(px+b,py+r);
  }
}

void bas_print_newline(void){
  tcol=0; trow++;
  if((trow+1)*fh+tpad>lh){ trow=(lh-2*tpad)/fh-1; scroll(); }
  dirty=1; bas_flush();
}
void bas_print_tab(void){ tcol+=8-(tcol%8); if((tcol+1)*fw+tpad>lw) bas_print_newline(); }

void bas_print_str(const char*s){
  for(;*s;s++){
    if(*s=='\n'){ bas_print_newline(); continue; }
    if((tcol+1)*fw+tpad>lw) bas_print_newline();
    glyph(tcol*fw+tpad,trow*fh+tpad,(unsigned char)*s); tcol++; dirty=1;
  }
  bas_flush();
}
void bas_print_num(double n){ char b[32]; snprintf(b,sizeof b," %g ",n); bas_print_str(b); }

static char _bas_buf_LEFT[256],_bas_buf_RIGHT[256],_bas_buf_MID[256],
            _bas_buf_CHR[2],_bas_buf_SPACE[256],_bas_buf_STR[64];

const char* bas_left(const char*s,int n){
  int len=s?strlen(s):0; if(n>len)n=len; if(n<0)n=0;
  if(s) strncpy(_bas_buf_LEFT,s,n); _bas_buf_LEFT[n]=0; return _bas_buf_LEFT; }
const char* bas_right(const char*s,int n){
  int len=s?strlen(s):0; if(n>len)n=len; if(n<0)n=0;
  strcpy(_bas_buf_RIGHT,s?(s+len-n):""); return _bas_buf_RIGHT; }
const char* bas_mid(const char*s,int p,int n){
  if(p<1)p=1; int len=s?strlen(s):0;
  if(p>len||!s){_bas_buf_MID[0]=0;return _bas_buf_MID;}
  int avail=len-(p-1); if(n>avail)n=avail; if(n<0)n=0;
  strncpy(_bas_buf_MID,s+p-1,n); _bas_buf_MID[n]=0; return _bas_buf_MID; }
const char* bas_chr(int n){
  if(n<0||n>255){_bas_buf_CHR[0]=0;return _bas_buf_CHR;}
  _bas_buf_CHR[0]=(char)n; _bas_buf_CHR[1]=0; return _bas_buf_CHR; }
const char* bas_space(int n){
  if(n<0)n=0; if(n>255)n=255;
  memset(_bas_buf_SPACE,' ',n); _bas_buf_SPACE[n]=0; return _bas_buf_SPACE; }
const char* bas_str(double n){ snprintf(_bas_buf_STR,sizeof _bas_buf_STR,"%g",n); return _bas_buf_STR; }
int  bas_len(const char*s){ return s?(int)strlen(s):0; }
int  bas_asc(const char*s){ if(!s||!s[0])return -1; return (unsigned char)s[0]; }
double bas_val(const char*s){ return s?atof(s):0.0; }
