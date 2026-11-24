/* basrt — runtime console. La grafica qui e' solo stub. */
#include "basrt.h"
#include <stdio.h>
int bas_init(void){ return 0; }
void bas_end(void){ fflush(stdout); }
void bas_flush(void){}
void bas_set_canvas(int w,int h){ (void)w;(void)h; }
void bas_cls(void){ fputs("\033[2J\033[H",stdout); }
void bas_color(int c){ (void)c; }
void bas_palette_set(int i,uint8_t r,uint8_t g,uint8_t b){(void)i;(void)r;(void)g;(void)b;}
void bas_pset(int x,int y){(void)x;(void)y;}
void bas_line(int a,int b,int c,int d){(void)a;(void)b;(void)c;(void)d;}
void bas_circle(int x,int y,int r){(void)x;(void)y;(void)r;}
void bas_pset_s(int x,int y){(void)x;(void)y;}
void bas_line_s(int a,int b,int c,int d){(void)a;(void)b;(void)c;(void)d;}
void bas_circle_s(int x,int y,int r){(void)x;(void)y;(void)r;}
void bas_locate(int r,int c){ printf("\033[%d;%dH",r,c); }
void bas_print_str(const char*s){ fputs(s,stdout); }
void bas_print_num(double x){ printf(" %g ", x); }
void bas_print_newline(void){ putchar('\n'); }
void bas_print_tab(void){ putchar('\t'); }
int bas_font_load(const char*p){(void)p;return 0;}
int bas_font_load_slot(int s,const char*p){(void)s;(void)p;return 0;}
void bas_font_info(int*w,int*h,int*n){ if(w)*w=8; if(h)*h=8; if(n)*n=96; }
void bas_bold(int on){(void)on;}
const char*bas_font_name(int s){(void)s;return "console";}
