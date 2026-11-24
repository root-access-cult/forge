#ifndef BASRT_H
#include <stdint.h>
#define BASRT_H
int bas_init(void);
void bas_end(void);
void bas_flush(void);
void bas_set_canvas(int w,int h);
void bas_cls(void);
void bas_color(int c);
void bas_pset(int x,int y);
void bas_line(int x1,int y1,int x2,int y2);
void bas_circle(int x,int y,int r);
void bas_pset_s(int x,int y);
void bas_line_s(int x1,int y1,int x2,int y2);
void bas_line_rel_s(int x2,int y2);
void bas_circle_s(int x,int y,int r);
void bas_locate(int row,int col);
void bas_print_str(const char*s);
void bas_print_num(double n);
void bas_print_newline(void);
void bas_print_tab(void);
void bas_palette_set(int idx,uint8_t r,uint8_t g,uint8_t b);
int  bas_font_load(const char*path);
int  bas_font_load_slot(int slot,const char*path);
void bas_font_info(int*w,int*h,int*n);
void bas_bold(int on);
const char*bas_font_name(int slot);
const char* bas_left(const char*s,int n);
const char* bas_right(const char*s,int n);
const char* bas_mid(const char*s,int p,int n);
const char* bas_chr(int n);
const char* bas_space(int n);
const char* bas_str(double n);
int  bas_len(const char*s);
int  bas_asc(const char*s);
double bas_val(const char*s);
const char* bas_concat(const char*a,const char*b);
void bas_input_num(const char*prompt,double*out);
void bas_input_str(const char*prompt,char*out);
double bas_rnd(void);
void bas_randomize(double seed);
#endif
