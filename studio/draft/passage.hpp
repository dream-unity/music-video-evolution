#pragma once
// Currents cut a river through the seal before laying down growth rings.
// A single seed survives in the ash and takes the place of the first
// chorus' plankton. Its branches anticipate the final tree of contact.
namespace passage {
using namespace tide;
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
 if(age>.001){
   for(int i=1;i<=33;++i){
     double r=3+i*3.82,life=age*E(109.1+.31*i,110.52+.31*i,t);
     if(life<.002)continue;
     for(int j=0;j<=136;j++){
       double d=tau*j/136.+.05*sn(t*.4);
       double b=r*(1.+.063*sn(d*3+t*.14)+.051*sn(d*4-i*.07)+.018*sn(d*9+.56)+.012*sn(d*22));
       double x=720+cos(d)*b,y=197+sin(d)*b;
       if(j==0)cairo_move_to(c,x,y);else cairo_line_to(c,x,y);
     }
     cairo_close_path(c);ink(c,i%4==0?0x64451f:0x876331,life*(.49+.24*sn(.87*i-t*2)));
     cairo_set_line_width(c,i%4==0?1.12:.61);cairo_stroke(c);
   }
 }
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
