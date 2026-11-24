/* generato da bas2c — sorgente: demo/loops.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_I;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  bas_print_str("=== FOR/NEXT + GOSUB ===");
  bas_print_newline();

L_20:
  n_I = (1);
  bas_lim[0]=(3); bas_stp[0]=(1);
L_for_0_head:
  if(!(bas_stp[0]>0? n_I<=bas_lim[0] : n_I>=bas_lim[0])) goto L_for_0_end;

L_30:
  bas_print_str("iter ");
  bas_print_num(n_I);
  bas_print_newline();

L_40:
  bas_ret[bas_rsp++]=&&L_50;
  goto L_100;

L_50:
  n_I += bas_stp[0];
  goto L_for_0_head;
L_for_0_end: ;

L_60:
  bas_print_str("fine");
  bas_print_newline();

L_70:
  goto L_END;

L_100:
  bas_print_str("  dentro sub, I=");
  bas_print_num(n_I);
  bas_print_newline();

L_110:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_END:
  bas_end();
  return 0;
}
