/* generato da bas2c — sorgente: demo/str_ops.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

char s_a[256];
char s_b[256];
char s_c[256];

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* REM *** confronto e concatenazione stringhe *** */

L_20:
  snprintf(s_a,sizeof s_a,"%s","hello");

L_30:
  snprintf(s_b,sizeof s_b,"%s","world");

L_40:
  bas_print_str("a$=");
  bas_print_str(s_a);
  bas_print_newline();

L_50:
  bas_print_str("b$=");
  bas_print_str(s_b);
  bas_print_newline();

L_60:
  bas_print_str("a$+b$=");
  bas_print_str(bas_concat(s_a,s_b));
  bas_print_newline();

L_70:
  if ((strcmp(s_a,"hello")==0)) {
  bas_print_str("a$ e hello");
  bas_print_newline();
  }

L_80:
  if ((strcmp(s_a,"world")!=0)) {
  bas_print_str("a$ non e world");
  bas_print_newline();
  }

L_90:
  snprintf(s_c,sizeof s_c,"%s",bas_concat(bas_concat(s_a," "),s_b));

L_100:
  bas_print_str("c$=");
  bas_print_str(s_c);
  bas_print_newline();

L_110:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
