/* generato da bas2c — sorgente: demo/hello_stop.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_I;

int main(void){
  bas_init();
  goto L_10;

L_10:
  n_I = (0);

L_20:
  n_I = (n_I+1);

L_30:
  bas_print_str("HELLO");
  bas_print_newline();

L_40:
  bas_print_str("WORLD");
  bas_print_newline();

L_50:
  if (n_I<8) goto L_20;

L_60:
  bas_print_str("FATTO");
  bas_print_newline();

L_70:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
