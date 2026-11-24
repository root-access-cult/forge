/* generato da bas2c — sorgente: demo/blockif.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_X;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  n_X = (5);

L_20:
  if (!(n_X>3)) goto L_if0_else;

L_30:
  bas_print_str("then-1");
  bas_print_newline();

L_40:
  goto L_if0_end;
L_if0_else:

L_50:
  bas_print_str("else-1");
  bas_print_newline();

L_60:
L_if0_end: ;

L_70:
  if (!(n_X>100)) goto L_if1_end;

L_80:
  bas_print_str("non deve apparire");
  bas_print_newline();

L_90:
L_if1_end: ;

L_100:
  bas_print_str("fatto");
  bas_print_newline();

L_110:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
