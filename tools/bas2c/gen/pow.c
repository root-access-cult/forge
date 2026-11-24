/* generato da bas2c — sorgente: demo/pow.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_x;
double a_w[4];

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* DIM:  w(3) */

L_20:
  bas_print_str("2^10=");
  bas_print_num(pow((2),10));
  bas_print_newline();

L_30:
  bas_print_str("3^2=");
  bas_print_num(pow((3),2));
  bas_print_newline();

L_40:
  n_x = (4);

L_50:
  bas_print_str("x^3=");
  bas_print_num(pow((n_x),3));
  bas_print_newline();

L_60:
  bas_print_str("2^3^2=");
  bas_print_num(pow((2),pow((3),2)));
  bas_print_newline();

L_70:
  a_w[(int)(1)] = (100);

L_80:
  if (a_w[(int)(1)]>50) {
  a_w[(int)(2)] = (a_w[(int)(1)]*2);
  }

L_90:
  bas_print_str("w(2)=");
  bas_print_num(a_w[(int)(2)]);
  bas_print_newline();

L_100:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
