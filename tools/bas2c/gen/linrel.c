/* generato da bas2c — sorgente: demo/linrel.bas */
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
  ; /* REM *** LINE relativa: poligono chiuso *** */

L_20:
  bas_cls();

L_30:
  bas_color((int)(15));

L_40:
  bas_print_str("LINE relativa");
  bas_print_newline();

L_50:
  bas_color((int)(14));
  bas_pset_s((int)(150),(int)(120));

L_60:
  bas_color((int)(10));
  bas_line_rel_s((int)(520),(int)(160));

L_70:
  bas_color((int)(11));
  bas_line_rel_s((int)(560),(int)(400));

L_80:
  bas_color((int)(12));
  bas_line_rel_s((int)(200),(int)(440));

L_90:
  bas_color((int)(13));
  bas_line_rel_s((int)(150),(int)(120));

L_100:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
