/* generato da bas2c — sorgente: demo/control.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_x;
double n_n;
double n_i;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* REM *** MOD + ON GOTO + WHILE/WEND *** */

L_20:
  bas_cls();

L_30:
  bas_print_str("10 MOD 3 =");
  bas_print_num(fmod((10),3));
  bas_print_newline();

L_40:
  bas_print_str("17 MOD 5 =");
  bas_print_num(fmod((17),5));
  bas_print_newline();

L_50:
  n_x = (2);

L_60:
  switch((int)(n_x)){
    case 1: goto L_100; break;
    case 2: goto L_200; break;
    case 3: goto L_300; break;
  }

L_70:
  bas_print_str("non qui");
  bas_print_newline();

L_80:
  goto L_400;

L_100:
  bas_print_str("ramo 1");
  bas_print_newline();

L_110:
  goto L_400;

L_200:
  bas_print_str("ramo 2 (x=2)");
  bas_print_newline();

L_210:
  goto L_400;

L_300:
  bas_print_str("ramo 3");
  bas_print_newline();

L_310:
  goto L_400;

L_400:
  n_n = (0);

L_410:
  n_i = (0);

L_420:
L_while_0_head:
  if(!(n_i<5)) goto L_while_0_end;

L_430:
  n_n = (n_n+n_i);

L_440:
  n_i = (n_i+1);

L_450:
  goto L_while_0_head;
L_while_0_end: ;

L_460:
  bas_print_str("somma 0..4 =");
  bas_print_num(n_n);
  bas_print_newline();

L_470:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
