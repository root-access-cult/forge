/* generato da bas2c — sorgente: demo/if.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_X;
double n_Y;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  n_X = (35);

L_20:
  if (n_X>3) {
  bas_print_str("grande");
  bas_print_newline();
  } else {
  bas_print_str("piccolo");
  bas_print_newline();
  }

L_30:
  if (n_X>10) {
  bas_ret[bas_rsp++]=&&L_40;
  goto L_100;
  }

L_40:
  n_Y = (4);

L_50:
  if (n_X==5) {
  n_Y = (42);
  }

L_60:
  bas_print_str("Y=");
  bas_print_num(n_Y);
  bas_print_newline();

L_70:
  if (n_X!=5) {
  bas_print_str("diverso");
  bas_print_newline();
  } else {
  bas_print_str("uguale");
  bas_print_newline();
  }

L_80:
  goto L_END;

L_100:
  bas_print_str("NON DEVE APPARIRE");
  bas_print_newline();

L_110:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_END:
  bas_end();
  return 0;
}
