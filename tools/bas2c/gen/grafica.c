/* generato da bas2c — sorgente: demo/grafica.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"


int main(void){
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_10;

L_10:
  bas_cls();

L_20:
  bas_color((int)(15));

L_30:
  bas_print_str("BAS2C - GRAFICA SUL CRT");
  bas_print_newline();

L_40:
  bas_color((int)(11));

L_50:
  bas_color((int)(11));
  bas_line_s((int)(40),(int)(70),(int)(630),(int)(70));
  bas_line_s((int)(630),(int)(70),(int)(630),(int)(500));
  bas_line_s((int)(630),(int)(500),(int)(40),(int)(500));
  bas_line_s((int)(40),(int)(500),(int)(40),(int)(70));

L_60:
  bas_color((int)(10));

L_70:
  bas_color((int)(10));
  bas_circle_s((int)(335),(int)(285),(int)(150));

L_80:
  bas_color((int)(14));

L_90:
  bas_color((int)(14));
  bas_line_s((int)(335),(int)(285),(int)(485),(int)(285));

L_100:
  bas_color((int)(14));
  bas_line_s((int)(335),(int)(285),(int)(335),(int)(135));

L_110:
  bas_color((int)(13));

L_120:
  bas_color((int)(13));
  bas_circle_s((int)(335),(int)(285),(int)(60));

L_130:
  bas_color((int)(12));

L_140:
  bas_color((int)(12));
  bas_pset_s((int)(335),(int)(285));

L_150:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
