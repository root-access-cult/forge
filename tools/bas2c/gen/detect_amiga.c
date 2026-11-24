/* generato da bas2c — sorgente: demo/detect_amiga.bas */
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
  ; /* TODO(fase2): WINDOW 1, "titolo" */

L_20:
  ; /* TODO(fase2): PALETTE 0, 0, 0, 0 */

L_30:
  ; /* TODO(fase2): SCREEN 1, 640, 256, 4, 2 */

L_40:
  bas_color((int)(3));
  bas_line_rel_s((int)(100),(int)(100));

L_50:
  bas_print_str("ciao");
  bas_print_newline();

L_60:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
