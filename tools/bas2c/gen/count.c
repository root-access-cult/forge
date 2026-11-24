/* generato da bas2c — sorgente: demo/count.bas */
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
  bas_print_str("ITERAZIONE ");
  bas_print_num(n_I);
  bas_print_newline();

L_40:
  if (n_I<5) goto L_20;

L_50:
  bas_print_str("FATTO");
  bas_print_newline();

L_60:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
