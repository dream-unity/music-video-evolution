#pragma once
#include "meeting.hpp"
#include "lineage.hpp"
#include "relics.hpp"
// Within the seal, related structures rhyme with what is happening on
// the shore. Each study is drawn in local coordinates. The camera is fixed.
namespace inheritance {
using namespace tide;
constexpr int deep=0x193445, verdigris=0x466969, brass=0xac6a2e, paper=0xffebbc;
inline Pt point(Pt a,double n,double theta){return {a.x+n*cos(theta),a.y+n*sin(theta)};}
inline void link(cairo_t*c,Pt a,Pt b,double width,int col,double alpha){
 seg(c,a.x,a.y,b.x,b.y,width,col,alpha);
}
inline void pool(cairo_t*c,double strength,int col){
 dab(c,0,0,142,col,strength);
 haze(c,-32,-55,209,183,0xf4e1b4,strength*.69);
}
inline void bone(cairo_t*c,Pt a,Pt b,double width,double alpha){
 double angle=atan2(b.y-a.y,b.x-a.x);
 for(int pass=0;pass<3;++pass){
   double r=width*(pass==0?1.:pass==1?.76:.34);
   int col=pass==0?0x372619:pass==1?0xd99855:pearl;
   double d=pass==2?-.14*width:0;
   Pt u=point(a,d,angle+M_PI/2),v=point(b,d,angle+M_PI/2);
   link(c,u,v,r,col,alpha);
   for(auto end:{u,v})dab(c,end.x,end.y,.64*r,col,alpha);
 }
}
// Paired strands reflect each other at "meet", then a travelling light
// separates the vertebrae, leaving through the low side of the frame.
inline void core(cairo_t*c,double t){
 double close=E(45.61,46.92,t),pull=E(49.1,50.53,t);
 double o=B(t,43.49,45.83,49.56,52.31);
 if(o<.001)return;
 pool(c,o*.84,deep);
 for(int side:{-1,1}){
   double y0=side*(63-59*close);
   for(int k=0;k<4;k++){
     cairo_new_path(c);
     for(int j=0;j<102;j++){
       double x=j*2.4-121,depth=1-sq(x/124);
       double y=y0+side*depth*(13*sn(.056*x+1.44*t)+k*4+24*pull);
       cairo_line_to(c,x,y);
     }
     ink(c,k==0?shine:gold,(.84-k*.17)*o*(1-pull));cairo_set_line_width(c,1.54-k*.25);cairo_stroke(c);
   }
 }
 double lift=E(46.32,48.02,t);
 for(int j=0;j<21;++j){
   double p=j/20.,a=o*E(.0,.33,lift-.51*p),r=1-sq(2*p-1);
   double x=173*(p-.5),y=16*sin(p*5.4+t*1.4)+8*sn(t*2+p*9);
   double q=E(49.1+.48*p,50.53+.54*p,t);
   y+=q*(179-85*p);x-=q*166;
   if(a<.001)continue;
   Pt axis{x,y};
   for(int dir:{1,-1}){
     Pt tip{x+7*r,y+dir*(8+26*r)*(1-q)};
     double fold=dir*22*r;
     cairo_move_to(c,x,y);cairo_curve_to(c,x-12,y+fold*.33,x-12,y+fold,tip.x,tip.y);
     ink(c,0xfbc47b,a*.85);cairo_set_line_width(c,1.4);cairo_stroke(c);
   }
   bone(c,axis,{x+4,y},3.4+3*r,a);
   double fire=gs((j-20*(t-49.1))*.24);
   haze(c,x,y,21,27,gold,fire*a);
 }
 spark(c,0,0,15,o*B(t,46.5,46.92,48.02,48.61));
}
// A chambered shell accretes successive walls in a logarithmic spiral.
// The nacre grows from the centre. Receding water exposes the growth edge.
inline void shell(cairo_t*c,double t){
 double a=B(t,59.86,63.56,70.88,76.6);if(a<.001)return;
 pool(c,a*.87,deep);
 double finish=17.82*(.34+.66*E(59.86,67.57,t));
 auto at=[&](double w,double f){
   double r=(4+2.2*exp(.215*w))*f;
   double z=w-.52+.082*(t-63.56);
   return Pt{r*cos(z)+6,r*sin(z)*.93+4};
 };
 for(int j=0;j<102;++j){
   double s=j*.176,v=min(finish,s+.18);
   if(v<=s)break;
   Pt l=at(s,.43),h=at(s,1),r=at(v,1),p=at(v,.43);
   Pt mid=at(s-.055,.72),n=at(v-.055,.72);
   double op=a*E(0,.35,finish-s);
   cairo_move_to(c,l.x,l.y);cairo_curve_to(c,mid.x,mid.y,mid.x,mid.y,h.x,h.y);
   cairo_line_to(c,r.x,r.y);cairo_curve_to(c,n.x,n.y,n.x,n.y,p.x,p.y);cairo_close_path(c);
   auto*g=cairo_pattern_create_linear(l.x,l.y,h.x,h.y);
   cairo_pattern_add_color_stop_rgba(g,0,.45,.25,.14,op);
   cairo_pattern_add_color_stop_rgba(g,.42,.81,.52,.24,op);
   cairo_pattern_add_color_stop_rgba(g,.84,.96,.79,.47,op);
   cairo_pattern_add_color_stop_rgba(g,1,.94,.92,.72,op);
   cairo_set_source(c,g);cairo_fill(c);cairo_pattern_destroy(g);
   for(int k=0;k<4;k++){
     double u=s+k*.043;
     auto b=at(u,.45),d=at(u,.97),m=at(u-.068,.81);
     cairo_move_to(c,b.x,b.y);cairo_curve_to(c,m.x,m.y,m.x,m.y,d.x,d.y);
     ink(c,k%2?pearl:0x61301a,op*(k==0?.89:.36));cairo_set_line_width(c,k==0?1.:.53);cairo_stroke(c);
   }
   link(c,h,r,1.7,pearl,op);
   double shine=op*gs((s-finish+.21)/.54);
   haze(c,r.x,r.y,16,16,gold,shine);
 }
 auto tip=at(finish,.97);spark(c,tip.x,tip.y,8,a);
}
// A paired fin supports the body in shallow water. The central rays
// shorten, the wrist rotates under load and the web withdraws in stages.
// This is a study of homology across branches, not a species pedigree.
inline void appendage(cairo_t*c,double t){
 double a=B(t,73.6,77.10,96.25,101.72);if(a<.001)return;
 double load=B(t,91.91,93.1,94.35,96.25),land=E(78.53,89.19,t);
 double lift=E(94.84,97.88,t),digits=E(84.60,89.19,t);
 pool(c,.85*a,0x18404a);
 cairo_save(c);cairo_rotate(c,-.44+.33*land+.48*load-.47*lift+.073*sn(t*1.38));
 double u=E(75,85.63,t);
 Pt shoulder{-128,-26},elbow{-83+24*u,16+19*load},wrist{-36+36*u,-5+18*load};
 auto end=[&](double j){
   double z=(j-2.)*.43*(1.-.32*land)+.087*sn(t*2-j*.54)*(1-.73*land);
   double length=121-6*abs(j-2.)-17*land-(j==0?17.:0)*land;
   return point(wrist,length,z);
 };
 // Make the soft tissue recede towards the digits. A continuous
 // spindle follows each shaft with transverse hatching on the turn.
 auto muscle=[&](Pt p,Pt q,double width,double alpha){
   double length=hypot(q.y-p.y,q.x-p.x);
   if(length<1.2||alpha<.001)return;
   cairo_save(c);cairo_translate(c,p.x,p.y);cairo_rotate(c,atan2(q.y-p.y,q.x-p.x));
   auto radius=[&](double u){return width*(.60+.33*sin(M_PI*u)+.12*cos(5*u)+.06*sn(u*10.3));};
   for(int j=0;j<=18;j++)cairo_line_to(c,length*j/18.,radius(j/18.));
   for(int j=18;j>=0;j--)cairo_line_to(c,length*j/18.,-radius(j/18.));
   cairo_close_path(c);
   auto*g=cairo_pattern_create_linear(0,-width,0,width);
   cairo_pattern_add_color_stop_rgba(g,0,.92,.73,.42,alpha);
   cairo_pattern_add_color_stop_rgba(g,.4,.29,.65,.66,alpha);
   cairo_pattern_add_color_stop_rgba(g,1,.16,.25,.31,alpha);
   cairo_set_source(c,g);cairo_fill_preserve(c);cairo_pattern_destroy(g);
   ink(c,pearl,.63*alpha);cairo_set_line_width(c,.9);cairo_stroke(c);
   for(int i=0;i<length;i+=2){
     double r=radius(i/length);
     seg(c,i,-r,i+2.8,-r*.32,.59,pearl,.59*alpha);
     seg(c,i,r,i+3.5,r*.29,.56,0xffd496,.48*alpha);
   }
   cairo_restore(c);
 };
 muscle(shoulder,elbow,21.3,a*.84);
 muscle(elbow,wrist,16.7,a*.75);
 oval(c,wrist.x,wrist.y,19,18.6,0x98a784,.76*a);
 oval(c,elbow.x,elbow.y,13.1,14.8,0x648f82,.9*a);
 for(int i=0;i<47;i++){
   double f=i/46.,q=4.*f;
   Pt p=end(q);double web=1-.83*digits-.17*lift;
   Pt h{ler(wrist.x,p.x,web),ler(wrist.y,p.y,web)};
   double w=a*E(.06,.45,web)*E(0,1,t-74.2-f);
   link(c,wrist,h,4.1,i%3?0xa0b899:0x638d83,w*.53);
   link(c,wrist,h,.67,0xffedad,w);
   if(i%3==0)dab(c,h.x,h.y,.92,pearl,w);
 }
 bone(c,shoulder,elbow,12.1-4*u,a);
 for(double d:{-1.,1.})bone(c,{elbow.x+2,elbow.y+4*d},{wrist.x,wrist.y+7*d},5.34+u,a);
 for(int j=0;j<5;j++){
    Pt target=end(j);
    double q=atan2(target.y-wrist.y,target.x-wrist.x),L=hypot(target.y-wrist.y,target.x-wrist.x);
    Pt p=point(wrist,10.53,q*1.78);
    dab(c,p.x,p.y,5.1,umber,a);dab(c,p.x-1,p.y-1,3.72,paper,a);
    for(int k=0;k<(j?4:3);k++){
       double birth=76.3+2.84*k+.32*j;
       double r=E(birth,birth+2.48,t);
       if(!r)continue;
       double angle=q+k*(.12*load-.076*lift+.038*sn(t*1.52+j*.6))-(j?0:.14*land);
       double len=L*(k==0?.33:k==1?.245:k==2?.171:.135);
       Pt next=point(p,len*r,angle);
       muscle(p,next,6.45-1.12*k,a*r);
       bone(c,p,point(p,len*r-1,angle),5.7-.91*k,a*r);
       p=next;
    }
    if(digits>.001)haze(c,p.x,p.y,20,21,gold,a*load*digits);
 }
 cairo_restore(c);
}
// A quill is built from the shaft outwards, with hundreds of individual
// barbs. The light surviving the impact becomes a flying bird's plumage.
inline void feather(cairo_t*c,double t){
 double a=B(t,165.36,169.35,186.05,190.16);
 if(a<.001)return;
 pool(c,.74*a,0x19374b);
 double bend=B(t,182.14,184.80,185.53,187.55),fly=E(186.05,189.78,t);
 double tilt=-.38+.24*sn(.77*t)+bend*.71-.83*fly;
 cairo_save(c);cairo_translate(c,19*sn(t*.8)-87*fly,4*sn(.72*t)-175*fly);cairo_rotate(c,tilt);
 auto stem=[&](double u){return Pt{(44+38*bend)*sin(u*M_PI*.85)-22+13*sn(u*4+t)*u,116-219*u};};
 double grow=E(165.36,176.38,t);
 for(int j=0;j<212;j++){
    double u=j/213.;
    auto s=stem(u),v=stem(u+.007);
    if(u>grow)break;
    for(int sign:{-1,1}){
      if(u<.136)continue;
      double h=(u-.136)/.864;
      double speed=E(sign<0?169.35:172.14,sign<0?177.43:180.92,t);
      double size=E(-.09,.19,speed-h)*pow(max(0.,sin(h*M_PI)),.62);
      if(size<.002)continue;
      double spread=(sign>0?31:46)*size*(1-.22*bend);
      double x=s.x+spread*sign+5*size*sn(1.7*t+u*7),y=s.y-size*(20+h*37)-size*R(j)*1.53;
      double notch=gs((h-.39)*39)+gs((h-.72)*56);
      y+=notch*size*(sign<0?4:-4);
      cairo_move_to(c,s.x,s.y);cairo_curve_to(c,s.x+.24*(x-s.x),s.y-7*size,x-9*sign*size,y+15*size,x,y);
      double band=sn(27*h+1.05*sign+1.1*sn(6*h));
      ink(c,band>.22?(j%3?0xb57a3f:0x664025):(j%4?0xf8eaca:0xbba987),a);
      cairo_set_line_width(c,1.68);cairo_stroke(c);
      if(j%2==0)link(c,{x,y},{x-3*sign*size,y+6*size},.61,shine,a*.71);
    }
    link(c,s,v,3.5-2.56*u,umber,a);
    link(c,{s.x-.34,s.y},{v.x-.34,v.y},2.3-1.97*u,pearl,a);
 }
 cairo_restore(c);
}
// A first reach, separated in time by the sung lines. Both hands use the
// same depth-tested anatomy as the finale, but here wood comes between them.
inline void hearth(cairo_t*c,double t){
 double a=B(t,204.24,205.62,211.4,212.96);
 if(a<.001)return;
 static meeting::Hand hand;
 double left=B(t,205.16,206,207.54,209.72);
 double right=B(t,208.84,209.58,211.04,212.54);
 double hold=B(t,205.3,207.54,208.31,209.78);
 double warmth=B(t,208.3,211.04,211.26,212.67);
 double drop=E(204.28,207.54,t);
 // Ground the driftwood on the far side of the dark shoal. Ripples
 // reflecting the embers move independently of the log.
 double x=23*(1-drop),y=18-1.22*sn(t*2.);
 double shore=lineage::Sky(t).water;
 cairo_save(c);cairo_translate(c,0,shore-27.);
 for(int i=0;i<37;i++){
    double q=(i-18)/18.,f=1-q*q;
    oval(c,q*56,28+3*sn(i),4.2+f*7,1+f*(3+5*rn(i+77)),0x2a2522,a);
    seg(c,q*56-3,27+3*sn(i),q*56+3.7,27+2.81*sn(i),.76,0xc18c53,a*.88);
 }
 for(int j=0;j<60;j++){
    double z=rem(.29*t+rn(j+921)),x=R(j+992)*38+7*sn(31*z+t*2.8);
    seg(c,x,31+58*z,x+13,31+58*z,.56+rn(j),j%3?0xffbf58:shine,warmth*.72*(1-z));
 }
 relics::Shore wood(c,t);
 cairo_save(c);cairo_push_group(c);
 wood.brand({x-44,y+11},{x+54,y-3},6.04);
 wood.brand({x-9,y+7},{x+22,y-12},3.2);
 cairo_pop_group_to_source(c);cairo_paint_with_alpha(c,a);cairo_restore(c);
 if(warmth>.001){
    haze(c,4,4,95,99,0xff9534,warmth);
    for(int j=0;j<21;j++){
      double u=rem(.93*t+rn(7*j)),w=sin(M_PI*u)*warmth;
      double x=3+R(11*j+5)*11+u*5*sn(5*t+j),h=3+u*(31+24*rn(9*j));
      cairo_move_to(c,x-6,20);cairo_curve_to(c,x-10,8,x+8,-h*.51,x-9,-h);
      cairo_curve_to(c,x+2,-h*.48,x+11,7,x+5,20);
      ink(c,j%3?0xffac37:0xfff1b1,.68*w);cairo_fill(c);
    }
 }
 for(bool first:{true,false}){
   double lit=first?left:right;if(lit<.001)continue;
   double reach=first?hold:warmth;
   double clock=first?259.27+3.74*reach:257.21+4.6*reach;
   auto mark=meeting::tip(clock,first);
   cairo_save(c);
   double u=first?(-92+72*hold):(98-69*warmth);
   double v=first?(-3+25*hold):(-11-17*warmth);
   cairo_translate(c,u,v);cairo_rotate(c,first?.43:-.27);
   cairo_scale(c,1.24,1.24);cairo_translate(c,-mark.x,-mark.y);
   hand.paint(c,clock,first,lit);
   cairo_restore(c);
   haze(c,u,v,36,28,gold,lit*reach*.6);
 }
 cairo_restore(c);
}
inline void draw(cairo_t*c,double t){
 if(t<43.49||(t>52.31&&t<59.86)||(t>101.72&&t<165.36)||(t>190.16&&t<204.24)||t>212.96)return;
 cairo_save(c);cairo_translate(c,720,197);
 cairo_arc(c,0,0,138,0,tau);cairo_clip(c);
 core(c,t);shell(c,t);appendage(c,t);feather(c,t);hearth(c,t);
 cairo_restore(c);
}
}
