// Project the two cloth edges in screen space and shade the continuous
// surface in material coordinates. One cut at the fly leaves two free tips.
void flag(double t){
 const double pole=1410.6, top=108;
 color(0x2c1920);rect(pole-2.4,top-11,4.8,225);
 color(0xffaf54);rect(pole-2.4,top-11,1.4,225);
 color(0x6c361a);dot(pole,top-12,4.4);color(0xffcb73);dot(pole-1,top-13,2.7);
 for(int u:{0,1}){color(0xe49a47);rect(pole-3.3,top+u*103,7,3);}
 const double gust=.34*sin(2*t)+.13*sin(5*t);
 auto edge=[&](double s,double v){
  double p=s*9.3-3*t+gust;
  double x=pole+1+s*(265+9*sin(2*t)+4*cos(3*t))-s*7*sin(p+.9*v);
  double y=top+105*v-18*s+s*(16*sin(p+.3*v)+7*sin(16*s-5*t+v)+4*sin(21*s-7*t+v*3))+9*s*v;
  l(x,y);
 };
 cairo_save(c);cairo_new_path(c);
 for(int i=0;i<=320;i++)edge(i/320.,0);
 for(int i=320;i>=158;i--)edge(i/320.,.5-(i-158)/324.);
 for(int i=158;i<=320;i++)edge(i/320.,.5+(i-158)/324.);
 for(int i=320;i>=0;i--)edge(i/320.,1);
 cairo_close_path(c);cairo_clip(c);
 // Use cross-lighting for the folds and a warm translucent selvage.
 for(int j=0;j<94;j++){
  double v=(j*2-44)/105.;
  auto g=cairo_pattern_create_linear(pole,0,pole+280,0);
  for(int i=0;i<=108;i++){
   double s=i/108.,p=s*9.6-3*t+gust+v*.58;
   double f=.54+.32*sin(p+.7)+.13*sin(17*s-5*t+1.5*v)+.05*cos(34*s-7*t+v*3);
   double b=clamp(f+.1*(1-v),0.,1.);
   cairo_pattern_add_color_stop_rgb(g,s,.66+.34*min(1.,1.44*b),.115+.45*b*b,.018+.078*b*b);
  }
  cairo_set_source(c,g);rect(pole-2,top-44+2*j,300,2.05);cairo_pattern_destroy(g);
 }
 for(int j=0;j<50;j++){
  color(0xffdf8e,.023+.018*sin(j*.6));cairo_new_path(c);
  for(int i=0;i<=120;i++)edge(i/120.,j/50.);
  pen(.65);
 }
 for(int side=0;side<2;side++){
  color(0xffcf6b,side?.43:.88);
  for(int i=0;i<=240;i++)edge(i/240.,side?.99:.009);
  pen(side?1.3:2.2);
 }
 color(0xf1912d,.84);rect(pole+1,top,3,106);cairo_restore(c);
}
void plate(){
 auto image=cairo_image_surface_create_from_png("Sahyadri-source.png");
 if(cairo_surface_status(image)!=CAIRO_STATUS_SUCCESS)exit(7);
 cairo_save(c);cairo_scale(c,W/double(cairo_image_surface_get_width(image)),H/double(cairo_image_surface_get_height(image)));
 cairo_set_source_surface(c,image,0,0);cairo_pattern_set_extend(cairo_get_source(c),CAIRO_EXTEND_PAD);
 cairo_pattern_set_filter(cairo_get_source(c),CAIRO_FILTER_BEST);cairo_paint(c);cairo_restore(c);cairo_surface_destroy(image);
 auto g=cairo_pattern_create_linear(0,824,0,H);
 stop(g,0,0x070812,0);stop(g,1,0x06070b,.64);paint(g);
}
