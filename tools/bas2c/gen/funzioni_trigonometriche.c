/* generato da bas2c — sorgente: demo/funzioni_trigonometriche.bas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "basrt.h"

char s_INKEY[256];
char s_a[256];
double n_ss;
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
double n_b;
double n_x;
double n_y;
double n_r;
double n_c;
double n_c0;
double n_xs;
double n_ys;
double n_xp;
double n_yp;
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
  ; /* WINDOW ignorato */

L_100040:
  ; /* TODO(fase2): PALETTE 0, 0, 0, 0 */

L_100050:
  ; /* TODO(fase2): PALETTE 2, 0, 1, 0.7 */

L_100060:
  ; /* TODO(fase2): PALETTE 3, 1, 0.4, 0 */

L_100070:
  ; /* TODO(fase2): LOCATE 5, 1 */

L_100080:
  bas_color((int)(3));

L_100090:
  bas_print_str("[1] DISEGNO DELLO SCHELETRO");
  bas_print_newline();

L_100100:
  bas_print_newline();

L_100110:
  bas_print_str("[2] DISEGNO DELLA SUPERFICIE");
  bas_print_newline();

L_10:
  snprintf(s_a,sizeof s_a,"%s",s_INKEY);

L_100120:
  if ((strcmp(s_a,"")==0)) {
  goto L_10;
  }

L_100130:
  n_ss = (bas_val(s_a)+2);

L_100140:
  if (n_ss==4) {
  n_ss = (0);
  }

L_100150:
  ; /* TODO(fase2): LOCATE 10, 1 */

L_100160:
  bas_color((int)(2));

L_100170:
  bas_print_str("DISEGNO IN CORSO...");
  bas_print_newline();

L_100180:
  bas_input_num("DENSITA' DELLE LINEE [1]-[2]",&n_de);

L_100190:
  n_ve = (n_de/10);

L_100200:
  if (n_ve>0.2) {
  n_ve = (0.1);
  }

L_100210:
  ; /* TODO(fase2): PALETTE 1, 0, 0, 0 */

L_100220:
  n_infl = (3);

L_100230:
  bas_cls();

L_100240:
  n_pi = (3.1415926535897932384626433832795);

L_100250:
  n_s = (n_pi/(5*n_infl));

L_100260:
  n_f = (n_infl);

L_100270:
  n_sc = (cos(5/2));

L_100280:
  n_sd = (sin(5/2));

L_100290:
  n_cc = (cos(n_pi/4));

L_100300:
  n_cd = (sin(n_pi/4));

L_100310:
  if (!(n_ss==0)) goto L_if0_end;

L_100320:
  ; /* DIM:  y(639), q(639) */

L_100330:
  n_i = (0);
  bas_lim[0]=(639); bas_stp[0]=(1);
L_for_0_head:
  if(!(bas_stp[0]>0? n_i<=bas_lim[0] : n_i>=bas_lim[0])) goto L_for_0_end;

L_100340:
  a_y[(int)(n_i)] = (255);

L_100350:
  n_i += bas_stp[0];
  goto L_for_0_head;
L_for_0_end: ;

L_100360:
  n_i = (0);
  bas_lim[1]=(639); bas_stp[1]=(1);
L_for_1_head:
  if(!(bas_stp[1]>0? n_i<=bas_lim[1] : n_i>=bas_lim[1])) goto L_for_1_end;

L_100370:
  a_q[(int)(n_i)] = (255);

L_100380:
  n_i += bas_stp[1];
  goto L_for_1_head;
L_for_1_end: ;

L_100390:
L_if0_end: ;

L_100400:
  n_a = (-n_f);
  bas_lim[2]=(n_f); bas_stp[2]=(n_ve);
L_for_2_head:
  if(!(bas_stp[2]>0? n_a<=bas_lim[2] : n_a>=bas_lim[2])) goto L_for_2_end;

L_100410:
  n_b = (-n_f);
  bas_lim[3]=(n_f); bas_stp[3]=(n_ve);
L_for_3_head:
  if(!(bas_stp[3]>0? n_b<=bas_lim[3] : n_b>=bas_lim[3])) goto L_for_3_end;

L_100420:
  n_x = (n_a*n_s);

L_100430:
  n_y = (n_b*n_s);

L_100440:
  n_r = (FNz(n_x,n_y));

L_100450:
  if (!(n_r==0)) goto L_if1_else;

L_100460:
  n_c = (15);

L_100470:
  goto L_if1_end;
L_if1_else:

L_100480:
  n_c0 = (-2*sin(1+n_r)/(n_r/4+1.5)*2);

L_100490:
L_if1_end: ;

