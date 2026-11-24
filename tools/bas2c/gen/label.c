/* generato da bas2c — sorgente: demo/label.bas */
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
  bas_print_str("start");
  bas_print_newline();

L_20:
  bas_ret[bas_rsp++]=&&L_30;
  goto L_100020;

L_30:
  goto L_100010;

L_40:
  bas_print_str("saltato");
  bas_print_newline();

L_100010:
  ;

L_50:
  bas_print_str("fine");
  bas_print_newline();

L_60:
  goto L_END;

L_100020:
  ;

L_70:
  bas_print_str("ciao dal sub");
  bas_print_newline();

L_80:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_END:
  bas_end();
  return 0;
}
