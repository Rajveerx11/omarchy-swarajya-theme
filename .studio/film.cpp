#include "landscape.h"

// The plate's printed lettering and edges supply the gold layer's coverage.
// Coordinates are in the original 1065 px scan. The border follows the
// impression, including its slightly irregular corners. Omit the page caption.
Layer historicalSeal(){
 constexpr int size=1065;
 Layer seal=cairo_image_surface_create(CAIRO_FORMAT_A8,size,size);
 auto data=cairo_image_surface_get_data(seal);
 for(int y=0;y<size;++y){
  if(fread(data+cairo_image_surface_get_stride(seal)*y,1,size,stdin)!=size) exit(2);
 }
 cairo_surface_mark_dirty(seal);
 return seal;
}
void oct(double r){
 for(int i=0;i<8;i++){double a=(i+.5)*tau/8;l(r*cos(a),r*sin(a));}
 cairo_close_path(c);
}
void stamp(Layer mask){
 auto pat=cairo_pattern_create_for_surface(mask);
 cairo_pattern_set_filter(pat,CAIRO_FILTER_BEST);
 cairo_mask(c,pat);cairo_pattern_destroy(pat);
}
void medal(Layer mask,double t,double k,double phase,bool clean=false){
 double a=ease(t/.6),light=exp(-4*t),q=ease((t-.38)/2.48);
 cairo_save(c);cairo_translate(c,960,540-72*k);
 double z=(.95+.05*a+.022*q)*(1-k)+.535*k;cairo_scale(c,z,z);
 if(!clean){
 haze(0,0,840,712,0xbf4305,.55+.3*light);
 for(int i=0;i<8;i++){
  cairo_save(c);cairo_rotate(c,i*tau/8);
  haze(342,0,635,29+9*sin(i+t*2)*(1-k)+k*sin(i+phase),0xff9f31,.085+.6*light);
  cairo_restore(c);
 }
 }
 color(0x1b0c0a,.84*k);oct(420);cairo_fill(c);
 color(0xeeb465,(.54+.36*k)*a);oct(407+12*a);pen(1+1.6*k);
 color(0xffca69,(.28+.36*k)*a);oct(425+12*a);pen(1+1.6*k);
 for(int i=0;i<8;i++){
  cairo_save(c);cairo_rotate(c,(i+.5)*tau/8);
  color(0xffb956,a);m(416,0);l(428,-4);l(440,0);l(428,4);cairo_fill(c);
  cairo_restore(c);
 }
 color(0x170e0c);oct(380);cairo_fill(c);
 if(clean){cairo_save(c);oct(379);cairo_clip(c);}
 haze(-110,-130,530,509,0x983306,.43);
 if(clean)cairo_restore(c);
 cairo_save(c);
 const double factor=0.946;
 cairo_scale(c,factor,factor);
 cairo_translate(c,-530,-474);
 m(169,326);l(365,113);l(691,109);l(895,316);l(884,636);
 l(664,835);l(364,840);l(169,619);cairo_close_path(c);
 color(0x150c09);cairo_fill_preserve(c);cairo_clip(c);
 auto g=cairo_pattern_create_linear(172,108,388,829);
 stop(g,0,0xc5751b);stop(g,.24,0xffdc85);stop(g,.44,0xffefaa);stop(g,.59,0xe19a43);stop(g,.79,0xffcd67);stop(g,1,0xbf651b);
 cairo_set_source(c,g);stamp(mask);cairo_pattern_destroy(g);
 double x=(-230+1840*q)*(1-k)+k*(530-790*cos(phase));
 g=cairo_pattern_create_linear(x-137,108,x+137,192);
 stop(g,0,0xfffad8,0);stop(g,.5,0xfffad8,.73-.56*k);stop(g,1,0xfffad8,0);
 cairo_set_source(c,g);stamp(mask);cairo_pattern_destroy(g);
 cairo_restore(c);
 cairo_restore(c);
 if(k>=1)return;
 cairo_save(c);cairo_translate(c,960,540);srand(97);
 for(int i=0;i<280;i++){
  double ang=u()*tau,r=416+u()*680+u()*96*a;
  double x=r*cos(ang)+19*t,y=r*sin(ang)-(21+u()*33)*t;
  double flicker=u(),radius=u();
  double visibility=ease((max(abs(x),abs(y))-359)/42);
  double b=visibility*(1-k)*(.55+.43*sin(flicker*tau+3*t)),size=.6+1.6*radius;
  haze(x,y,size*5,size*5,0xff6806,.52*b);color(0xffad45,b);dot(x,y,size);
 }
 haze(0,0,1120,820,0xffb940,.38*light*(1-k));
 cairo_restore(c);
}
#include <pango/pangocairo.h>
#include <fontconfig/fontconfig.h>

