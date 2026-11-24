/* generato da bas2c — sorgente: demo/rnd.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_i;
double n_x;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* REM *** test RND *** */

L_20:
  ; /* TODO(fase2): RANDOMIZE 42 */

L_30:
  bas_print_str("5 numeri random:");
  bas_print_newline();

L_40:
  n_i = (1);
  bas_lim[0]=(5); bas_stp[0]=(1);
L_for_0_head:
  if(!(bas_stp[0]>0? n_i<=bas_lim[0] : n_i>=bas_lim[0])) goto L_for_0_end;

L_50:
  bas_print_str("  ");
  bas_print_num(bas_rnd());
  bas_print_newline();

L_60:
  n_i += bas_stp[0];
  goto L_for_0_head;
L_for_0_end: ;

L_70:
  bas_print_str("RND senza parentesi:");
  bas_print_newline();

L_80:
  bas_print_str("  ");
  bas_print_num(bas_rnd());
  bas_print_newline();

L_90:
  bas_print_str("  ");
  bas_print_num(bas_rnd());
  bas_print_newline();

L_100:
  bas_print_str("RND in espressione:");
  bas_print_newline();

L_110:
  n_x = (floor(bas_rnd()*100));

L_120:
  bas_print_str("  INT(RND*100) =");
  bas_print_num(n_x);
  bas_print_newline();

L_130:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
