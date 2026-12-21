#pragma once
// A whorl, a fracture and a river share the same shoreline. Each is drawn
// in time, from the recorded phrases. No camera motion or animated plates.
namespace trace {
using namespace tide;

// The whorls rise out of tidal lines on "like it knew my name". Two cores
// and a triangular junction below them give the ridges their bifurcations.
inline void whorl(cairo_t*c,double t){
 const double a=B(t,14.02,16.85,19.96,24.12);
 if(a<.001)return;
 cairo_save(c);
 cairo_arc(c,720,197,139,0,tau);cairo_clip(c);
 haze(c,720,197,175,188,pearl,.9*a);
 cairo_translate(c,720,196);cairo_rotate(c,-.27);
 for(int k=-17;k<=17;k++){
   double d=k*5.,age=t-13.87-abs(k)*.042;
   double inked=E(0,2.22,age);if(inked<.002)continue;
   for(int j=0;j<101;j++){
     double v=j*.01;
     auto ridge=[&](double v){
       double x=(v-.5)*200,y=d;
       for(int dir:{-1,1}){
         double u=x-17*dir,q=y-6*dir,r=sqrt(u*u+q*q);
         double twist=inked*(3.55+.41*dir)*gs(r/47);
         x=17*dir+u*cos(twist)-q*sin(twist);
         y=6*dir+q*cos(twist)+u*sin(twist);
       }
       return Pt{.9*x,1.21*y+(6-5*inked)*sin(.07*x+t*1.36)};
     };
     auto p=ridge(v),q=ridge(v+.01);
     double alpha=a*E(.07,.44,inked-v*.6)*E(1.,.61,sqrt(sq(v*2-1)+sq(d/93)));
     alpha*=.73+.17*sn(j*.53+k*3.5);
     seg(c,p.x,p.y,q.x,q.y,1.7+sn(.41*j+k)*.31,0x654123,alpha);
     seg(c,p.x,p.y-1,q.x,q.y-1,.62,shine,.86*alpha);
     if(j%11==0)dab(c,p.x,p.y,1.23,gold,alpha*(.5+.47*sn(j+t*2.3)));
   }
 }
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

// One squall crosses the whole valley. Its rain shadow moves against the
// foam. At the opening in the cloud, broken wavelets catch the sky again.
inline void squall(cairo_t*c,double t){
 double grief=B(t,189.78,192.6,195.94,200.39);
 double release=B(t,197.63,199.81,202.79,206.81);
 if(grief+release<.001)return;
 cairo_save(c);
 auto *g=cairo_pattern_create_linear(0,4,0,497);
 cairo_pattern_add_color_stop_rgba(g,0,.05,.091,.16,.44*grief);
 cairo_pattern_add_color_stop_rgba(g,.47,.095,.134,.19,.32*grief);
 cairo_pattern_add_color_stop_rgba(g,1,.08,.136,.185,.19*grief);
 cairo_set_source(c,g);cairo_paint(c);cairo_pattern_destroy(g);
 double part=E(197.2,201.8,t),sun=1017.-288*part;
 if(release>.001){
   for(int j=0;j<63;j++){
     double x=sun+R(j)*169*part,y=69+R(j+23)*58,dx=-358*part+R(j+457)*210;
     double length=261+rn(j+407)*147;
     auto *shaft=cairo_pattern_create_linear(x,y,x+dx,y+length);
     cairo_pattern_add_color_stop_rgba(shaft,0,1.,.92,.68,0.);
     cairo_pattern_add_color_stop_rgba(shaft,.32,1.,.92,.68,.056*release);
     cairo_pattern_add_color_stop_rgba(shaft,.85,1.,.98,.84,.029*release);
     cairo_pattern_add_color_stop_rgba(shaft,1.,1.,.98,.84,0.);
     cairo_move_to(c,x,y);cairo_line_to(c,x+dx-24,y+length);cairo_line_to(c,x+dx+44,y+length);
     cairo_close_path(c);cairo_set_source(c,shaft);cairo_fill(c);cairo_pattern_destroy(shaft);
   }
   haze(c,sun,121,378,158,pearl,.9*release);
   haze(c,630,371,423,115,gold,.56*release);
 }
 for(int j=0;j<413;j++){
   double u=rem(rn(3*j)+t*(.072+.061*rn(4*j))),x=1513-1610*u;
   double y=425+R(3*j+1)*88+sin(x*.024+t*3.86)*5;
   double wet=grief*E(140,394,x)*E(497,391,y);
   double glint=release*gs((x-704)/264.f);
   double a=(wet*.53+glint*.74)*(.6+.37*sn(2.34*t+j))*E(0,.06,u)*E(1,.94,u);
   double d=5+21*rn(j*14+2);
   seg(c,x,y,x-d,y+R(j*7+3)*1.65,.48+rn(j+501)*1.46,shine,a);
   if(j%23==0)spark(c,x,y,4,glint*a);
 }
 cairo_restore(c);
}
}
