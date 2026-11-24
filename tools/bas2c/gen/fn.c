/* generato da bas2c — sorgente: demo/fn.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"


int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  bas_print_str("sin(0)=");
  bas_print_num(sin(0));
  bas_print_newline();

L_20:
  bas_print_str("cos(0)=");
  bas_print_num(cos(0));
  bas_print_newline();

L_30:
  bas_print_str("abs(-5)=");
  bas_print_num(fabs(-5));
  bas_print_newline();

L_40:
  bas_print_str("sgn(-3)=");
  bas_print_num(((-3)>0?1:((-3)<0?-1:0)));
  bas_print_newline();

L_50:
  bas_print_str("sgn(7)=");
  bas_print_num(((7)>0?1:((7)<0?-1:0)));
  bas_print_newline();

L_60:
  bas_print_str("int(3.7)=");
  bas_print_num(floor(3.7));
  bas_print_newline();

L_70:
  bas_print_str("sqr(16)=");
  bas_print_num(sqrt(16));
  bas_print_newline();

L_80:
  bas_print_str("sin(1.57)=");
  bas_print_num(sin(1.57));
  bas_print_newline();

L_90:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
