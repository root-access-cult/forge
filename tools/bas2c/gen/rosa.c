/* generato da bas2c — sorgente: demo/rosa.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_cx;
double n_cy;
double n_t;
double n_r;
double n_x;
double n_y;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* REM *** rosa polare *** */

L_20:
  bas_cls();

L_30:
  n_cx = (336);

L_40:
  n_cy = (268);

L_50:
  bas_color((int)(12));

L_60:
  bas_circle_s((int)(n_cx),(int)(n_cy),(int)(250));

L_70:
  bas_color((int)(10));

L_80:
  bas_pset_s((int)(n_cx),(int)(n_cy));

L_90:
  n_t = (1);
  bas_lim[0]=(628); bas_stp[0]=(1);
L_for_0_head:
  if(!(bas_stp[0]>0? n_t<=bas_lim[0] : n_t>=bas_lim[0])) goto L_for_0_end;

L_100:
  n_r = (220*sin(n_t/50));

L_110:
  n_x = (n_cx+n_r*cos(n_t/100));

L_120:
  n_y = (n_cy+n_r*sin(n_t/100));

L_130:
  bas_line_rel_s((int)(n_x),(int)(n_y));

L_140:
  n_t += bas_stp[0];
  goto L_for_0_head;
L_for_0_end: ;

L_150:
  bas_color((int)(15));

L_160:
  bas_print_str("bas2c: rosa polare");
  bas_print_newline();

L_170:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
