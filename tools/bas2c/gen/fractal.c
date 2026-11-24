/* generato da bas2c — sorgente: demo/fractal_adapted.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

char s_scelta[256];
double n_modo;
double n_de;
double n_ve;
double n_infl;
double n_pi;
double n_s;
double n_f;
double n_sc;
double n_sd;
double n_cc;
double n_cd;
double n_i;
double n_aa;
double n_bb;
double n_x;
double n_y;
double n_r;
double n_c0;
double n_xs;
double n_ys;
double n_xp;
double n_yp;
char s_qq[256];
double n_dx;
double n_dy;
double n_dd;
double n_t;
double n_m;
double n_l;
double a_y[640];
double a_q[640];
static double FNz(double x,double y){ return (sin(pow((x),2)+pow((y),2))); }
static const char* _bas_data[0] = {
};
static int _bas_data_idx = 0;

int main(void){
  void *bas_ret[256]; int bas_rsp=0;
  double bas_lim[256], bas_stp[256];
  if (bas_init()!=0){ fprintf(stderr,"[bas2c] init fallito\n"); return 1; }
  goto L_100010;

L_100010:
  ; /* DEF FNz -> funzione C */

L_100020:
  bas_cls(); /* SCREEN */

L_100030:
  ; /* TODO(fase2): PALETTE 0, 0, 0, 0 */

L_100040:
  ; /* TODO(fase2): PALETTE 1, 0, 0, 0 */

L_100050:
  ; /* TODO(fase2): PALETTE 2, 0, 1, 0.7 */

L_100060:
  ; /* TODO(fase2): PALETTE 3, 1, 0.4, 0 */

L_100070:
  bas_print_str("[1] DISEGNO DELLO SCHELETRO");
  bas_print_newline();

L_100080:
  bas_print_newline();

L_100090:
  bas_print_str("[2] DISEGNO DELLA SUPERFICIE");
  bas_print_newline();

L_100100:
  bas_print_str("Scegli: ");

L_100110:
  bas_input_str("? ",s_scelta);

L_100120:
  n_modo = (bas_val(s_scelta)+2);

L_100130:
  if (n_modo==4) {
  n_modo = (0);
  }

L_100140:
  bas_print_str("DISEGNO IN CORSO...");
  bas_print_newline();

L_100150:
  bas_input_num("DENSITA' DELLE LINEE [1]-[2]",&n_de);

L_100160:
  n_ve = (n_de/10);

L_100170:
  if (n_ve>0.2) {
  n_ve = (0.1);
  }

L_100180:
  n_infl = (3);

L_100190:
  bas_cls();

L_100200:
  n_pi = (3.14159265358979);

L_100210:
  n_s = (n_pi/(5*n_infl));

L_100220:
  n_f = (n_infl);

L_100230:
  n_sc = (cos(5/2));

L_100240:
  n_sd = (sin(5/2));

L_100250:
  n_cc = (cos(n_pi/4));

L_100260:
  n_cd = (sin(n_pi/4));

L_100270:
  ; /* DIM:  y(639), q(639) */

L_100280:
  if (!(n_modo==0)) goto L_if0_end;

L_100290:
  n_i = (0);
  bas_lim[0]=(639); bas_stp[0]=(1);
L_for_0_head:
  if(!(bas_stp[0]>0? n_i<=bas_lim[0] : n_i>=bas_lim[0])) goto L_for_0_end;

L_100300:
  a_y[(int)(n_i)] = (255);

L_100310:
  n_i += bas_stp[0];
  goto L_for_0_head;
L_for_0_end: ;

L_100320:
  n_i = (0);
  bas_lim[1]=(639); bas_stp[1]=(1);
L_for_1_head:
  if(!(bas_stp[1]>0? n_i<=bas_lim[1] : n_i>=bas_lim[1])) goto L_for_1_end;

L_100330:
  a_q[(int)(n_i)] = (255);

L_100340:
  n_i += bas_stp[1];
  goto L_for_1_head;
L_for_1_end: ;

L_100350:
L_if0_end: ;

L_100360:
  n_aa = (-n_f);
  bas_lim[2]=(n_f); bas_stp[2]=(n_ve);
L_for_2_head:
  if(!(bas_stp[2]>0? n_aa<=bas_lim[2] : n_aa>=bas_lim[2])) goto L_for_2_end;

L_100370:
  n_bb = (-n_f);
  bas_lim[3]=(n_f); bas_stp[3]=(n_ve);
L_for_3_head:
  if(!(bas_stp[3]>0? n_bb<=bas_lim[3] : n_bb>=bas_lim[3])) goto L_for_3_end;

L_100380:
  n_x = (n_aa*n_s);

L_100390:
  n_y = (n_bb*n_s);

