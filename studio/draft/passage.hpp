#pragma once
// Currents cut a river through the seal before laying down growth rings.
// A single seed survives in the ash and takes the place of the first
// chorus' plankton. Its branches anticipate the final tree of contact.
namespace passage {
using namespace tide;
// A single changing section through the pine. Use a fixed contour for
// each year: newer growth can spread around old growth, but last year's
// cell walls do not drift or twinkle as the light crosses the hillside.
inline Pt grain(double year,double a){
 double r=3+year*3.72;
 double swell=.036*sin(3*a+.8)+.041*sin(4*a-.052*year)+.012*sin(9*a+.56);
 double burr=.007*sin(18*a+.07*year)+.003*sin(29*a-.06*year);
 double radius=r*(1+swell+burr)+.72*sin(1.4*year)+.33*sin(2.9*year+3*a);
 // The first spring is off-centre. Later seasons fill the leeward side.
 double offset=sq(1-year/34.);
 return {720-10*offset+cos(a)*radius,197+6*offset+sin(a)*radius};
}
inline void pine(cairo_t*c,double t,double age){
 // The underlying symbol is a separate, stationary drawing. Lay down
 // the sapwood as it grows so the drawings do not show through each
 // other. Feather the advancing rim into the surrounding parchment.
 double edge=clamp((t-109.1)/.31,0.,33.);
 double radius=15+3.86*edge;
 double wash=E(109.9,115.2,t)*E(132.8,128.5,t);
 auto *paper=cairo_pattern_create_radial(710,203,0,720,197,radius*1.14);
 cairo_pattern_add_color_stop_rgba(paper,0,.81,.58,.32,wash);
 cairo_pattern_add_color_stop_rgba(paper,.13,.88,.71,.48,wash);
 cairo_pattern_add_color_stop_rgba(paper,.55,.93,.8,.59,wash);
 cairo_pattern_add_color_stop_rgba(paper,.85,1,.91,.74,wash);
 cairo_pattern_add_color_stop_rgba(paper,1,1,.94,.79,0);
 cairo_set_source(c,paper);cairo_paint(c);cairo_pattern_destroy(paper);
 // The light and dark edges mark earlywood and denser latewood.
 double relief=1-.4*E(119.98,123.4,t);
 for(int i=1;i<=33;++i){
   double life=age*E(109.1+.31*i,110.52+.31*i,t);
   if(life<.002)continue;
   double width=.75+.75*rn(79*i);
   double density=(.54+.35*rn(71*i))*relief;
   for(int part=0;part<2;part++){
     double year=i-(part==0?.27:0);
     for(int j=0;j<240;j++){
       Pt p=grain(year,tau*j/240.);
       if(j==0)cairo_move_to(c,p.x,p.y);else cairo_line_to(c,p.x,p.y);
     }
     cairo_close_path(c);
     ink(c,part==0?0xffedc8:0x6a3c1d,life*(part==0?.63*relief:density));
     cairo_set_line_width(c,part==0?1.16:width);cairo_stroke(c);
   }
   // Short fibres parallel the older wall rather than forming a
   // second, equally weighted contour.
   for(int j=0;j<i;j++){
     double theta=tau*rn(271*i+j),from=i-.53-.22*rn(119*i+j);
     double span=(2.1+rn(73*i+j)*8.5)/(3+i*3.82);
     for(int p=0;p<=5;p++){
       Pt q=grain(from,theta+span*p/5.);
       if(p==0)cairo_move_to(c,q.x,q.y);else cairo_line_to(c,q.x,q.y);
     }
     ink(c,j%3?0x663d21:0xfff1d3,life*relief*(.18+.34*rn(79*i+53*j)));
     cairo_set_line_width(c,.52+.59*rn(j*13+i));cairo_stroke(c);
   }
 }
 // Narrow medullary rays pick up a moving band of sunlight. Each one
 // stays anchored to a particular pair of annual rings.
 for(int j=0;j<166;j++){
   double ray=rn(j*11+5)*tau,year=2+27*sqrt(rn(j*11+9));
   double last=year+.6+2.56*rn(j*11+7);
   double life=age*E(109.1+.31*last,110.52+.31*last,t);
   if(life<=.002)continue;
   double light=.5+.5*cos(ray-.68*(t-115.));
   Pt p=grain(year,ray),q=grain(last,ray+.007*R(j));
   seg(c,p.x,p.y,q.x,q.y,.62+rn(j*11+8)*.42,0x81582f,life*.57);
   seg(c,p.x-.59,p.y-.31,q.x-.59,q.y-.31,.72,0xffefd2,life*(.31+.47*light));
 }
 for(int i=0;i<13;i++){
   double a=tau*rn(i+5),r=3.8*rn(i+91);
   dab(c,710+cos(a)*r,203+sin(a)*r,.49+rn(i),0x704122,age*.72);
 }
}
inline void river(cairo_t*c,double t){
 double rain=B(t,99.8,105.74,110.6,115.);
 double age=B(t,109.9,115.2,125.6,132.8);
 if(rain+age<.002)return;
 cairo_save(c);cairo_arc(c,720,197,139,0,tau);cairo_clip(c);
 if(rain>.001){
   haze(c,720,204,153,162,0x435675,.66*rain);
   for(int n=0;n<94;n++){
     double dx=R(11*n),offset=rn(11*n+1);
     double u=rem(t*(.147+.033*offset)+offset);
     auto stream=[&](double u){
       double v=E(0,.66,u);
       double x=739.-44*u+v*(39*sn(u*13-.26*t)+17*sn(u*21.6-.3*t)+5*sn(u*47+.5*t));
       return Pt{x+dx*(4+35*u*u),76+257*u};
     };
     for(int j=0;j<12;j++){
       double v=u-.009*j;if(v<0)break;
       auto q=stream(v),p=stream(v+.01);
       seg(c,q.x,q.y,p.x,p.y,.44+1.32*v,n%4?shine:0x544730,rain*(1-j/12.)*.86*E(0,.38,v));
     }
   }
   double radius=25+26*E(106.91,110.49,t);
   ring(c,720,197,radius,1.4,pearl,.91*rain);
   for(int i=0;i<5;i++){
     double u=rem((t-106)*.16+i*.2);
     orbit(c,720,197,radius+56*u,radius+56*u,.64,shine,rain*sq(1-u),t*.73+3*i,3.8);
   }
 }
 if(age>.001)pine(c,t,age);
 cairo_restore(c);
}
inline void recovery(cairo_t*c,double t){
 double a=B(t,146.25,148.5,162.94,170.61); if(a<.001)return;
 double shoot=E(148.2,154.94,t);
 double ox=720.,oy=235.,top=oy-shoot*133;
 auto trunk=[&](double u){
   return Pt{ox+u*(9*sin(9*u)+6*sin(1.57*t-u*3)),oy-u*133};
 };
 cairo_save(c);cairo_arc(c,720,197,139,0,tau);cairo_clip(c);
 dab(c,720,197,144,0xfff0ce,.66*a);
 haze(c,ox,oy,68,64,gold,a);
 for(int j=0;j<7;j++){
   double x=ox,y=oy,age=(t-147.-.8*rn(j))*.18;
   for(int i=0;i<50;i++){
     double u=i/50.,w=E(u,u+.07,age);if(w==0)break;
     double dx=(j-3)*.59+R(i+92*j)*1.38,dy=1.2+rn(i+7*j)*.68;
     seg(c,x,y,x+dx*w,y+dy*w,1.71*(1-u)+.34,umber,.74*a);
     x+=dx;y+=dy;
     if(i%5==3)seg(c,x,y,x+dx*6-5,y+dy*4,.82,0x9d5e2e,.75*a*E(u,u+.21,age));
   }
 }
 for(int n=0;n<48;n++){
   double u=n/48.*shoot;
   auto p=trunk(u),q=trunk(u+shoot/48);
   seg(c,p.x,p.y,q.x,q.y,1.1+3*(1-u),0x50502a,a);
   seg(c,p.x-.8,p.y,q.x-.8,q.y,1.21,pearl,a*.84);
 }
 for(int i=0;i<16;i++){
   double born=149.20+.53*i,v=E(born,born+2.91,t);
   if(v<.001)continue;
   int dir=i%2?1:-1;
   Pt p=trunk(min(shoot,.14+.055*i));double length=v*(58+24*sn(.27*i+.24));
   double angle=-1.03+.84*v-.44*(i/16.)+.18*sn(1.92*t-.46*i);
   cairo_save(c);cairo_translate(c,p.x,p.y);cairo_scale(c,dir,1);cairo_rotate(c,angle);
   auto leaf=[&](double u){return -length*.127*sin(M_PI*u);};
   double width=(7+9*rn(17*i+4))*v;
   cairo_move_to(c,0,0);cairo_curve_to(c,length*.27,-2.14*width,length*.72,-width,length,0);
   cairo_curve_to(c,length*.72,.37*width,length*.24,width*.67,0,0);
   ink(c,i%3?0x717343:0x876b35,.87*a);cairo_fill_preserve(c);
   ink(c,umber,.74*a);cairo_set_line_width(c,.82);cairo_stroke(c);
   for(int j=0;j<16;j++){
     double u=j/16.,d=(j+1)/16.;
     seg(c,u*length,leaf(u),d*length,leaf(d),.85,pearl,.97*a);
     if(j>1&&j<14){
       seg(c,u*length,leaf(u),(u+.12)*length,leaf(u)+sin(u*M_PI)*width*(j%2?.84:-.47),.6,pearl,.76*a);
     }
   }
   if(v<1)spark(c,length,0,4.3,sin(v*M_PI)*a);
   cairo_restore(c);
 }
 haze(c,ox,top,25,22,shine,.86*a);
 oval(c,ox,oy,7,3.7,0x86502b,a);spark(c,ox-1,oy-1,5,a);
 cairo_restore(c);
}
}
