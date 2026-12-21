#pragma once
namespace wisdom {
using namespace tide;
// From the contact, a tide climbs into a canopy. The smaller root system
// returns its branches into the sea drawn in the print below the two hands.
struct Crown{
 cairo_t*c; double t,opacity;
 void limb(int seed,double x,double y,double theta,double length,double radius,double birth,int level,int dir){
  double age=t-birth;
  if(age<=0)return;
  double q=E(0,.86,age),wind=sin(t*2.3+x*.039+dir*.016*y)*.064;
  theta+=wind*(.8-.088*level);
  double a=theta+R(seed*11)*.19;
  double xx=x+sin(a)*length*q,yy=y-dir*cos(a)*length*q;
  double dx=(xx-x)*.48+.147*length*q*R(13*seed),dy=(yy-y)*.45;
  auto path=[&](double off){
   cairo_move_to(c,x+off,y);
   cairo_curve_to(c,x+dx*.51+off,y+dy*.68,x+dx*1.23+off,y+dy*1.74,xx+off,yy);
  };
  path(0);ink(c,0x79421d,.63*opacity);cairo_set_line_width(c,radius+.4);cairo_stroke(c);
  path(-radius*.121);ink(c,0xfff5d5,.92*opacity);cairo_set_line_width(c,radius*.62);cairo_stroke(c);
  if(q<.99)dab(c,xx,yy,1.4,shine,.8*opacity);
  if(level>0){
   double turn=(.38+rn(seed+26)*.28);
   for(int j=0;j<2;j++){
    double r=rn(seed*7+j);
    limb(seed*3+j,xx,yy,a*.79+(j?1:-1)*turn,length*(.671+.19*r),radius*.71,birth+.598+r*.091,level-1,dir);
   }
   if(level==4 || level==2)limb(seed*3+2,xx,yy,a*.49,length*.75,radius*.69,birth+.67,level-1,dir);
  }else{
   double f=E(.23,1.22,age);
   double col=rn(seed);
   cairo_save(c);cairo_translate(c,xx,yy);cairo_rotate(c,theta*dir+.27*sin(t*3.55+seed));cairo_scale(c,1,.47);
   dab(c,0,0,(1.1+3.7*col)*f,col>.68?0xd9993e:0x9b7439,.78*opacity);
   dab(c,-1,-.4,1.4*f,pearl,.8*opacity);cairo_restore(c);
  }
 }
};
void draw(cairo_t*c,double t){
 if(t<267)return;
 double w=E(267,268.1,t);
 cairo_save(c);
 Crown crown{c,t,w};
 for(int j:{-1,1}){
  int n=j==1?6:5;
  crown.limb(j+17,720,196,.032,33,2.45,268.1,n,j);
  for(int k:{-1,1})crown.limb(6+j*2+k,720,196,k*.715,30,1.95,268.94,n-1,j);
 }
 for(int i=0;i<77;i++){
  double v=rn(45*i+39),a=t-267.-3.7*v;if(a<=0)continue;
  double d=1-exp(-a*.46),x=720+sin(i*2.4+a*.14)*d*(167.+95*rn(i)),y=196+d*(R(2*i+4)*155-20);
  dab(c,x,y,.5+1.07*rn(i*7),shine,w*(.32+.29*sin(t*2.1+i*8)));
 }
 cairo_restore(c);
}
}
