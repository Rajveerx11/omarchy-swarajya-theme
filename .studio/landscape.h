#include <cairo.h>
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <string>
#include <vector>
using namespace std;
constexpr int W=1920,H=1080;
constexpr double tau=2*M_PI;
using Layer=cairo_surface_t*;
constexpr int S=2;
Layer layer(){auto p=cairo_image_surface_create(CAIRO_FORMAT_ARGB32,W*S,H*S);cairo_surface_set_device_scale(p,S,S);return p;}
cairo_t *c;
void use(Layer s){if(c)cairo_destroy(c); c=cairo_create(s);}
double u(){return rand()/double(RAND_MAX);}
double ease(double t){t=clamp(t,0.,1.); return t*t*(3-2*t);}
void color(int h,double a=1){cairo_set_source_rgba(c,(h>>16)/255.,(h>>8&255)/255.,(h&255)/255.,a);}
void stop(cairo_pattern_t *g,double t,int h,double a=1){cairo_pattern_add_color_stop_rgba(g,t,(h>>16)/255.,(h>>8&255)/255.,(h&255)/255.,a);}
void paint(cairo_pattern_t *g){cairo_set_source(c,g);cairo_paint(c);cairo_pattern_destroy(g);}
void show(Layer s,double a=1,double x=0,double y=0){cairo_set_source_surface(c,s,x,y);cairo_paint_with_alpha(c,a);}
void m(double x,double y){cairo_move_to(c,x,y);}
void l(double x,double y){cairo_line_to(c,x,y);}
void pen(double r=1){cairo_set_line_width(c,r);cairo_stroke(c);}
void rect(double x,double y,double w,double h){cairo_rectangle(c,x,y,w,h);cairo_fill(c);}
void dot(double x,double y,double r,double w=0){cairo_arc(c,x,y,r,0,tau); if(w)pen(w);else cairo_fill(c);}
void haze(double x,double y,double w,double h,int col,double a){
 cairo_save(c);cairo_translate(c,x,y);cairo_scale(c,w,h);
 auto g=cairo_pattern_create_radial(0,0,0,0,0,1);stop(g,0,col,a);stop(g,.5,col,a*.34);stop(g,1,col,0);
 cairo_rectangle(c,-1,-1,2,2);cairo_clip(c);paint(g);cairo_restore(c);
}
void grain(Layer s){
 cairo_surface_flush(s);auto p=cairo_image_surface_get_data(s);
 for(int i=0;i<W*H*S*S;i++,p+=4){
  int v=int((u()+u()-1)*12);
  for(int j=0;j<3;j++)p[j]=clamp(p[j]+v,0,255);
 }
 cairo_surface_mark_dirty(s);
}
#include "fabric.h"
void motion(double a){
 srand(66);
 for(int i=0;i<28;i++){
  double x=200+u()*1420,y=701+u()*248;
  haze(x+63*sin(a+i*.32),y+8*cos(a+i),150+u()*371,8+u()*52,0xd79975,.056*u()+.022);
 }
 for(int j=0;j<9;j++)haze(280+48*j+68*sin(a+j*.35),556+29*j+9*cos(a+j),290,17,0xff9e5c,.092);
 flag(a);
 for(int i=0;i<7;i++){
  double x=289+u()*217+25*cos(a+.5*i),y=332+u()*103+11*sin(a+i*.7),w=4+u()*9,h=w*(.37+.24*cos(4*a+i));
  color(0x241c20);m(x-w,y-h);cairo_curve_to(c,x-w*.55,y-h,x-w*.26,y-h*.77,x,y);cairo_curve_to(c,x+w*.33,y-h*.77,x+w*.5,y-h,x+w,y-h);
  cairo_curve_to(c,x+w*.6,y-h*.67,x+w*.4,y-h*.55,x,y+2.4);cairo_fill(c);
 }
 for(int i=0;i<136;i++){
  double k=fmod(u()+a/tau+1,1.),x=u()*W+85*k+18*sin(2*a+i),y=1150-k*(170+u()*530);
  double v=sin(k*M_PI)*(.5+.32*sin(3*a+i));double r=.42+pow(u(),2)*2.05;
  haze(x,y,6*r,6*r,0xff5c08,v*.43);color(0xff9d32,v);dot(x,y,r);
 }
}
