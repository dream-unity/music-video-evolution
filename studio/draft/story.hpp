#pragma once
#include "world.hpp"
#include "flight.h"
#include "plants.hpp"
#include "fauna.h"
namespace tide {
constexpr int pearl=0xfffae2,gold=0xffce6c,umber=0x593b22,shine=0xfffff4;
void spark(cairo_t*c,double x,double y,double s,double a,int col=pearl) {
 if(a<.025)return;
 dab(c,x,y,s*.2,col,a);
 haze(c,x,y,s*2,s*2,col,a*.49);
 seg(c,x-s,y,x+s,y,.8,col,a*.7);
 seg(c,x,y-s,x,y+s,.8,col,a*.76);
}
void orbit(cairo_t*c,double x,double y,double rx,double ry,double thickness,int col,double a,double phase=0,double length=tau){
 if(a<.004||rx<.1||ry<.1)return;
 cairo_save(c); cairo_translate(c,x,y);cairo_scale(c,1,ry/rx);
 cairo_arc(c,0,0,rx,phase,phase+length);cairo_restore(c);
 ink(c,col,a);cairo_set_line_width(c,thickness);cairo_stroke(c);
}
void skyart(cairo_t*c,const Grade& k){
 double n=k.night,t=k.t;
 if(n>.002) {
  for(int i=1;i<655;i++){
   double x=rn(11*i)*1496-28+19*sin(.13*t),y=rn(i*11+1)*181.-5+7*cos(.188*t+i*.0007);
   if(x<0||x>=W||y<0)continue;
   double a=n*coastmask[int(y)][int(x)]*(.68+.32*cos(t*(1.3+rn(i*11+2)*1.8)+i));
   double size=.34+.82*rn(i*11+4);
   if(i%19==0)spark(c,x,y,(3.5+4.2*rn(i))*size,a,shine);
   else dab(c,x,y,size,i%5?shine:gold,a);
  }
 }
 double m=k.moon;
 if(m>.002){
   bool first=t<50;double d=first?t-7:(t<200?t-108:t-238);
   double x=(first?437:t<200?900:1000)+d*(t<200&&!first?4:6),y=(first?65:79)-d*2.7;
   double r=first?25:37;
   haze(c,x,y,r*4,r*4,pearl,m*.67);
   if(first){
    cairo_save(c);cairo_set_fill_rule(c,CAIRO_FILL_RULE_EVEN_ODD);cairo_arc(c,x,y,r,0,tau);cairo_clip(c);
    cairo_arc(c,x,y,r,0,tau);cairo_new_sub_path(c);cairo_arc(c,x+9,y-5.5,r-1,0,tau);
    ink(c,pearl,.97*m);cairo_fill(c);cairo_restore(c);
    ring(c,x,y,r,.8,pearl,.35*m);
   }else {
    dab(c,x,y,r,pearl,m*.96);
    for(int i=1;i<=140;i++){
     double u=i*2.4,v=r*sqrt(rn(i+6345))*.88;
     dab(c,x+v*sin(u),y+v*cos(u),.4+3.66*rn(i+772),0x916c46,m*.08);
    }
    ring(c,x,y,r+2,.72,shine,.9*m);
    haze(c,x,340,122,70,pearl,m*.72);
    for(int i=0;i<105;i++){
     double v=rem(i*.061+t*.086),xx=x+(.26+v)*(R(i+896)*63+11*sn(v*34+t*1.6));
     double y=300+v*162+1.5*sn(t*3.1+i);
     seg(c,xx-2,y,xx+4+rn(i)*17,y+.3,1+v*1.3,shine,m*(.35+.63*sin(v*M_PI)));
    }
    double clear=B(t,107,109.35,112.5,115.9);
    for(int i=0;i<5;i++){
      double z=rem(.09*t+i*.2),r=25+z*114;
      orbit(c,x,363,r,r*.223,1.3,shine,clear*sin(z*M_PI),.8*t+i,4.77);
      orbit(c,x,365,r,r*.223,.8,umber,.6*clear*sin(z*M_PI),.8*t+i,4.77);
    }
   }
 }
}
void meteor(cairo_t*c,const Grade&k){
 double t=k.t;if(t<137.5||t>152)return;
 double b=B(t,137.62,139.41,142.94,143.45),u=fcl((t-137.62)/5.38);
 double x=1405-291*u*u,y=16+281*u*u*u;
 if(b>.01){
   double len=66+201*u*u;
   for(int i=0;i<99;i++){
    double dx=R(i*5)*14*(.25+u),dy=R(i*5+1)*13*(.25+u);
    double w=rn(i*5+2)*len*(.94+.06*sin(t*5+i));
    seg(c,x+dx*.68,y+dy*.68,x+w+dx,y-w*(.84+.38*u)+dy,rn(i+1)*2+.55,i%4?gold:0xf39049,b*.21);
    seg(c,x+dx*.2,y+dy*.2,x+w*.68+dx,y-w*(.56+.27*u)+dy,.81,pearl,b*.38);
   }
   for(int i=0;i<73;i++){
    double q=rem(.78*t+rn(17*i+3)),d=10+q*len;
    dab(c,x+d+R(17*i+1)*q*33,y-(.91+.29*u)*d+R(17*i+2)*24*q,1+rn(17*i+4)*2.4,0xf6b54e,b*(1-q));
   }
   haze(c,x,y,95,95,0xffab46,b);haze(c,x,y,51,51,shine,b);
   dab(c,x,y,3+u*10,shine,b);
 }
 double p=max(t-143.,0.),a=E(142.88,143.14,t)*E(146.62,143.72,t);
 if(a<.001)return;
 double v=1-exp(-p*.68);
 haze(c,1114,296,390+370*v,372+296*v,0xffc669,.92*a);
 haze(c,1114,296,225+180*v,223+224*v,shine,k.impact);
 // Backlit ejecta fan out while hotter gas rolls up from the shoreline.
 // Each buoyant volume drifts with the prevailing westerly at altitude.
 for(int j=0;j<111;j++){
   double age=p-.62*rn(17*j+7);
   if(age<0)continue;
   double size=pow(min(1.,age*.75),.64);
   double side=R(17*j+8),up=rn(17*j+9);
   double radius=6+size*(31+41*rn(17*j+10));
   double x=1114+size*(side*(156-65*up)+24*sn(3*age+j)+71*age*up);
   double y=300-size*(26+up*206)-age*31+19*sn(2*age+j);
   double fade=a*E(0,.18,age)*(.65+.35*up);
   int hue=age<.68?(j%3?0xe48731:0xa44e26):(j%3?0x625142:0x513e34);
   haze(c,x,y,radius*1.48,radius*1.21,hue,fade*.84);
   haze(c,x+1,y+radius*.27,radius,radius,.21*age+up>.95?0xe4af6b:0xffdd89,fade*.72);
 }
 haze(c,1114,285,158+101*v,124+122*v,shine,1.2*a*exp(-p*.98));
 haze(c,1114,268,99+86*v,98+91*v,0xffcf6a,1.6*a*exp(-p*1.11));
 for(int i=0;i<2;i++){
   double z=p-i*.29;if(z<=0)continue;
   double r=400*(1-exp(-z*.72));
   // The pressure front piles up a breaking wave, seen obliquely.
   for(int m=0;m<740;m++){
     double q=(m+R(8*m)*.56)*tau/740.,s=sin(q),b=cos(q),radius=r+4.8*sn(m*.103+p*5)+4.2*R(m*5+2);
     double x=1114+radius*1.35*b,y=305+radius*.21*s;
     double h=(5+29*max(0.,s))*(1-exp(-z*4))*exp(-.42*z)*(.63+.37*rn(m));
     double opacity=a*E(.05,.48,z)*exp(-.55*z)*(.55+.44*s);
     seg(c,x,y,x+3*b,y-h,2.+r*.013,0xa07043,opacity*.47);
     seg(c,x,y-3,x+6*b,y-h-4,1.+r*.010,pearl,opacity*.91);
     dab(c,x+6*b,y-h*(1+rn(m*7+6)),.71+1.3*rn(m*7+3),shine,opacity);
   }

 }
 for(int i=0;i<630;i++){
   double q=p-.98*rn(i*5+4);if(q<0)continue;
   double x=1114+q*R(i*5+1)*202,y=294-q*(75+rn(i*5)*249)+q*q*76;
   if(y>321||y<0)continue;
   double d=rn(5*i+3);
   seg(c,x,y,x-2*R(i*5+1),y+5*(1.2-.5*q),.56+2.5*d,i%5?shine:0xdb8430,a*E(350,300,y));
 }
}
void rain(cairo_t*c,const Grade&k){
 double t=k.t;
 if(k.rain>.01){
   for(int i=0;i<900;i++){
    double speed=323+rn(11*i)*340;
    double x=rem(rn(11*i+1)-t*speed*.21/1550)*1550-55,y=rem(rn(11*i+2)+t*speed/553)*553-12;
    double v=rn(i*11+3),a=k.rain*E(515,324,y);
    seg(c,x,y,x-1.9-2.5*v,y+9+12*v,.6+v*.6,i%6?shine:umber,a*(i%6?.63:.24));
   }
   for(int i=0;i<51;i++){
    double u=rem(rn(i*5)+1.51*t);
    orbit(c,rn(i*5+1)*1436,315+rn(i*5+2)*132,u*15,u*3.25,.85,shine,k.rain*(1-u));
   }
 }
 if(k.snow>.01)for(int i=0;i<600;i++){
    double v=rn(i+405),x=rem(rn(9*i+3)+(.02+.017*v)*t)*1510-28+14*sn(t*1.5+i);
    double y=rem(rn(9*i+4)+(.09+v*.11)*t)*492;
    dab(c,x,y,.73+1.66*v,shine,k.snow*E(493,316,y)*(.5+.31*v));
 }
}
// Cut exposed strata along a changing water line. The cliffs are solid
// above the seam and the lower edge disappears into a band of foam.
void shelf(cairo_t*c,cairo_surface_t*rock,double x,double y,double width,double h,double alpha,double t){
 if(alpha<.001)return;
 double left=min(x,x+width),right=max(x,x+width);
 auto coast=[&](double u){
   return y+h*(.818+.035*sn(u*.043+t*1.58)+.034*sn(u*.021-t*1.66)
                  +.018*sn(u*.142+.78*t)+.015*sn(u*.68-t*2.1));
 };
 cairo_save(c);cairo_move_to(c,left,y-3);cairo_line_to(c,right,y-3);
 for(int i=0;i<=160;i++){
    double u=right-(right-left)*i/160; cairo_line_to(c,u,coast(u));
 }
 cairo_close_path(c);cairo_clip(c);
 print(c,rock,x,y,width,h,alpha);
 cairo_restore(c);
 double lower=max(left+5.,856.),upper=min(right-13.,1439.);
 for(int j=0;j<148;j++){
    double u=lower+(upper-lower)*rn(j*32+8)+4*sn(j+t),m=coast(u);
    double a=alpha*(.52+.43*sn(.012*u+t*2.8+.28*j));
    double span=3+15*rn(j*12+1),d=1+2*rn(j*4+5);
    seg(c,u-3,m+d,u+span,coast(u+span)+d,.7+d,pearl,.9*a);
    seg(c,u-1,m+d+2,u+span,coast(u+span)+d+2,.69,umber,.43*a);
 }
}
// Keep all the engraved architecture in register. As the mist clears,
// a continuous moving boundary reveals the waterfront from ground to
// roof. The mist has a feathered edge in every direction.
void city(cairo_t*c,cairo_surface_t*harbor,double t,double opacity){
 static const int w=cairo_image_surface_get_width(harbor),h=cairo_image_surface_get_height(harbor);
 static auto* mask=cairo_image_surface_create(CAIRO_FORMAT_A8,w,h);
 cairo_surface_flush(mask);
 auto* data=cairo_image_surface_get_data(mask);
 int pitch=cairo_image_surface_get_stride(mask);
 float growth=E(234,246.2,t);
 for(int i=0;i<w;i++){
   float x=603.f*i/w;
   float wind=17*sn(.037*x+t*.72)+9*sn(.104*x-t*.53)+3*sn(.193*x+.96*t);
   float leading=-36+growth*232+(1-growth)*(.108*abs(x-277)+wind);
   float bank=4.2f+2.1f*sn(.089*x+t*1.7f)+.8f*sn(.18*x+t);
   float alpha=255*opacity*E(0,39,x);
   for(int j=0;j<h;j++){
     float height=145.f*(h-j)/h;
     data[j*pitch+i]=alpha*E(leading+13,leading-17,height)*E(bank-3,bank+5,height)+.5f;
   }
 }
 cairo_surface_mark_dirty(mask);
 cairo_save(c);
 cairo_translate(c,891,162);cairo_scale(c,603./w,145./h);
 cairo_set_source_surface(c,harbor,0,0);
 cairo_mask_surface(c,mask,0,0);
 cairo_restore(c);
}
void banks(cairo_t*c,const Grade&k){
 static auto*rock=loadPNG("stone.png");static auto*palm=loadPNG("fern.png");static auto*harbor=loadPNG("harbor.png");
 double t=k.t;
 double shore=.49*B(t,29,31,39,42)+B(t,75.4,80.2,143.1,144.55)+B(t,147.8,151.3,202.65,205.52)+B(t,212,216,243,249);
 double garden=B(t,77,84,99,105)+B(t,108,115,142.93,144.34)+B(t,148.21,155,165,172)+.87*B(t,212,219,234,243);
 double now=B(t,234,244.45,256.6,266.2);
 if(now>.01) {
   city(c,harbor,t,.93*now);
   haze(c,1206,302,387,40,pearl,.75*now);
   for(int i=0;i<83;i++){
    double x=953+495*rn(i*6+1);double y=301-rn(i*6+2)*59*gs((x-1217)/120);
    dab(c,x,y,.9,pearl,now*E(241,250,t)*(.45+.37*sin(t*1.7+i)));
   }
 }
 if(shore>.001){
  shelf(c,rock,928,285+30*(1-shore),670,74,.55*shore,t);
  double high=130*(.21+.79*garden);
  print(c,palm,846,369-high,715,high,garden*.92);
  shelf(c,rock,1536,313+(1-shore)*49,-661,105,shore*.98,t);
  haze(c,1078,420,545,52,pearl,.94*shore);
 }
}
void basebank(cairo_t*c,const Grade&k){
 static auto*rock=loadPNG("stone.png");
 print(c,rock,-121,263,922,306,.96);
 // As the last buildings retreat, expose a granite rest for both feet
 // of the returning eagle. The high spot is at x1130, y325.
 double reveal=E(239.8,249.6,k.t);
 if(reveal>.001){
    double h=87*(.46+.54*reveal);
    shelf(c,rock,1101,406-h,416,h,reveal,k.t);
    haze(c,1213,406,259,19,pearl,.63*reveal);
 }
}
void rail(cairo_t*c,const Grade&k){
 double t=k.t,a=B(t,9.6,13.1,30.2,34.15);
 if(a<.002)return;
 auto height=[](double x){return 294.+.125*(425.-x);};
 auto wood=[&](double x,double y,double w,double h,bool post){
    cairo_save(c);cairo_translate(c,x,y);
    if(post)cairo_rotate(c,M_PI/2);
    else{cairo_matrix_t m;cairo_matrix_init(&m,1,-.125,0,1,0,0);cairo_transform(c,&m);}
    cairo_rectangle(c,0,0,w,h);ink(c,0x6a4528,a);cairo_fill(c);
    for(int i=0;i<310;i++){
      double xx=rn(i*5+1)*w,l=rn(i*5+2)*.32*w,v=rn(i*5+3);
      double yy=v*h;
      seg(c,xx,yy,min(w,xx+l),yy+R(i*5+4)*1.5,.35+rn(i*5+5)*1.59,v<.19?pearl:i%2?0xe8b370:0x342314,a*(v<.19?.71:.43));
    }
    seg(c,0,1,w,1,1.8,pearl,a*.92);seg(c,0,h,w,h,1.4,0x402918,.9*a);cairo_restore(c);
 };
 for(int x:{89,254,459}){
  double y=height(x);
  wood(x+9,y-17,436-y,17,true);
  oval(c,x,y-17,9,3,0x6e4629,a);oval(c,x,y-18,7.5,2.1,0xe8c584,a);
  oval(c,x,y-18,4,1.2,0x65412a,a);
 }
 wood(-5,height(-5),488,16,false);
 double gl=B(t,18.81,19.9,23,25.07);
 for(int i=1;i<167;i++){
   double x=rn(i*7+1)*467;if(i>111)x=428+R(i*7+1)*17;
   double r=.65+rn(i*7+2)*(i>111?2.35:1.44),y=height(x)-rn(i*7+3)*r*1.6;
   seg(c,x-r,y+r*.5,x+r,y+r*.5,r*1.6,0x6d492d,.62*a);
   seg(c,x-r,y,x+.44*r,y-.5*r,r*1.36,shine,a);
   if(i%13==0)spark(c,x,y,2+3*gl,a*(.5+.48*cos(4*t+i)));
 }
 spark(c,428,291,10,gl*(.8+.2*sin(t*4.5)));
 haze(c,429,294,39,27,pearl,.7*gl);
 // A gust knocks loose a little spray of salt, then rain washes the timber.
 for(int i=0;i<34;i++){
   double u=t-20.11-.44*rn(i+381);
   if(u<0||u>1.19) continue;
   double q=E(1.19,.57,u),x=428+R(43+i)*9+u*R(92+i)*30;
   double y=291-u*rn(119+i)*27+u*u*126;
   double r=1.22+rn(338+i)*1.52;
   seg(c,x-r*.29,y+.66,x+r*.77,y+1,r,umber,.54*q);
   seg(c,x-r*.29,y,x+r*.77,y-r*.18,r,shine,q);
   if(i%7==0)spark(c,x,y,3.8,q);
 }
}
}
namespace tide {
void tides(cairo_t*c,const Grade&k){
 double t=k.t;
 // The leading edge accelerates on the flood. Bubbles disperse as it runs back out.
 double rise=k.tide,sw=k.flow;
 double wind=1.62*t+.26*sin(t*.72);
 for(int j=0;j<7;j++){
  double life=rem(.162*t+j*.142857),p=life*life,dr=1+life*2.4;
  double y0=334+152*p-rise*51+8*sn(wind+j*23);
  double a=(.26+.19*rise)*sin(life*M_PI)*(.56+.3*sw+.38*rise);
  auto wave=[&](double x){return y0+dr*(2.3*sn(x*.024-wind+j*9)+sn(x*.046+wind*.97)+.52*sn(.11*x+.55*wind))+.012*(x-720);};
  double left=302+145*rn(j*5+21),right=1250+126*rn(j*5+22);
  double radius=23+19*p;
  for(int i=0;i<125;i++){
    int q=i*48+j*1553;
    double x=left+((right-left)*i/125)+8*sin(wind+i),y=wave(x);
    double m=a*E(317,364,y)*(.5+.46*sin(x*.022+.9*t+j));
    double span=rn(q+2)*16+3;
    seg(c,x,y,x+span,wave(x+span),dr*rn(q+1),pearl,m*1.67);
    seg(c,x+1,y+dr,x+span,wave(x+span)+dr,.85,0x53371a,m*.69);
    for(int h=0;h<3;h++)dab(c,x+R(q+6+h)*9,y+R(q+13+h)*dr*2,.42+rn(q+3+h),shine,m*1.88);
  }
 }
 // The tide climbs inside the circle and breaks into branching crests.
 double h=sw+.53*rise;
 if(h>.003){
  double y=376-75*rise-38*sw;
  for(int j=0;j<190;j++){
    double x=377+879*rn(j*8+1)+5*sin(t*1.8+j);
    double a=h*E(101,261,abs(x-720))*E(1380,982,x)*E(334,451,x);
    double u=rem(rn(j*8+2)+t*(.34+.16*rn(j*8+3)));
    double v=4*u*(1-u),w=y+22*sn(.022*x+t)-h*(29+78*rn(j*8+6))*v;
    double z=(v*.81+.25)*a;
    seg(c,x,w,x+1.9,w+8*(.5-u),.7+rn(j*8+5)*1.7,shine,z*.87);
    if(j%15==0)spark(c,x,w,4,z);
  }
 }
}
// A glint moves through the three engraved rings before resolving into
// the galaxy. Source and reflection travel on the same unbroken horizon.
void refraction(cairo_t*c,double t){
 if(t<=0||t>=2.44)return;
 double v=B(t,0,.26,1.04,2.44);
 double drift=1-std::exp(-1.41*t);
 for(int dir:{-1,1}){
   double x=720+dir*163*drift;
   double beam=14+42*drift;
   haze(c,x,196,beam,14,0xffb443,.74*v);
   haze(c,x,196,beam*.66,7,shine,.96*v);
   spark(c,x,196,5+9*drift,v);
   for(int i=0;i<13;i++){
     double d=i/13.;
     double x0=x-dir*d*beam;
     seg(c,x0,196,x0-dir*(beam/13.+.4),196,2.7-1.9*d,pearl,v*(1-d));
   }
 }
 for(int n=0;n<3;n++){
   double u=(t-.19*n)/1.88;
   if(u<=0||u>=1)continue;
   double r=9+139*sqrt(u),a=v*sin(M_PI*u);
   orbit(c,720,196,r,r,1.02,gold,a*.71);
   orbit(c,720,196,r-1.25,r-1.25,.83,shine,a*.86);
   for(int j=0;j<44;j++){
     double theta=rn(n*220+j)*tau+.31*t,rr=r+R(17*j+23)*7;
     double x=720+rr*cos(theta),y=196+rr*sin(theta);
     dab(c,x,y,.48+rn(23*j)*.68,pearl,a*(.65+.33*sn(t*4.2+6*j)));
   }
 }
}
void seal(cairo_t*c,const Grade&k){
 double t=k.t;
 double spiral=B(t,-.56,2.96,9.3,15.3),ocean=B(t,19.41,24.02,34,41),cell=B(t,33,39,45,51);
 double ice=B(t,135.7,138.55,142.95,143.58),reveal=E(214.6,221,t);
 double bloom=B(t,54.9,57.29,77.10,85.6)+B(t,169.2,174.5,178.3,184.9);
 double dance=B(t,86,91,97,102)+B(t,178,183,189,194);
 double life=B(t,193,201,208,215);
 double tint=.10+.30*ocean+.52*cell+.48*bloom+.33*dance+.58*ice+.81*reveal+.44*life;
 cairo_save(c);cairo_arc(c,720,197,140.8,0,tau);cairo_clip(c);
 dab(c,720,197,144,0xfff1cc,tint);
 if(spiral>.001){
   dab(c,720,197,143,0x4c5561,.90*spiral);
   haze(c,720,197,175,175,0xfed292,spiral*.99);
   for(int i=0;i<1730;i++){
     double v=rn(i*8+2),r=137*pow(v,.88),z=rn(i*8+1);
     double a=t*(.116+.19*(1-v))+8.54*pow(v,.59)+tau*(i%3)/3+R(8*i+3)*(.14+.53*z*z);
     if(i%5==0)a=rn(i*8+5)*tau+t*.04;
     double x=720+cos(a)*r,y=197+sin(a)*r*.928;
     double g=spiral*(.71+.29*sin(.6*t+i))*(1-.24*v);
     if(i%68==0)spark(c,x,y,4+r*.02,g,shine);
     else dab(c,x,y,.32+1.56*pow(z,5),i%7?pearl:gold,g);
   }
   haze(c,720,197,81,81,pearl,spiral);haze(c,720,197,36,36,shine,spiral);
 }
 if(ocean>.01){
  // Microscopic rosettes divide as the first shoals gather.
  for(int j=0;j<6;j++){
   double u=rem(t*.045+rn(j+4151)),r=12+24*rn(j*5+23);
   double x=720+R(j*5+1)*96+16*sin(t*.51+j),y=352-310*u;
   double a=ocean*E(0,.23,u)*E(1,.71,u);
   dab(c,x,y,r,0xfff3cb,a*.82);ring(c,x,y,r,.9,umber,a*.77);
   for(int i=0;i<37;i++){
    double q=t*.24+i*tau/37,dx=r*cos(q),dy=r*sin(q);
    seg(c,x+.35*dx,y+.35*dy,x+.88*dx,y+.88*dy,.74,0x774928,a*.58);
    dab(c,x+.78*dx,y+.78*dy,.94,umber,a*.66);
   }
   ring(c,x,y,r*.31,1.1,umber,a*.69);ring(c,x,y,.9*r,.7,umber,a);
   for(int i=0;i<9;i++)dab(c,x+r*.23*cos(i*2.4),y+r*.23*sin(i*2.4),1.15,0xaf8449,a);
  }
 }
 if(cell>.001){
   for(int j=0;j<=68;j++){
     double d=j*3.62-123,q=j*.223+t*1.17,w=39*sin(q),a=cell*gs(d/125);
     double x=720+.71*d,y=197-.71*d;
     seg(c,x-.71*w,y-.71*w,x+.71*w,y+.71*w,j%2?.55:1.27,0x956739,a*.82);
     dab(c,x-.71*w,y-.71*w,2.18,0x7b532d,a);dab(c,x+.71*w,y+.71*w,2.38,0xb8873f,a);
   }
 }
 if(bloom>.01){
  double w=t<100?t-55.6:t-169.2;
  int count=t<100?435:274;
  for(int i=0;i<count;i++){
    double v=sqrt(i/double(count)),a=i*2.399963+t*.084+v*.42;
    double grow=E(0,1.75,w-v*7.6),r=v*(t<100?91:117)*(1+.05*sin(.91*t-4*v));
    double x=720+r*cos(a),y=197+r*sin(a);
    double size=(.78+v*2.42)*grow,o=bloom*grow*(t<100?.76:.8);
    dab(c,x,y,size,0x986629,o);dab(c,x-.29*size,y-.26*size,size*.72,0xffdf90,.89*o);
   }
 }
 if(life>.01||dance>.01){
   double a=life+dance;
   for(int i=0;i<21;i++){
    double q=t*.44+i*.20, r=14+i*4.7+5*sin(q*2.5);
    orbit(c,720+8*sin(q),197+4*cos(q),r,r*(.83+.16*sin(t+i*.2)),.92,i%3?0xb88036:pearl,a*(.69-.017*i),q,3.2+.87*sin(q));
   }
 }
 if(ice>.01){
  // Refraction resolves the flying facets into one crystal at 'clear'.
  double f=E(138.56,142.1,t);
  for(int i=0;i<12;i++){
    double a=i*M_PI/6+.09*t+.1*sin(t),z=(1-f)*R(i*13)*65;
    double x=720+z*cos(a+.43),y=197+z*sin(a+.43);
    for(int j=0;j<4;j++){
      double t1=a+j*M_PI/3,r=78+32*(i%2);
      if(!j)seg(c,x,y,x+r*cos(a),y+r*sin(a),1.12,0x765731,.64*ice);
      else for(int p:{-1,1}){
        double xx=x+j*17*cos(a),yy=y+j*17*sin(a);
        seg(c,xx,yy,xx+32*cos(a+p*.76),yy+32*sin(a+p*.76),.9,0x805432,.76*ice);
      }
    }
    spark(c,x+78*cos(a),y+78*sin(a),8,ice);
   }
 }
 for(int i=0;i<113;i++){
   double u=rn(i*4+1),r=11+124*sqrt(u),q=t*(.052+.09*rn(i*4+2))+tau*rn(i*4+3);
   double a=(.42+.36*sin(t*1.47+i))*(.26+.24*k.arc+.55*reveal+.33*life);
   dab(c,720+r*cos(q),197+r*sin(q),.66+rn(i+331),i%2?0x9b631e:shine,a);
 }
 haze(c,720,197,90,90,shine,.48+.27*sin(t*.79));
 cairo_restore(c);
 ring(c,720,197,140.8,1.64,0xffebbd,.54+.39*spiral);
 ring(c,720,197,138.1,.67,0xad7e39,.62);
}
}
namespace tide {
// Three tides share an oblique water plane. Shoaling shortens the waves
// over the ledge, with progressively wider swash towards the last chorus.
struct Swash{
 int event;
 double e,a,contact,release,x,y,swell,front;
 Swash(double t){
   event=t<143?0:t<213?1:2;
   e=t-(event==0?92.8:event==1?184.44:255.88);
   a=B(e,-2.45,-.59,1.2,4.3);
   contact=B(e,-1.15,-.33,.42,1.33);
   release=E(.34,2.56,e);
   x=502.+87*event-37*contact;
   y=385.-event*2.-9*contact;
   swell=B(e,-2.65,-.22,.45,3.85);
   front=x+275-(522+9*event)*swell;
 }
 double edge(double u)const{
   double d=u-x;
   double curve=gs((d-28)/(79+6*event));
   double disturbance=sin(.137*d+e*6)+.87*sn(.25*d-e*4.12);
   double shelf=411+3*gs((d+160)/30)+4*sn(.037*d+e*4.2)+3*sn(.071*d-3.3*e);
   double wash=ler(shelf,y-4.,curve)-16*E(54,126,d)+1.7*disturbance;
   wash+=10*E(-100,-164,d)+2.15*sn(.093*u-e*5.8)+1.2*sn(.059*u+e*1.89);
   double local=B(e+clamp(.0027*d,-.46,.44),-2.7,-.57,.4,3.86);
   return 546.-(546.-wash)*local+53*E(front+46,front-71,u);
 }
};
void pre(cairo_t*c,const Grade&k){
 double t=k.t;


 double wt=B(t,41.2,43.1,48.5,52.3)+B(t,133,134.95,137.21,138.9)+B(t,191.7,195.66,198.3,204.1);
 if(wt>.001){
   for(int i=1;i<=35;i++){
     double d=rn(31*i),x=340+615*rn(i*31+1);
     double y=393-wt*(70+19*sin(.013*x+1.6*t))+15*R(i*31+2);
     orbit(c,x,y,12+d*46,1+d*5,.72+rn(i*5+3),pearl,wt*.87,.2*i+.64*t,M_PI+.62);
   }
 }
 double glow=B(t,49.9,51.22,55.17,61.22);
 if(glow>.001){
   for(int j=0;j<140;j++){
     double u=rn(j*9),x=344+273*u,y=427-9*u+R(j*9+1)*(5+u*7);
     double a=glow*.48*E(0,1.1,t-50.56-u*2.84);
     if(j%4==0)haze(c,x,y,43,14,gold,a*.63);
     dab(c,x,y,.85+1.65*rn(j*9+2),shine,a*(.62+.38*sin(j+t*3.2)));
     if(j%7==0)spark(c,x,y,5.5,a*.94);
   }
 }
 double root=B(t,33.28,35.55,39.96,45.2),moss=B(t,120.36,123.86,127.6,132.02);
 if(root>.001||moss>.001){
   double age=t<80?t-32:t-119.7;
   double amp=max(root,moss);
   double base=t<80?430:516;
   for(int j=0;j<(t<80?3:21);j++){
     double stem=E(.6,4.3,age-rn(j)*1.93);
     double x=base+R(j+55)*(t<80?18:64),y=420+R(j*3+78)*6;
     double h=(t<80?91:49)*stem*(1-.46*rn(j*6+45)),dx=R(j*6+76)*26+5*sin(t*1.74+j);
     if(j==0){
       // The first shoot of a living bank catches dawn light.
       x=base;y=419;dx=sin(t*.89)*1.71;
       h=t<80?71*E(33.7,36.05,t)+32*E(37.54,39.66,t):42*E(121.27,124.25,t);
       spark(c,x+dx,y-h,t<80?5.:3.5,amp*(.76+.22*sin(t*3.63)));
     }
     cairo_move_to(c,x,y);cairo_curve_to(c,x-8,y-h*.31,x+dx*1.4,y-h*.62,x+dx,y-h);
     ink(c,0x674326,amp);cairo_set_line_width(c,1.62);cairo_stroke(c);
     for(int l=0;l<7;l++){
       double p=(l+1)/8.,o=(l%2?1:-1),g=amp*E(.2,.79,stem);
       double u=x+dx*p,v=y-h*p;
       cairo_move_to(c,u,v);cairo_curve_to(c,u+9*o,v-1,u+12*o,v-7,u+16*o,v-8);
       cairo_curve_to(c,u+8*o,v-12,u+4*o,v-8,u,v);ink(c,l%2?0xb59853:0x776234,g);cairo_fill_preserve(c);
       ink(c,0x634423,g);cairo_set_line_width(c,.64);cairo_stroke(c);
       seg(c,u,v,u+14*o,v-7,.84,pearl,g*.76);
     }
     if(t>80)spark(c,x+dx,y-h,3.6,amp*(.6+.38*sin(2.7*t+j)));
   }
 }
 if(t>266.93){
  double el=t-267.;
  double a=E(266.95,267.15,t);
  for(int i=0;i<4;i++){
    double u=el-i*1.38;if(u<=0)continue; double r=(1-exp(-u*.245))*(i%2?311:565);
    ring(c,720,196,r,1.3,shine,a*exp(-.46*u));
    for(int j=0;j<115;j++){
     double d=j*2.4+u*.11,g=R(j+343)*7,x=720+(r+g)*cos(d),y=196+(r+g)*sin(d);
     dab(c,x,y,.6+rn(j*16+2)*1.13,j%2?gold:shine,a*exp(-.42*u));
    }
  }
  haze(c,720,196,107,91,gold,a*(.59+.21*sn(2.4*t)));
  haze(c,720,196,58,62,shine,a);
 }
}
// The flood reflects whatever is actually standing on the ledge. Read the
// completed exposure before writing any water, so one wave never samples
// a previous frame. The same rule works for vegetation, rock and driftwood.
void flood(cairo_t*c,const Grade& k){
 const double t=k.t;
 Swash shore(t);
 const double mirror=shore.a+B(t,41.65,45.8,48.07,51.11)+.61*B(t,132.15,135.92,137.79,141.4)+.93*B(t,192.36,196.5,198.73,204.24);
 if(mirror<.001)return;
 static auto* wet=cairo_image_surface_create(CAIRO_FORMAT_ARGB32,W,200);
 auto*frame=cairo_get_target(c);
 cairo_surface_flush(frame);cairo_surface_flush(wet);
 const auto *scene=(const uint32_t*)cairo_image_surface_get_data(frame);
 const int width=cairo_image_surface_get_width(frame),height=cairo_image_surface_get_height(frame);
 const int pitch=cairo_image_surface_get_stride(frame)/4;
 auto*dst=(uint32_t*)cairo_image_surface_get_data(wet);
 std::fill_n(dst,200*W,0u);
 double severity=E(186,191,t),rise=mirror*(107+39*severity),cx=391.+78*sn(.055*t);
 for(int x=0;x<840;x++){
   double edge=528.-rise+7*sn(.053*x+t*2.32)+3.5*sn(.094*x-t*2.1)+1.52*sn(x*.35+t*1.64);
   edge+=52*E(198,60,x)+16*gs((x-683)/35.f);
   if(shore.a>0)edge=shore.edge(x);
   for(int y=max(348,int(edge)-4);y<H;y++){
     double u=y-edge;
     const auto& g=ocean::grain();
     double base=g.value(.019f*x-.65f*t,y*.11f+.88f*t);
     double wave=g.value(.062f*x+.28f*t,y*.42f+.61*base+t*1.28f);
     double ripple=g.value(.13f*x+t*.87f,.82f*y+wave-1.57f*t);
     double rough=base+.65*wave+.44*ripple;
     double l=182+23*rough+13*sn(.017*x+.443*y+t*3.3+2.2*base)+16*gs((wave-.36)*6)+7*ripple;
     double a=mirror*E(-3,3,u)*(.77+.19*rough);
     double leading=gs((u-.79-.5*rough)/2.3);
     double lit=.56*gs((x-cx-(y-418)*.5)/77);
     l=ler(l,235+13*rough,lit); l=ler(l,239,leading);
     a=fcl(a+leading*mirror*.81)*E(840,687,x);
     if(shore.a>0){
       double w=E(shore.front-50,shore.front+41,x)*E(shore.x+231,shore.x+113,x);
       double lobe=gs((u-5.*rough)/17.);
       double lace=gs((ripple-.06*(u+2*rough))*2.);
       double foam=fcl(lobe*(.86*E(-.25,.65,rough)+.52*lace));
       l+=10*rough-26*lobe-18*gs((u-22)/13.);
       a=fcl(a+.21*lobe*E(-3,5,u));
       l=ler(l,243+9*rough,foam);
       a*=w*(.82+.18*lobe);
     }
     // Shorten and break reflections as the sheet of water shallows.
     float depth=std::max(0.,y-416.);
     float sx=(x+depth*.163+(.31+.062*depth)*rough*2.4)*width/W;
     float sy=(416.-1.64*depth+3*base+1.5*wave)*height/H;
     unsigned image=scene[clamp(int(sy),0,height-1)*pitch+clamp(int(sx),0,width-1)];
     float clear=E(411,428,y)*E(527,442,y)*(.56f-.19f*abs(ripple))*(1-leading);
     float r=ler(l+13,(image>>16)&255,clear),gr=ler(l,(image>>8)&255,clear),b=ler(l-26,image&255,clear);
     dst[(y-348)*W+x]=(int(255*a)*0x1000000u)+(rgb(r*a,gr*a,b*a)&0xffffff);
   }
 }
 cairo_surface_mark_dirty(wet);
 cairo_save(c);cairo_set_source_surface(c,wet,0,348);cairo_paint(c);cairo_restore(c);
 if(severity>.4&&shore.a==0)for(int i=0;i<45;i++){
    double x=cx+R(i+683)*102,w=5+rn(535+i)*20,yy=408+rn(441+i)*22+4*sn(t*3+i);
    seg(c,x,yy,x+w,yy+1,.61+rn(i*19+44)*1.15,shine,mirror*(.41+.24*sn(t*2.7+x)));
 }
}
// Ash drifts through the foreground on a different depth plane. A few
// embers remain alight until the new growth begins at the returning voice.
void fallout(cairo_t*c,const Grade&k){
 double t=k.t;
 if(t<142.83||t>153.)return;
 double ash=k.ash,blast=k.impact;
 cairo_save(c);ink(c,0xffde9e,.45*blast);cairo_paint(c);
 ink(c,0x352e2c,.28*ash);cairo_paint(c);
 for(int i=0;i<453;i++){
   double v=rn(13*i+2),x=rem(rn(15*i)+(.021+.032*v)*t)*1540-35+18*sn(t*1.87+i);
   double y=rem(rn(15*i+1)+(.095+.19*v)*t)*588-17;
   double a=(.32+.54*v)*ash*E(519,361,y);
   double ember=E(149.75,144.35,t)*(.7+.27*sin(t*4.5+i));
   if(i%7==0){
      haze(c,x,y,9,7,0xff982e,ember*a);
      dab(c,x,y,.43+1.04*v,0xffcf7d,ember*a);
   }else seg(c,x,y,x+1.83*sn(i*34+5.7*t),y+1.36*v,.55+1.16*v,i%5?0x352f29:pearl,a);
 }
 cairo_restore(c);
}
void post(cairo_t*c,const Grade&k){
 fallout(c,k);
 double t=k.t;
 if(t>=266.92){
  double d=t-267.,a=E(266.92,267.1,t);
  double strength=.66+.34*exp(-max(0.,d)*1.5);
  haze(c,720,196,21,21,pearl,a*(.14+.07*sin(d*1.8)));
  spark(c,720,196,5*strength,a*.36,shine);
 }
}
}
namespace tide {
void sails(cairo_t*c,const Grade&k) {
 double t=k.t;if(t<=224||t>=267)return;
 for(int i=0;i<5;i++){
  double start=224+i*4.88,a=B(t,start,start+4,start+15,start+22);
  if(a<.002)continue;
  double v=(t-start)/22,x=1384-432*v+(i%2)*48,y=310+12*i+1.29*sin(t*2.79+i);
  cairo_save(c);cairo_translate(c,x,y);cairo_rotate(c,.036*sin(t*1.73+i));
  double s=.44+.135*i;cairo_scale(c,s,s);
  cairo_move_to(c,-51,-11);cairo_curve_to(c,-32,-6,24,-8,44,-13);cairo_line_to(c,30,1);cairo_line_to(c,-33,3);cairo_close_path(c);
  ink(c,0x5f4830,.91*a);cairo_fill(c);
  seg(c,-32,-4,35,-6,1.6,pearl,a*.9);
  seg(c,-45,2,56,2.5,1.29,pearl,a);
  // The empty boats catch the same gust successively.
  for(int j=0;j<(i>=2?2:1);j++){
   double x=12-33*j,h=69-j*14;
   seg(c,x,-h-6,x,-8,1.87,umber,a);seg(c,x,-h,-46,-10,.67,umber,a);
   cairo_move_to(c,x-1,-h);cairo_curve_to(c,x-4,-41,x-22+4*sin(t*2.3-i*.7),-23,x-33,-15);
   cairo_line_to(c,x+2,-16);cairo_close_path(c);
   ink(c,pearl,a);cairo_fill_preserve(c);ink(c,umber,a*.82);cairo_set_line_width(c,.94);cairo_stroke(c);
   seg(c,x,-h-2,x+12,-h+2,2,0xb56937,a);
   for(int m=0;m<5;m++)seg(c,x-2,-19-4*m,x-25+4*m,-18-4*m,1,0xa88357,a*.76);
  }
  for(int j=0;j<15;j++)seg(c,-13+R(8*j)*20,5+j*1.8,23+R(8*j+1)*19,5+j*1.8,.83,j%2?pearl:umber,(1-j/15.)*a*.67);
  cairo_restore(c);
 }
}
}
