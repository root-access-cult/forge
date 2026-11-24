/* generato da bas2c — sorgente: demo/strings.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"


int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* REM *** funzioni stringa *** */

L_20:
  bas_print_str("LEN(hello)=");
  bas_print_num(bas_len("hello"));
  bas_print_newline();

L_30:
  bas_print_str("LEFT(hello,3)=");
  bas_print_str(bas_left("hello",3));
  bas_print_newline();

L_40:
  bas_print_str("RIGHT(world,5)=");
  bas_print_str(bas_right("world",5));
  bas_print_newline();

L_50:
  bas_print_str("MID(hello,2,3)=");
  bas_print_str(bas_mid("hello",2,3));
  bas_print_newline();

L_60:
  bas_print_str("ASC(A)=");
  bas_print_num(bas_asc("A"));
  bas_print_newline();

L_70:
  bas_print_str("CHR$(65)=");
  bas_print_str(bas_chr(65));
  bas_print_newline();

L_80:
  bas_print_str("VAL(123)=");
  bas_print_num(bas_val("123"));
  bas_print_newline();

L_90:
  bas_print_str("SPACE$(5)=");
  bas_print_str(bas_space(5));
  bas_print_str("<");
  bas_print_newline();

L_100:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
