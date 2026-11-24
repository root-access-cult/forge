/* generato da bas2c — sorgente: demo/detect_gw.bas */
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
  ; /* TODO(fase2): SCREEN 1 */

L_20:
  ; /* TODO(fase2): PLAY "CDEFGAB" */

L_30:
  ; /* TODO(fase2): SOUND 100, 10 */

L_40:
  ; /* TODO(fase2): LOCATE 1, 1 */

L_50:
  ; /* LINE relativa malformata: LINE STEP(10, 10)-(50, 50), 2 */

L_60:
  goto L_END;

L_END:
  bas_end();
  return 0;
}
