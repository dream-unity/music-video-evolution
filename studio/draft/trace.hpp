#pragma once
// A whorl, a fracture and a river share the same shoreline. Each is drawn
// in time, from the recorded phrases. No camera motion or animated plates.
namespace trace {
using namespace tide;

// The whorls rise out of tidal lines on "like it knew my name". Two cores
// and a triangular junction below them give the ridges their bifurcations.
inline void whorl(cairo_t*c,double t){
 const double a=B(t,11.47,16.85,19.93,22.26);
 if(a<.001)return;
 cairo_save(c);
 cairo_arc(c,720,197,139,0,tau);cairo_clip(c);
 // Use an unbroken light field under the print so its fine valleys
 // remain legible as the three engraved circles give way.
 dab(c,720,197,142,0xf5e5c8,.98*a);
 haze(c,720,197,175,188,pearl,.69*a);
 cairo_translate(c,720,196);
 // The pressure of the tide deforms a field of wave crests. The first
 // loop catches on "knew", the second locks into the thumbprint on "name".
 double out=E(18.15,21.34,t),close=E(13.12,18.10,t);
 cairo_rotate(c,-.31*close+.43*out);

 for(int k=-17;k<=17;k++){
   double d=k*5.,age=t-11.47-abs(k)*.042;
   double inked=E(0,2.22,age);if(inked<.002)continue;
   auto ridge=[&](double v){
       double x=(v-.5)*200,y=d;
       for(int dir:{-1,1}){
         double u=x-17*dir,q=y-6*dir,r=sqrt(u*u+q*q);
         double torque=E(12.7+.64*dir,17.76+.34*dir,t);
         double twist=(.49+3.25*torque+.63*out+.41*dir)*gs(r/(42+9*close));
         x=17*dir+u*cos(twist)-q*sin(twist);
         y=6*dir+q*cos(twist)+u*sin(twist);
       }
       double curl=sn(.047*x+t*1.3);
       return Pt{(.96+.13*out)*x+3*out*curl,1.19*y+(9-7*close)*sin(.063*x+t*1.44)+7*out*sn(t*2+.071*y)};
   };
   // A single stroke per ridge avoids the dark dots caused by repeated
   // translucent caps, especially where the strands bend back together.
   auto pressure=[&](double v){
     return a*E(.07,.44,inked-v*.6)*E(1.,.61,sqrt(sq(v*2-1)+sq(d/93)));
   };
   Pt points[241];
   for(int j=0;j<=240;j++)points[j]=ridge(j/240.);
   for(int layer=0;layer<2;layer++){
     double x=100*(.96+.13*out);
     auto *ramp=cairo_pattern_create_linear(-x,0,x,0);
     for(int j=0;j<=32;j++){
       double v=j/32.;
       double alpha=pressure(v)*(.87+.09*sn(j*.94+k*3.5));
       if(layer==0)cairo_pattern_add_color_stop_rgba(ramp,v,.36,.21,.11,alpha);
       else cairo_pattern_add_color_stop_rgba(ramp,v,1.,1.,.95,.76*alpha);
     }
     cairo_new_path(c);
     for(auto p:points)cairo_line_to(c,p.x,p.y-layer);
     cairo_set_source(c,ramp);cairo_pattern_destroy(ramp);
     cairo_set_line_width(c,layer==0?1.73+.14*sn(.71*k):.61);
     cairo_stroke(c);
   }
   for(int j=0;j<101;j+=11){
     auto p=ridge(j*.01);
     dab(c,p.x,p.y,1.23,gold,pressure(j*.01)*(.44+.43*sn(j+t*2.3)));
   }
 }
 cairo_restore(c);
}

// The helix and the roots share two tips. They part in the germinating
// seed, fan out below the surface and draw the first nutrients back in.
inline void descent(cairo_t*c,double t){
 double a=B(t,32.57,34.96,40.52,44.3);
 if(a<.002)return;
 cairo_save(c);cairo_arc(c,720,197,139,0,tau);cairo_clip(c);
 auto g=cairo_pattern_create_linear(0,126,0,334);
 cairo_pattern_add_color_stop_rgba(g,0,.24,.16,.09,0);
 cairo_pattern_add_color_stop_rgba(g,.3,.24,.16,.09,.9*a);
 cairo_pattern_add_color_stop_rgba(g,1,.073,.12,.14,.96*a);
 cairo_set_source(c,g);cairo_paint(c);cairo_pattern_destroy(g);
 for(int i=0;i<270;i++){
   float x=583+rn(17*i)*277,y=161+rn(i+712)*183;
   float band=8*sn(.09*x)+20*sn(.017*x);
   if(y<172+band)continue;
   seg(c,x,y,x+7*rn(i),y+band*.1,.7+rn(i+112),i%3?0xf6c274:0x130e0b,a*.28);
 }
 float draw=E(33.82,38.91,t);
 for(int k=0;k<11;k++){
   auto axis=[&](float u){
     float dx=(k-5)*23.1*powf(u,1.34f)+7*sin(17*u+k)*u;
     return Pt{720+dx,151+u*(156-abs(k-5)*7.2)+7*sn(.51*k+u*10)*u};
   };
   float reach=E(0,.68,draw-.31*rn(11*k));
   for(int i=0;i<55;i++){
      float u=i/55.f,v=min(reach,(i+1)/55.f);
      if(u>=v)break;
      Pt p=axis(u),q=axis(v);
      float radius=(1.-u)*(k==5?4.1f:2.65f)+.32f;
      float pulse=gs((u-1+rem((t-34.28)*.47f+k*.071))*12);
      seg(c,p.x,p.y,q.x,q.y,radius+1.1,0x281c1c,.83*a);
      seg(c,p.x,p.y,q.x,q.y,radius,k%2?0xe4aa5f:0xf1d79c,a);
      if(i>6 && i%5==1){
        float b=E(0,.2,reach-u);
        float dir=i%2?1:-1;
        Pt s{q.x+dir*b*(7+15*rn(7*i+k)),q.y+b*(9+11*rn(17*k+i))};
        seg(c,p.x,p.y,s.x,s.y,.44+radius*.21,pearl,.72*a*b);
        seg(c,s.x,s.y,s.x+dir*4*b,s.y+7*b,.52,0xe4aa5f,.79*a*b);
      }
      if(i%3==1)dab(c,p.x,p.y,1.9,shine,a*pulse*E(37.54,39.66,t));
   }
   Pt q=axis(reach);haze(c,q.x,q.y,12,12,gold,a*(1.-reach));
 }
 float shoot=E(37.54,39.66,t);
 seg(c,720,152,717,151-66*shoot,3.7,0x465527,a*shoot);
 for(int s:{-1,1}){
   double y=152-60*shoot;
   cairo_move_to(c,718,y);cairo_curve_to(c,719+s*17*shoot,y-22*shoot,719+s*25*shoot,y-19*shoot,719+s*47*shoot,y-24*shoot);
   cairo_curve_to(c,719+s*31*shoot,y-2*shoot,719+s*21*shoot,y+2*shoot,718,y);
   ink(c,s<0?0x879640:0x4f6739,a);cairo_fill_preserve(c);ink(c,0x544022,.9*a);cairo_set_line_width(c,.93);cairo_stroke(c);
   seg(c,718,y,719+s*39*shoot,y-20*shoot,1.15,pearl,a);
 }
 oval(c,720,151,9+4*draw,6,0x583816,.96*a);
 oval(c,719,149,7+3*draw,3,0xe7a33f,.92*a);
 spark(c,717,151-66*shoot,13,a*gs((t-39.66)*2.3));
 cairo_restore(c);
}

// The metal at the base of the helix breaks free into the low sun. A fan
// of reflections carries it over the wet escarpment into the first steps.
inline void path(cairo_t*c,double t){
 double w=B(t,46.93,49.10,51.32,55.96);
 if(w<.001)return;
 for(int j=0;j<233;j++){
   double u=E(48.45,51.11,t-1.35*rn(j*11+7));
   double lift=sin(u*M_PI),x=720-u*361+lift*34+R(73*j)*(14+47*lift);
   double y=197+223*(1.-sq(1-u))+(1.-.94*u)*R(j*11)*42;
   double alpha=w*(.39+.38*sin(3.5*t+j))*(1.-.79*u);
   if(j%13==0)haze(c,x,y,38,31,gold,alpha);
   if(j%17==0)spark(c,x,y,5.43,alpha);
   dab(c,x,y,.61+rn(4*j)*1.66,shine,alpha);
 }
}

// The wound extends through the exposed bedrock on both shores. A pale
// mineral seam grows back along it, beginning at the water and moving inland.
inline void seam(cairo_t*c,double t,int bank){
 double body=B(t,125.28,127.25,132.01,134.81)+B(t,136.93,138.63,141.67,143.08);
 if(body<.001)return;
 for(int j=0;j<6;j++){
   int hand=j%2?-1:1;if(hand!=bank)continue;
   double x=hand<0?582+22*j:947+38*j,y=hand<0?404.+5*j:331.+6*j;
   double xx=x,yy=y;
   for(int i=1;i<=67;i++){
     double u=i/67.,growth=E(125.5,127.58,t-1.2*u);
     double seal=E(t>135?140.45:129.57,t>135?141.2:130.58,t-.66*u);
     double b=body*growth*(.42+.47*(1-u));
     x+=hand*(3.8+3*rn(7*i+51*j));
     y+=1.05+R(j*641+3*i)*4.35;
     double width=(1.-.83*u)*(2.4+1.45*rn(27*i));
     seg(c,xx,yy,x,y,width+1.2,0x322723,b*.88);
     seg(c,xx,yy,x,y,width,0xf1ae3f,b*seal);
     seg(c,xx,yy-1,x,y-1,width*.43,pearl,b*(.32+.68*seal));
     if(i%3==0){
       double dx=hand*(13+rn(12*i)*14),dy=R(i*17)*14;
       seg(c,x,y,x+dx,y+dy,width*.5,0x352213,b);
       seg(c,x,y-.4,x+dx,y+dy-.7,width*.33,shine,b*seal);
       haze(c,x,y,23,13,gold,b*seal*.69);
     }
     xx=x;yy=y;
   }
 }
}

}