// Shape the Marathi word once. Use its ink bounds to center the lettering.
Layer inscription(){
 if(!FcConfigAppFontAddFile(nullptr,(FcChar8*)"fonts/TiroDevanagariMarathi-Regular.ttf"))exit(3);
 auto art=layer();use(art);
 auto layout=pango_cairo_create_layout(c);
 auto font=pango_font_description_from_string("Tiro Devanagari Marathi");
 pango_font_description_set_absolute_size(font,125*PANGO_SCALE);
 pango_context_set_language(pango_layout_get_context(layout),pango_language_from_string("mr"));
 pango_layout_set_font_description(layout,font);
 pango_layout_set_text(layout,"जगदंब",-1);
 if(pango_layout_get_unknown_glyphs_count(layout))exit(4);
 PangoRectangle r;
 pango_layout_get_pixel_extents(layout,&r,nullptr);
 cairo_translate(c,960,780);
 haze(0,5,487,171,0x0c070c,.94);
 haze(0,5,300,115,0x190f19,.9);
 m(-r.x-r.width*.5,-r.y-r.height*.5);
 pango_cairo_layout_path(c,layout);
 cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);
 color(0x190e0d,.91);cairo_set_line_width(c,5);cairo_stroke_preserve(c);
 auto g=cairo_pattern_create_linear(-16,-56,12,46);
 stop(g,0,0xe79437);stop(g,.27,0xffda80);stop(g,.52,0xffefaf);
 stop(g,.76,0xffca68);stop(g,1,0xcd7423);
 cairo_set_source(c,g);cairo_fill_preserve(c);pen(1.2);
 cairo_pattern_destroy(g);pango_font_description_free(font);g_object_unref(layout);
 // Matched tapering flourishes, inspired by broad-pen manuscript strokes.
 for(int side:{-1,1}){
  cairo_save(c);cairo_scale(c,side,1);
  cairo_translate(c,r.width*.5+26,11);
  color(0xffce76);m(-7,0);l(3,-5);l(13,0);l(3,5);cairo_fill(c);
  m(14,0);cairo_curve_to(c,28,-8,57,-1,129,0);cairo_curve_to(c,53,0,32,4,14,0);cairo_fill(c);
  for(int j:{-1,1}){
   cairo_save(c);cairo_scale(c,1,j);
   m(20,4);cairo_curve_to(c,38,5,40,16,68,9);cairo_curve_to(c,43,12,41,-1,20,4);cairo_fill(c);
   dot(15,8,1.65);cairo_restore(c);
  }
  cairo_restore(c);
 }
 return art;
}
// Glowing ash drifts across the dark field, clear of the seal and wordmark.
void ash(double a) {
 srand(88);
 for(int i=0;i<196;i++){
  double f=fmod(u()+a/tau+1.,1.),z=.23+u()*.77;
  double x=u()*W+50*z*sin(2*a+i)+63*f,y=1130-f*(380+u()*840);
  double r=(.5+2*z*z),g=sin(f*M_PI)*(.46+.33*sin(i+4*a))*ease((abs(x-960)-213)/135);
  haze(x,y,8*r,8*r,0xff5d10,.35*g);
  color(0xffbc5a,g);dot(x,y,r*.79);
 }
}
int main(int argc,char**argv){
 string mode=argc>1?argv[1]:"still";
 auto mask=historicalSeal(),night=layer(),land=layer(),out=layer(),name=inscription();
 use(night);color(0x07070c);cairo_paint(c);haze(960,540,1140,778,0x54220f,.74);grain(night);
 srand(1);use(land);plate();use(out);
 bool intro=mode=="seal",open=mode=="fort",saver=mode=="saver";
 int count=intro?180:open?84:mode=="loop"?576:saver?288:1;
 for(int i=0;i<count;i++){
  double t=intro?i/48.:3.75;
  double k=intro?ease((i-128)/52.):1;
  double phase=tau*(i-(intro?180:0))/(saver?288.:576.);
  if(mode=="lock"||mode=="land"){
   show(land);motion(0);
   if(mode=="lock"){
    color(0x0a0711,.47);cairo_paint(c);haze(960,540,784,856,0x07070d,.94);
   }
  }else if(mode=="badge"){
   // Transparent seal for the terminal and the session lock.
   cairo_translate(c,-960,-396);cairo_scale(c,2,2);medal(mask,t,1,0,true);
  }else if(open){
   double p=i/84.,sc=1+.047*ease(p);
   cairo_save(c);cairo_translate(c,1190,408);cairo_scale(c,sc,sc);cairo_translate(c,-1190,-408);
   show(land);motion(phase);cairo_restore(c);
   color(0x08070d,.96*(1-ease(p/.31)));cairo_paint(c);
  }else{
   if(k<1 || saver || mode=="dusk")show(night);
   if(saver||mode=="dusk"){
    color(0x050509,.65);cairo_paint(c);ash(phase);
   }else if(k>0){
    if(k<1)cairo_push_group(c);
    show(land);motion(phase);
    haze(960,482,558,544,0x110911,.86);
    if(k<1){cairo_pop_group_to_source(c);cairo_paint_with_alpha(c,k);}
   }
   medal(mask,t,k,phase);
   if(k>0)show(name,ease((k-.44)/.56),0,18*(1-k));
  }
  if(intro && i==76)cairo_surface_write_to_png(out,"Rajmudra-4K.png");
  if(count==1)cairo_surface_write_to_png(out,(mode+"-4K.png").c_str());
  else{
   cairo_surface_flush(out);
   if(fwrite(cairo_image_surface_get_data(out),4,W*H*S*S,stdout)!=W*H*S*S)return 5;
  }
 }
}
