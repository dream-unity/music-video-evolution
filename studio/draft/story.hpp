#pragma once
#include "coastline.hpp"
#include "flight.h"
#include "plants.hpp"
#include "understory.hpp"
#include "fauna.h"
namespace tide {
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
// A glint moves through the three engraved rings before resolving into
// the galaxy. Source and reflection travel on the same unbroken horizon.
void refraction(cairo_t*c,double t){
 if(t<=0||t>=2.44)return;
 double v=.44*B(t,0,.59,1.04,2.44);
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
 double spiral=B(t,0,4.82,9.3,14.71),ocean=B(t,25.61,29.15,34,41),cell=B(t,39.66,42.88,45,48.02);
 double ice=B(t,135.7,138.55,142.95,143.58),reveal=E(214.6,221,t);
 double bloom=.78*B(t,54.9,57.29,60.82,65.7);
 double tint=.10+.30*ocean+.52*cell+.48*bloom+.58*ice+.81*reveal;
 cairo_save(c);cairo_arc(c,720,197,140.8,0,tau);cairo_clip(c);
 dab(c,720,197,144,0xfff1cc,tint);
 if(spiral>.001){
   // Return the dark field to the print ahead of the last stars. A
   // translucent grey field lingering over the inscription obscured the
   // narrow double strokes just as the first sung line came in.
   double sky=spiral*(1-.72*E(9.3,12.7,t)*(1-spiral));
   dab(c,720,197,143,0x4c5561,.90*sky);
   haze(c,720,197,175,175,0xfed292,sky*.99);
   for(int i=0;i<1730;i++){
     double v=rn(i*8+2),r=137*pow(v,.88),z=rn(i*8+1);
     double a=t*(.116+.19*(1-v))+8.54*pow(v,.59)+tau*(i%3)/3+R(8*i+3)*(.14+.53*z*z);
     if(i%5==0)a=rn(i*8+5)*tau+t*.04;
     double x=720+cos(a)*r,y=197+sin(a)*r*.928;
     double g=spiral*(.71+.29*sin(.6*t+i))*(1-.24*v);
     if(i%68==0)spark(c,x,y,4+r*.02,g,shine);
     else dab(c,x,y,.32+1.56*pow(z,5),i%7?pearl:gold,g);
   }
   haze(c,720,197,81,81,pearl,sky);haze(c,720,197,36,36,shine,sky);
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
  double w=t-55.6;
  int count=435;
  for(int i=0;i<count;i++){
    double v=sqrt(i/double(count)),a=i*2.399963+t*.084+v*.42;
    double grow=E(0,1.75,w-v*3.85),r=v*91*(1+.05*sin(.91*t-4*v));
    double x=720+r*cos(a),y=197+r*sin(a);
    double size=(.78+v*2.42)*grow,o=bloom*grow*.76;
    dab(c,x,y,size,0x986629,o);dab(c,x-.29*size,y-.26*size,size*.72,0xffdf90,.89*o);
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
   double a=(.42+.36*sin(t*1.47+i))*(.26+.24*k.arc+.55*reveal);
   dab(c,720+r*cos(q),197+r*sin(q),.66+rn(i+331),i%2?0x9b631e:shine,a);
 }
 haze(c,720,197,90,90,shine,.48+.27*sin(t*.79));
 cairo_restore(c);
 ring(c,720,197,140.8,1.64,0xffebbd,.54+.39*spiral);
 ring(c,720,197,138.1,.67,0xad7e39,.62);
}
}
namespace tide {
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
 understory(c,t);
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