L_100500:
  n_xs = (320+(n_x*n_cc+n_y*n_cd)*120);

L_100510:
  n_ys = (90+(n_x*n_sc+n_y*n_sd+n_c0)*20);

L_100520:
  if (!(n_b==n_f)) goto L_if2_else;

L_100530:
  n_xp = (n_xs);

L_100540:
  n_yp = (n_ys);

L_100550:
  goto L_if2_end;
L_if2_else:

L_100560:
  bas_ret[bas_rsp++]=&&L_100570;
  goto L_20;

L_100570:
  n_xp = (n_xs);

L_100580:
  n_yp = (n_ys);

L_100590:
L_if2_end: ;

L_100600:
  n_b += bas_stp[3];
  goto L_for_3_head;
L_for_3_end: ;

L_100610:
  n_a += bas_stp[2];
  goto L_for_2_head;
L_for_2_end: ;

L_100620:
  ; /* TODO(fase2): BEEP */

L_15:
  snprintf(s_b,sizeof s_b,"%s",s_INKEY);

L_100630:
  if ((strcmp(s_b,"")==0)) {
  goto L_15;
  }

L_100640:
  bas_cls(); /* SCREEN */

L_100650:
  ; /* TODO(fase2): LIST Funzione */

L_100660:
  goto L_END;

L_20:
  ;

L_100670:
  n_dx = (n_xs-n_xp);

L_100680:
  n_dy = (n_ys-n_yp);

L_100690:
  if (fabs(n_dy)>fabs(n_dx)) {
  goto L_30;
  }

L_100700:
  n_dd = (n_dy/n_dx);

L_100710:
  n_t = (1+n_ss);

L_100720:
  if (n_dx<0) {
  n_t = (-1-n_ss);
  }

L_100730:
  n_i = (n_xp);
  bas_lim[4]=(n_xs); bas_stp[4]=(n_t);
L_for_4_head:
  if(!(bas_stp[4]>0? n_i<=bas_lim[4] : n_i>=bas_lim[4])) goto L_for_4_end;

L_100740:
  n_m = (n_yp+(n_i-n_xp)*n_dd);

L_100750:
  bas_ret[bas_rsp++]=&&L_100760;
  goto L_40;

L_100760:
  n_i += bas_stp[4];
  goto L_for_4_head;
L_for_4_end: ;

L_100770:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_30:
  ;

L_100780:
  n_dd = (n_dx/n_dy);

L_100790:
  n_t = (1+n_ss);

L_100800:
  if (n_dy<0) {
  n_t = (-1-n_ss);
  }

L_100810:
  n_m = (n_yp);
  bas_lim[5]=(n_ys); bas_stp[5]=(n_t);
L_for_5_head:
  if(!(bas_stp[5]>0? n_m<=bas_lim[5] : n_m>=bas_lim[5])) goto L_for_5_end;

L_100820:
  n_l = (n_xp+(n_m-n_yp)*n_dd);

L_100830:
  bas_ret[bas_rsp++]=&&L_100840;
  goto L_40;

L_100840:
  n_m += bas_stp[5];
  goto L_for_5_head;
L_for_5_end: ;

L_100850:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_40:
  ;

L_100860:
  if (n_ss==3) {
  bas_ret[bas_rsp++]=&&L_100870;
  goto L_100990;
  }

L_100870:
  if (!(n_m>a_q[(int)(n_l)])) goto L_if3_end;

L_100880:
  bas_color((int)(2));
  bas_pset_s((int)(n_l),(int)(n_m));

L_100890:
  a_q[(int)(n_l)] = (n_m);

L_100900:
  goto L_100960;

L_100910:
L_if3_end: ;

L_100920:
  if (!(n_m<a_y[(int)(n_l)])) goto L_if4_end;

L_100930:
  bas_color((int)(2));
  bas_pset_s((int)(n_l),(int)(n_m));

L_100940:
  a_y[(int)(n_l)] = (n_m);

L_100950:
L_if4_end: ;

L_100960:
  ;

L_100970:
  if (n_m<a_y[(int)(n_l)]) {
  a_y[(int)(n_l)] = (n_m);
  }

L_100980:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_100990:
  ;

L_101000:
  if (!(n_i==n_xp)) goto L_if5_else;

L_101010:
  bas_color((int)(3));
  bas_pset_s((int)(n_xp),(int)(n_yp));

L_101020:
  goto L_if5_end;
L_if5_else:

L_101030:
  bas_color((int)(3));
  bas_line_rel_s((int)(n_xs),(int)(n_ys));

L_101040:
L_if5_end: ;

L_101050:
  if(bas_rsp>0) goto *bas_ret[--bas_rsp];

L_END:
  bas_end();
  return 0;
}