L_100400:
  n_r = (FNz(n_x,n_y));

L_100410:
  if (!(n_r==0)) goto L_if1_else;

L_100420:
  n_c0 = (0);

L_100430:
  goto L_if1_end;
L_if1_else:

L_100440:
  n_c0 = (-2*sin(1+n_r)/(n_r/4+1.5)*2);

L_100450:
L_if1_end: ;

L_100460:
  ; /* ' Proiezione 3D -> 2D con mappatura corretta allo schermo */

L_100470:
  n_xs = (320+(n_x*n_cc+n_y*n_cd)*150);

L_100480:
  n_ys = (200-(n_x*n_sc+n_y*n_sd+n_c0)*80);

L_100490:
  if (!(n_bb==-n_f)) goto L_if2_else;

L_100500:
  n_xp = (n_xs);

L_100510:
  n_yp = (n_ys);

L_100520:
  goto L_if2_end;
L_if2_else:

L_100530:
  bas_ret[bas_rsp++]=&&L_100540;
  goto L_20;

L_100540:
  n_xp = (n_xs);

L_100550:
  n_yp = (n_ys);

L_100560:
L_if2_end: ;

L_100570:
  n_bb += bas_stp[3];
  goto L_for_3_head;
L_for_3_end: ;

L_100580:
  n_aa += bas_stp[2];
  goto L_for_2_head;
L_for_2_end: ;

L_100590:
  bas_print_str("Premi INVIO per uscire...");
  bas_print_newline();

L_100600:
  bas_input_str("? ",s_qq);

L_100610:
  goto L_END;

L_20:
  ;

L_100620:
  ; /* ' Disegna linea tra (xp,yp) e (xs,ys) */

L_100630:
  if (!(n_modo==3)) goto L_if3_else;

L_100640:
  bas_color((int)(3));

L_100650:
  bas_line_rel_s((int)(n_xs),(int)(n_ys));

L_100660:
  goto L_if3_end;
L_if3_else:

L_100670:
  ; /* ' Modalità superficie: nasconde le linee posteriori */

L_100680:
  n_dx = (n_xs-n_xp);

L_100690:
  n_dy = (n_ys-n_yp);

L_100700:
  if (fabs(n_dy)>fabs(n_dx)) {
  goto L_30;
  }

L_100710:
  n_dd = (n_dy/n_dx);

L_100720:
  n_t = (1);

L_100730:
  if (n_dx<0) {
  n_t = (-1);
  }

L_100740:
  n_i = (n_xp);
  bas_lim[4]=(n_xs); bas_stp[4]=(n_t);
L_for_4_head:
  if(!(bas_stp[4]>0? n_i<=bas_lim[4] : n_i>=bas_lim[4])) goto L_for_4_end;

L_100750:
  n_m = (n_yp+(n_i-n_xp)*n_dd);

L_100760:
  bas_ret[bas_rsp++]=&&L_100770;
  goto L_40;

L_100770:
  n_i += bas_stp[4];
  goto L_for_4_head;
L_for_4_end: ;

L_100780:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_30:
  ;

L_100790:
  n_dd = (n_dx/n_dy);

L_100800:
  n_t = (1);

L_100810:
  if (n_dy<0) {
  n_t = (-1);
  }

L_100820:
  n_m = (n_yp);
  bas_lim[5]=(n_ys); bas_stp[5]=(n_t);
L_for_5_head:
  if(!(bas_stp[5]>0? n_m<=bas_lim[5] : n_m>=bas_lim[5])) goto L_for_5_end;

L_100830:
  n_l = (n_xp+(n_m-n_yp)*n_dd);

L_100840:
  bas_ret[bas_rsp++]=&&L_100850;
  goto L_40;

L_100850:
  n_m += bas_stp[5];
  goto L_for_5_head;
L_for_5_end: ;

L_100860:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_100870:
L_if3_end: ;

L_100880:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_40:
  ;

L_100890:
  ; /* ' Disegna punto solo se è visibile (non nascosto da punti precedenti) */

L_100900:
  if (!(n_m>a_q[(int)(n_l)])) goto L_if4_end;

L_100910:
  bas_color((int)(2));

L_100920:
  bas_pset_s((int)(n_l),(int)(n_m));

L_100930:
  a_q[(int)(n_l)] = (n_m);

L_100940:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_100950:
L_if4_end: ;

L_100960:
  if (!(n_m<a_y[(int)(n_l)])) goto L_if5_end;

L_100970:
  bas_color((int)(2));

L_100980:
  bas_pset_s((int)(n_l),(int)(n_m));

L_100990:
  a_y[(int)(n_l)] = (n_m);

L_101000:
L_if5_end: ;

L_101010:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_END:
  bas_end();
  return 0;
}
