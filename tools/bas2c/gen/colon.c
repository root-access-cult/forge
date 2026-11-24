/* generato da bas2c — sorgente: demo/colon.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_x;
double n_y;
double n_i;
static const char* _bas_data[0] = {
};
static int _bas_data_idx = 0;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* REM *** test istruzioni multiple *** */

L_20:
  bas_print_str("A");
  bas_print_newline();
  bas_print_str("B");
  bas_print_newline();
  bas_print_str("C");
  bas_print_newline();

L_30:
  n_x = (10);
  n_y = (20);
  bas_print_num(n_x+n_y);
  bas_print_newline();

L_40:
  n_i = (1);
  bas_lim[0]=(3); bas_stp[0]=(1);
L_for_0_head:
  if(!(bas_stp[0]>0? n_i<=bas_lim[0] : n_i>=bas_lim[0])) goto L_for_0_end;
  bas_print_num(n_i);
  bas_print_newline();
  n_i += bas_stp[0];
  goto L_for_0_head;
L_for_0_end: ;

L_50:
  if (n_x>5) {
  bas_print_str("x>5");
  bas_print_newline();
  }
  bas_print_str("fatto");
  bas_print_newline();

L_60:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
