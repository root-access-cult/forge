/* generato da bas2c — sorgente: demo/array.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_i;
double a_v[6];

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* DIM:  v(5) */

L_20:
  n_i = (0);
  bas_lim[0]=(4); bas_stp[0]=(1);
L_for_0_head:
  if(!(bas_stp[0]>0? n_i<=bas_lim[0] : n_i>=bas_lim[0])) goto L_for_0_end;

L_30:
  a_v[(int)(n_i)] = (n_i*10);

L_40:
  n_i += bas_stp[0];
  goto L_for_0_head;
L_for_0_end: ;

L_50:
  n_i = (0);
  bas_lim[1]=(4); bas_stp[1]=(1);
L_for_1_head:
  if(!(bas_stp[1]>0? n_i<=bas_lim[1] : n_i>=bas_lim[1])) goto L_for_1_end;

L_60:
  bas_print_str("v(");
  bas_print_num(n_i);
  bas_print_str(")=");
  bas_print_num(a_v[(int)(n_i)]);
  bas_print_newline();

L_70:
  n_i += bas_stp[1];
  goto L_for_1_head;
L_for_1_end: ;

L_80:
  if (!(a_v[(int)(2)]>15)) goto L_if0_end;

L_90:
  bas_print_str("v(2) e grande");
  bas_print_newline();

L_100:
L_if0_end: ;

L_110:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
