/* generato da bas2c — sorgente: demo/onde.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_x;
double n_y;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* REM *** onde + cerchio, tutto da BASIC *** */

L_20:
  bas_cls();

L_30:
  n_x = (0);
  bas_lim[0]=(671); bas_stp[0]=(1);
L_for_0_head:
  if(!(bas_stp[0]>0? n_x<=bas_lim[0] : n_x>=bas_lim[0])) goto L_for_0_end;

L_40:
  n_y = (268+100*sin(n_x/50));

L_50:
  bas_color((int)(10));
  bas_pset_s((int)(n_x),(int)(n_y));

L_60:
  n_x += bas_stp[0];
  goto L_for_0_head;
L_for_0_end: ;

L_70:
  n_x = (0);
  bas_lim[1]=(671); bas_stp[1]=(1);
L_for_1_head:
  if(!(bas_stp[1]>0? n_x<=bas_lim[1] : n_x>=bas_lim[1])) goto L_for_1_end;

L_80:
  n_y = (268+60*cos(n_x/33));

L_90:
  bas_color((int)(14));
  bas_pset_s((int)(n_x),(int)(n_y));

L_100:
  n_x += bas_stp[1];
  goto L_for_1_head;
L_for_1_end: ;

L_110:
  bas_color((int)(12));
  bas_circle_s((int)(336),(int)(268),(int)(180));

L_120:
  bas_color((int)(15));

L_130:
  bas_print_str("bas2c: due onde + cerchio");
  bas_print_newline();

L_140:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
