/* generato da bas2c — sorgente: demo/input_simple.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_x;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  bas_input_num("? ",&n_x);

L_20:
  bas_print_str("x=");
  bas_print_num(n_x);
  bas_print_newline();

L_30:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
