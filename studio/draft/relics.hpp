#pragma once
#include "fauna.h"

// The ages pass on one unoccupied strip of shore. Impressions, tools,
// embers and weaving record changes as the ice advances and recedes.
namespace relics {
using namespace fauna;
struct Shore : Plate {
 double t;
 explicit Shore(cairo_t*c,double clock):Plate{c},t(clock){texture=-1;}
 // A single trail appears in the light as the water recedes.
 void prints(){
  for(int k=0;k<11;k++){
   double u=k/10.,stamp=50.82+u*3.07;
   double a=W(stamp,stamp+.44,55.2+.91*u,59.4+.78*u,t);
   if(a<.001)continue;
   double x=322+281*u+sin(6*u)*7,y=425-19*u+6*sin(4*u)+8*(k%2);
   push({x,y},1.53-u*.6,-.16+.2*(k%2));
   shade(0,0,16,7,.82*a,0xffb948);
   dot({-4,0},3.2,1.84,walnut,a);
   dot({2,0},5.1,2.53,walnut,a);
   dot({-4,-.65},3,1.65,chalk,.94*a);
   dot({2,-.6},5.4,2.21,0xffe198,.92*a);
   for(int j=0;j<5;j++)dot({8.7-.14*j*j,(k%2?1:-1)*(-2.2+j)},1-j*.085,.6,chalk,a);
   pop();
  }
 }
 // A single ochre stencil. A line of light fills the palm before the
 // gold seam closes across the rock.
 void pigment(V wrist,double angle,double scale,double alpha,int dir){
  if(alpha<.0001)return;
  push(wrist,scale,angle,dir);
  V knuckles[]={{-12,-11},{-10,-22},{-3,-23},{4,-22},{11,-19}};
  V ends[]={{-25,-22},{-18,-41},{-6,-46},{8,-43},{20,-33}};
  auto dist=[&](V p){
   double d=((p+V{0,13}).len()-14);
   for(int j=0;j<5;j++){
    V r=ends[j]-knuckles[j],q=p-knuckles[j];
    double t=sat((r.x*q.x+r.y*q.y)/(r.x*r.x+r.y*r.y));
    d=std::min(d,(q-r*t).len()-(j?3.31:4.31)+.77*t);
   }
   return d;
  };
  for(int j=0;j<1270;j++){
   V q={hash(3*j)*84-42,hash(3*j+1)*78-61};
   double d=dist(q);
   if(d<=0||d>15)continue;
   double f=(1-S(0,15,d))*alpha;
   dot(q,1.29+hash(j*3+2),.71+.93*hash(j*3+2),j%3?0x995232:0x67361f,.58*f,.18);
  }
  pop();
 }
 void stencil(){
  double a=W(126.5,128.68,132,135,t),b=W(129.54,130.96,132.8,135.41,t);
  pigment({345,449},-.17,1.27,a,1);
  shade(342,431,26,24,b*.78,chalk);
  V p={342,431};
  for(int j=0;j<5;j++){
   double u=S(129.75+.06*j,130.8+.11*j,t);
   V target=V{345,449}+arc(-2.6+.37*j,j==0?42:j==4?49:55);
   V v=lerp(p,target,u);
   shade(v.x,v.y,9,9,b*.80,0xffc84c);
   line(p,v,chalk,1.05,b*(1-.71*u));
  }
 }
 void brand(V a,V b,double width){
  V mid=lerp(a,b,.55)+V{2,2};
  V side=(b-a).unit().perp();
  skin({{a,width*.52},{lerp(a,mid,.61),width*.88},{mid,width},
        {lerp(mid,b,.68)+V{0,1},width*.8},{b,width*.61}},0x83502a,0xdbae68,walnut,.72,.56);
  for(int j=0;j<4;j++){
   V tip=b+(b-a).unit()*(1+4.6*hash(j+12))+side*(hash(j+16)-.5)*width;
   line(b+side*width*(.28-j*.2),tip,j%2?walnut:gold,.93);
  }
  for(int j=0;j<6;j++){
    V offset=side*(width*(hash(j)*2-1));
    bow(a+offset*.5,mid+offset,b+offset,j%3?walnut:straw,.74,.66);
  }
  V fork=mid+V{(b-a).x*.25,-11};
  line(mid,fork,burnt,width*.81);
  line(fork,fork+V{3,-1},straw,width*.31);
 }
 // A chambered shell is exposed where the terrestrial creatures emerged.
 // The ribs follow a logarithmic spiral. Glancing light moves from the
 // inner whorl to the lip before the whole shell disappears under ice.
 void fossil(){
  auto point=[](double a,double f){
   double r=(1.2+2.4*std::exp(.173*a))*f, phase=a+.58;
   return V{r*cos(phase),.72*r*sin(phase)};
  };
  push({383,405},1.18,-.19);
  shade(1,14,67,19,.56);
  double exposed=S(160.85,165.69,t),beam=1.7*(t-164);
  for(int i=0;i<98;i++){
   double a=i*.177,b=a+.19;
   double op=S(i*.006,i*.006+.39,exposed);if(op<.001)continue;
   double shine=W(beam-1.2,beam,beam+.4,beam+1.8,a);
   auto edge=[&](double h,double f){
    V r=point(h,f);return r+V{0,4.*(f-.68)*(f-.68)};
   };
   V in=edge(a,.35),out=edge(a,1),high=edge(a-.14,.68);
   V right=edge(b,1),low=edge(b-.14,.68),end=edge(b,.35);
   M(in);Q(in,high,out);L(right);Q(right,low,end);close();
   grad(in,out,0x755133,i%3?0xc69052:0xdba76b,0x614530,op,.44);
   bow(in,high,out,walnut,.45+.46*i/98.,op*.76);
   bow(edge(a+.027,.39),high,edge(a+.039,.98),chalk,.45+i*.009,op*(.58+.42*shine));
   line(out,right,straw,.73,op);
   if(shine>.001)shade(high.x,high.y,9,11,shine*.68*op,0xffcc5b);
  }
  // Flecks of sand break up the outline at the contact plane.
  for(int j=0;j<133;j++){
   double x=109*(hash(j+211)-.5),y=13+hash(j+77)*11+2*sin(x*.16)+.16*x;
   dot({x,y},.48+1.71*hash(j+4),.31+.53*hash(j+9),j%3?straw:walnut,.53);
  }
  pop();
 }
 // The facets of a biface catch lightning in the last moments before
 // inundation. The same water that obscures it delivers the driftwood.
 void flint(){
  push({386,418},1.13,-.23);
  shade(-4,8,74,17,.74);
  const V edge[]={{-47,1},{-45,-10},{-39,-17},{-25,-22},{-12,-21},{5,-17},
                  {18,-15},{34,-10},{53,-4},{36,1},{24,6},{12,8},{2,11},
                  {-9,12},{-23,12},{-35,10},{-42,7},{-47,1}};
  double beam=(t-191.1)*29;
  for(int i=0;i<17;i++){
   V a=edge[i],b=edge[i+1],p={-13+hash(i)*14,-4+hash(i+8)*3};
   V mid=lerp(a,b,.48),lip=lerp(mid,p,.26+hash(i+23)*.16);
   M(a);L(b);L({-5,-4});close();
   grad(mid,p,0x918a79,0x554f44,0x282b27,1,.51);
   M(a);Q(a,lip,b);L(a);
   grad(mid,lip,0xeee0c6,0x8c9188,0x535856,1,.36);
   line(a,b,straw,.83);
   double light=W(beam-78,beam-60,beam-49,beam-34,mid.x);
   for(int j=1;j<6;j++){
    double u=j*.117;
    bow(lerp(a,p,u),lerp(lip,p,u),lerp(b,p,u),j%2?chalk:walnut,.44,.21+.61*light);
   }
   if(light>.001)shade(mid.x,mid.y,9,8,.66*light,0xffe197);
  }
  for(int j=0;j<29;j++){
   V p={hash(j+226)*118-65,11+8*hash(512+j)};
   double r=.68+hash(182+j)*3.26;
   M(p);L(p+V{r,-r*.55});L(p+V{r*1.74,.21});close();
   fill(j%3?0x4e493c:straw,.76);
   line(p,p+V{r,-r*.55},chalk,.64,.87);
  }
  pop();
 }
 // The fork rolls in the swash. Once wedged between two stones it
 // remains grounded. Wind carries the embers up from that same point.
 void driftwood(){
  double beach=S(201.92,205.62,t),wet=1-beach;
  V root={372+169*wet,419-7*wet+4*wet*sin(t*4.6)};
  V end=root+arc(pi+.016+.29*wet*sin(t*1.56),86);
  shade(root.x-41,root.y+6,65,8,.68);
  brand(root,end,5.64);
  V fork=lerp(root,end,.63);
  brand(fork,fork+V{-30,-16+wet*7},2.22);
  for(int j=0;j<28;j++){
   double u=hash(99+j),v=fract(t*.84+hash(211+j));
   V p=lerp(end,root,u)+V{v*21,6+3*sin(7*u+4*t)+5*v};
   line(p,p+V{5+hash(j)*11,-.2},chalk,.56+hash(j+18),wet*sin(pi*v));
  }
  double spark=W(205.62,206.87,208.44,210.32,t);
  if(spark>.001){
   V p=lerp(end,root,S(205.59,208.42,t));
   shade(p.x,p.y,24,16,spark*.72,0xffb52f);
   shade(p.x,p.y,8,6,spark,0xffde77);
   dot(p,3.71,1.43,chalk,spark);
  }
 }
 void camp(){
  double flame=S(207.85,209.44,t);
  double glow=flame*(.91+.08*sin(6.01*t)+.08*sin(15.41*t));
  shade(365,424,118,13,.78);
  shade(365,417,118,19,.87*glow,0xffa62c);
  for(int j=0;j<12;j++){
    double u=tau*j/12.;
    dot({365+cos(u)*33,420+sin(u)*6},5+hash(j*2)*4,2+hash(j*2+1)*3,j%2?0x44342d:0x75604a);
  }
  brand({391,422},{337,425},3.8);
  brand({343,418},{396,417},4.1);
  driftwood();
  if(flame<.001)return;
  shade(365,393,85,91,.47*glow,0xff9f26);
  shade(365,410,54,39,.87*glow,0xffc72a);
  // Independent eddies in a common updraught. No abrupt random frames.
  for(int j=0;j<16;j++){
   double v=fract(.45*t+hash(61+j)),r=3+v*17;
   V q={365-v*58+sin(5*v-t)*17*v,390-118*v};
   shade(q.x,q.y,r,r*1.24,.123*glow*(1-v),j%3?0x837867:chalk);
  }
  for(int j=0;j<31;j++){
   double col=hash(18+j),v=fract(t*(1.57+.68*col)+hash(10+j));
   double x=(col-.5)*36,tip=flame*(14+22*hash(115+j)+23*v-abs(x)*.4);
   V root={365+x,418.+5*sin(28*col)};
   V high=root+V{5*sin(6*v+t*2+x*.12)-5*v,-tip};
   double r=(4.8-1.8*v)*flame;
   M(root+V{-r,0});
   C(root+V{-10,-12},high+V{7,12},high);
   C(high+V{0,8},root+V{13,-19},root+V{r,0});close();
   grad(root,high,0xffffc0,0xffaf27,0xcd4515,.69*glow*sin(pi*v),0);
  }
  for(int j=0;j<48;j++){
   double v=fract(t*(.46+.71*hash(j))+hash(j+39));
   V q={365+(hash(39+j)*2-1)*19-34*v+7*sin(v*7+t+4*j),412.-(81+44*hash(87+j))*v};
   line(q,q+V{1,-2},j%3?0xffda6a:chalk,.68+.74*hash(136+j),glow*(1-v));
  }
 }
 // Wattle ribs are raised, then thatch is laid in courses from the
 // eaves upwards, on the land left behind by the flood.
 void settlement(double t){
  for(int k:{2,1,0}){
   double q=t-231.08-(k==1?4.32:1.1*k);
   if(q<=0)continue;
   double r=S(0,1.5,q),mat=S(1,3.2,q);
   double x=k==2?1391:k==1?1210:1304,y=k==2?343:k==1?347:353;
   push({x,y},k==0?.96:.65);
   shade(1,.5,61,6,r*.64);
   V apex={-4.+k*4.,-46.};
   for(int i=0;i<16;i++){
    double u=i/15.,p=S(.045*i,.78+i*.045,q);
    V base={88*u-44,2+4*sin(u*pi)};
    if(p>0){
     V peak=lerp(base,apex+V{3-5*u,-6},p);
     bow(base,lerp(base,peak,.47)+V{7*u-3.5,1},peak,burnt,1.63,p);
    }
   }
   if(mat>0){
    M({-41,0});Q({-41,0},{-10,11},{42,0});L({37,-16});L({-34,-16});close();
    grad({-28,-10},{34,10},straw,0x88673e,burnt,mat,.68);
    M({-7,4});C({-8,-27},{10,-22},{12,4});close();fill(walnut,mat);
    M({-5,1});C({-7,-18},{9,-18},{9,1});close();
    fill(0xdd9049,mat*(.67+.18*sin(8.2*t)));
    for(int i=0;i<71;i++){
     double u=i/70.,s=hash(i+36);
     V e={95*u-47+1.3*s,-8+3*sin(u*pi)+5*s};
     if(i%2==0)line(e+V{0,1},e+V{3*u-2.5,3*s},burnt,1.12,mat*.92);
     V tip=lerp(e,apex,S(0.17*s,1.,mat));
     bow(e,lerp(e,tip,.44)+V{12*u-6,0},tip,(i%4==0?0x493722:i%2?0x9d7648:0x7e5c42),2.22,mat);
     line(e+V{.7,0},lerp(e,tip,.64),straw,.62,mat*(.43+.35*s));
    }
    for(int l=0;l<3;l++){
      double u=.39+l*.22;
      V a=lerp(V{-48,-8},apex,u),b=lerp(V{48,-8},apex,u);
      bow(a,lerp(a,b,.5)+V{0,9-6*u},b,walnut,.89,S(u,u+.15,mat));
    }
    if(k==0)for(int j=0;j<43;++j){
      double v=hash(j+327),u=hash(j+694);
      V pt=apex+V{(v*2-1)*34*(1-u),37*(1-u)};
      V tuft={(v-.5)*4,2+6*hash(824+j)};
      line(pt,pt+tuft,j%3?straw:burnt,.58+v,.74*mat);
    }
    // Narrow wood smoke unrolls in the land breeze, then dissolves.
    if(k!=2)for(int i=0;i<34;i++){
     double age=fract(t*.24+.031*i),w=age*(1-age);
     V center=apex+V{-40*age+7*sin(10*age-1.5*t)*age,-66*age};
     shade(center.x,center.y,2+16*age,4+12*age,w*.53*S(2.8,4.9,q),chalk);
    }
   }
   pop();
  }
  double camp=S(232.1,233.7,t);
  if(camp>.002){
   shade(1244,366,24,4,.54*camp);
   for(int i=0;i<6;i++){
    double n=i*2.4+t*9;
    line({1233+3.*i,366},{1240+2.*i,365+sin(1.8*i)},burnt,3,camp);
    V pt={1244+cos(n)*4,362};
    bow(pt,pt+V{sin(n+1)*4,-8},pt+V{cos(n)*4,-12+sin(n)*4},i%3?0xe19030:chalk,2.6,camp*.93);
   }
   shade(1244,357,33,38,.37*camp,0xffba4a);
   for(int i=0;i<11;i++){
    double f=fract(t*.62+hash(i+734));
    dot({1244+8*sin(i+t*2)*f-21*f,358.-41*f},.82,.76,chalk,camp*(1-f));
   }
  }
 }
 // Bundles of reeds become a shelter before the first boats arrive.
 void rafters(){
  V eave={402,418};
  double angle=-.54-.45*S(218.31,221.93,t);
  V spar=eave+arc(-pi-angle,124);
  double weave=S(222.39,230.7,t);
  V left={266,421};
  shade(341,421,97,11,.67);
  if(t>220.87){
   double a=S(220.87,222.8,t);
   for(int i=0;i<8;i++){
    V base={left.x+hash(12+i)*116,416+hash(6+i)*3};
    V tip=spar+V{-4+9*hash(4+i),-2.-8*hash(8+i)};
    line(base,lerp(base,tip,a),walnut,2.4,a);
   }
   M(left);L(spar);L(eave);close();grad({338,324},{336,418},straw,burnt,walnut,.86*weave,.66);
   for(int i=0;i<64;i++){
    double u=i/63.,f=S(.38*u,.86+.14*u,weave);
    if(f<=.001)continue;
    V foot=lerp(left,eave,u)+V{0,hash(i)*5},tip=lerp(foot,spar+V{2,-3},f);
    bow(foot,lerp(foot,tip,.5)+V{hash(i+1)*6,2},tip,i%3?0x865634:0xb7894a,2.74,f);
    line(foot+V{1,0},tip,straw,.66,f*.81);
   }
   for(int i=0;i<6;i++){
    double f=.1+.14*i,a=S(f,f+.15,weave);
    V lhs=lerp(left,spar,f),rhs=lerp(eave,spar,f);
    bow(lhs,lerp(lhs,rhs,.5)+V{1,7},rhs,walnut,1.78,a);
   }
   M({321,420});C({303,356},{371,366},{359,419});close();fill(0x332821,.96*weave);
   M({324,420});C({316,390},{360,387},{355,418});close();fill(0xe29943,.53*weave);
   line(left,spar,walnut,3.22,a);line(left+V{1,0},spar,straw,1.04,a);
  }
  line(eave,spar,walnut,4.54);line(eave+V{.55,.54},spar+V{.55,.54},straw,1.22);
 }
 // The weave opens in the breeze as the tide ebbs.
 void net(){
  double rise=S(232.6,239.71,t);
  V a={359,343},b={462,339};
  for(V q:{a,b}){
   line(q+V{1,-19},{q.x,424},walnut,4.6);
   line(q+V{1,-17},{q.x+1,423},straw,1.14);
   for(int j=0;j<5;j++)line(q+V{-3,-4.+2*j},q+V{3,-6.+2*j},j%2?straw:burnt,1.5);
  }
  auto linepoint=[&](double u,double v){
    return lerp(a,b,u)+V{v*sin(t*2.7+7*u)*5,9*sin(u*pi)+v*56*rise+sin(7*u-t*2)*v*4};
  };
  for(int i=0;i<=17;i++){
   double u=i/17.;V r=linepoint(u,1);
   for(int j=0;j<11;j++){
    double f=u+(j%2?1:-1)*sin(u*pi)/82.;
    double g=u-(j%2?1:-1)*sin(u*pi)/82.;
    V right=linepoint(f,j/11.),down=linepoint(g,(j+1)/11.);
    line(right,down,walnut,.89);
    line(right+V{.82,0},down+V{.82,0},chalk,.62);
    if(i<17)line(right,linepoint(f+1/17.,j/11.),walnut,.77,.76);
   }
   if(i%3==0)dot(r,2.3,3.11,burnt,rise);
  }
  for(int i=0;i<28;i++){
   for(double v:{0.,1.})line(linepoint(i/28.,v),linepoint((i+1)/28.,v),walnut,1.3);
  }
 }
};

inline void village(cairo_t*c,double t){
 double a=W(231,232.1,238.1,242.6,t);
 if(a<.0001)return;
 cairo_save(c);cairo_set_tolerance(c,.255);
 cairo_rectangle(c,852,0,588,456);cairo_clip(c);
 Shore shore(c,t);
 cairo_push_group(c);shore.settlement(t);cairo_pop_group_to_source(c);
 auto* mask=cairo_pattern_create_linear(853,0,914,0);
 cairo_pattern_add_color_stop_rgba(mask,0,1,1,1,0);
 cairo_pattern_add_color_stop_rgba(mask,1,1,1,1,a);
 cairo_mask(c,mask);cairo_pattern_destroy(mask);
 cairo_restore(c);
}
inline void draw(cairo_t*c,double t){
 if(t<=50.82||(t>60.26&&t<126.5)||(t>135.41&&t<160.64)||t>243.03)return;
 cairo_save(c);
 cairo_set_line_cap(c,CAIRO_LINE_CAP_ROUND);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);
 Shore f(c,t);
 auto scene=[&](double a,auto fn){
   if(a<.001)return;
   if(a>.999){fn();return;}
   cairo_push_group(c);fn();cairo_pop_group_to_source(c);cairo_paint_with_alpha(c,a);
 };
 if(t>50&&t<61)f.prints();
 if(t>126&&t<136)f.stencil();
 scene(W(160.64,163.89,169.32,172.73,t),[&]{f.fossil();});
 scene(W(189.53,191.92,195.94,198.4,t),[&]{f.flint();});
 scene(W(201.92,203.96,216.92,219.4,t),[&]{f.camp();});
 scene(W(217.46,219.24,229.69,232.91,t),[&]{f.rafters();});
 scene(W(230.42,233.05,240.14,243.03,t),[&]{f.net();});
 cairo_restore(c);
}
}
