/* generato da bas2c — sorgente: demo/input.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

char s_nome[256];
double n_eta;
double n_a;
double n_b;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* REM *** test INPUT *** */

L_20:
  bas_input_str("Nome: ",s_nome);

L_30:
  bas_input_num("Eta: ",&n_eta);

L_40:
  bas_print_str("Ciao ");
  bas_print_str(s_nome);
  bas_print_str(", hai ");
  bas_print_num(n_eta);
  bas_print_str(" anni");
  bas_print_newline();

L_50:
  ; /* INPUT malformato: INPUT "Primo: ", "Secondo: "; a, b */

L_60:
  bas_print_num(n_a);
  bas_print_str(" + ");
  bas_print_num(n_b);
  bas_print_str(" = ");
  bas_print_num(n_a+n_b);
  bas_print_newline();

L_70:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
