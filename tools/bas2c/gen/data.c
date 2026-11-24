/* generato da bas2c — sorgente: demo/data.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_a;
char s_b[256];
double n_c;
double n_x;
char s_y[256];
static const char* _bas_data[5] = {
  "42",
  "Hello World",
  "3.14159",
  "99",
  "Ciao"
};
static int _bas_data_idx = 0;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* REM *** test READ/DATA/RESTORE *** */

L_20:
  n_a = atof(_bas_data[_bas_data_idx++]);
  strcpy(s_b, _bas_data[_bas_data_idx++]);
  n_c = atof(_bas_data[_bas_data_idx++]);

L_30:
  bas_print_str("a=");
  bas_print_num(n_a);
  bas_print_newline();

L_40:
  bas_print_str("b$=");
  bas_print_str(s_b);
  bas_print_newline();

L_50:
  bas_print_str("c=");
  bas_print_num(n_c);
  bas_print_newline();

L_60:
  _bas_data_idx = 0;

L_70:
  n_x = atof(_bas_data[_bas_data_idx++]);
  strcpy(s_y, _bas_data[_bas_data_idx++]);

L_80:
  bas_print_str("Dopo RESTORE: x=");
  bas_print_num(n_x);
  bas_print_str(" y$=");
  bas_print_str(s_y);
  bas_print_newline();

L_90:
  ; /* TODO(fase2): DATA 42, "Hello World", 3.14159 */

L_100:
  ; /* TODO(fase2): DATA 99, "Ciao" */

L_110:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
