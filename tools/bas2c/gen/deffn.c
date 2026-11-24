/* generato da bas2c — sorgente: demo/deffn.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

double n_a;
static double FNz(double x,double y){ return (sin(pow((x),2)+pow((y),2))); }
static double FNd(double x){ return (x*2+1); }

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  ; /* DEF FNz -> funzione C */

L_20:
  ; /* DEF FNd -> funzione C */

L_30:
  bas_print_str("FNz(1,1)=");
  bas_print_num(FNz(1,1));
  bas_print_newline();

L_40:
  bas_print_str("FNd(5)=");
  bas_print_num(FNd(5));
  bas_print_newline();

L_50:
  n_a = (2);

L_60:
  bas_print_str("FNz(a,a)=");
  bas_print_num(FNz(n_a,n_a));
  bas_print_newline();

L_70:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
