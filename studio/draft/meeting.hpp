#pragma once
#include "common.hpp"

// The tide makes two generations reach. The coordinates of the two pads
// are solved first. All the knuckles and the wrist follow from bone lengths
// in millimetres, with an independent roll and three axes on the thumb.
namespace meeting {
constexpr double piMeeting=3.14159265358979323846, meetTime=267;
constexpr Pt centre{720,196};
inline double ease(double a,double b,double t){
 double f=std::clamp((t-a)/(b-a),0.,1.);return f*f*(3-2*f);
}
inline double salt(unsigned n){
 n=(n^61u)^(n>>16);n*=9u;n^=n>>4;n*=0x27d4eb2du;
 return (n^(n>>15))*2.3283064365386963e-10;
}
inline double bend(double t){return ease(253.9,255.9,t)*ease(259.45,257.21,t);}
inline Pt tip(double t,bool early){
 const double u=early?t:t-2.25*ease(262,253,t);
 const double start=1-ease(247.28,253,u),take=1-ease(257.21,261.55,u);
 const double reach=1-ease(261.55,264.3,t),last=1-ease(265.09,meetTime,t);
 const double tide=bend(t),a=early?1:-1;
 double x=start*108+take*(early?29:32)+tide*(early?13:7)+reach*17+
           (early?6.:8.)*last;
 double y=a*(17*start+7*take+9*reach)+tide*(early?38:17)+
          (a*2.2+1.32*sin(1.46*t+a)+.31*sin(4*t))*last;
 return {centre.x-a*x,centre.y+y};
}

struct V{
 double x=0,y=0,z=0;
 V operator+(V r)const{return {x+r.x,y+r.y,z+r.z};}
 V operator-(V r)const{return {x-r.x,y-r.y,z-r.z};}
 V operator*(double k)const{return {k*x,k*y,k*z};}
 V cross(V v)const{return {y*v.z-z*v.y,z*v.x-x*v.z,x*v.y-y*v.x};}
 V unit()const{return *this*(1./std::sqrt(x*x+y*y+z*z+1.e-12));}
};
inline V mix(V a,V b,double w){return a+(b-a)*w;}
struct Knot{V c;double width,height,shade=0;};
struct Vertex{V loc;double tone;};

// A private supersampled depth tile for each side keeps the far fingers,
// fingernails and individual strands occluded by the nearest surface.
struct Hand {
 // Nonnegative indices are digit chains, negative indices are the other surfaces.
 enum Surface { dorsum=-1, cuff=-2, web=-3 };
 Hand()=default;
 Hand(const Hand&)=delete;
 Hand& operator=(const Hand&)=delete;
 static constexpr int scale=4,W=146*scale,H=290*scale;
 struct Sample{float z,tone;};
 std::vector<Sample> tile;
 cairo_surface_t* plate=cairo_image_surface_create(CAIRO_FORMAT_ARGB32,W/2,H/2);
 ~Hand(){cairo_surface_destroy(plate);}
 double t,unit,tilt,roll,angle;
 bool early;
 V anch;
 V rotate(V p)const{
   double y=p.y*cos(roll)-p.z*sin(roll),z=p.y*sin(roll)+p.z*cos(roll);
   double x=p.x*cos(tilt)-z*sin(tilt);z=p.x*sin(tilt)+z*cos(tilt);
   return {x*cos(angle)-y*sin(angle),x*sin(angle)+y*cos(angle),z};
 }
 V loc(V p)const{return rotate(p)*(unit*scale)+anch;}
 void triangle(Vertex a,Vertex b,Vertex d){
   V h=a.loc,u=b.loc-h,v=d.loc-h;double det=u.x*v.y-u.y*v.x;
   if(fabs(det)<1.e-6)return;
   int x0=std::max(0,(int)std::min({h.x,b.loc.x,d.loc.x})),x1=std::min(W-1,(int)std::max({h.x,b.loc.x,d.loc.x}));
   int y0=std::max(0,(int)std::min({h.y,b.loc.y,d.loc.y})),y1=std::min(H-1,(int)std::max({h.y,b.loc.y,d.loc.y}));
   double dp=v.y/det,dq=-u.y/det;
   for(int y=y0;y<=y1;++y){
     double p=(x0+.5-h.x)*dp-(y+.5-h.y)*v.x/det;
     double q=(x0+.5-h.x)*dq+(y+.5-h.y)*u.x/det;
     for(int x=x0;x<=x1;++x,p+=dp,q+=dq){
       if(p<-.000001||q<-.000001||p+q>1.000001)continue;
       float z=h.z+p*u.z+q*v.z;
       auto &s=tile[y*W+x];
       if(z>s.z)s={z,float(a.tone+p*(b.tone-a.tone)+q*(d.tone-a.tone))};
     }
   }
 }
 void hair(V a,V b,double tone){
   V across=V{b.y-a.y,a.x-b.x,0}.unit()*(.50+.48*std::abs(sin(a.z*.08)));
   triangle({a+across,tone},{a-across,tone},{b,tone+13});
 }
 void loft(const std::vector<Knot>& rings,int digit){
   // Loft cross-sections perpendicular to the flexing bone chain.
   const int n=static_cast<int>(rings.size()),m=digit<0?68:36;
   auto index=[&](int i,int j){return std::clamp(i,0,n-1)*m+(j+m)%m;};
   std::vector<Vertex> mesh(n*m);
   for(int i=0;i<n;i++){
     const auto &k=rings[i];
     V tangent=(rings[std::min(n-1,i+1)].c-rings[std::max(0,i-1)].c).unit();
     V side=digit==4?V{0,.78,-.625}:V{0,1,0};
     V up=tangent.cross(side).unit();side=up.cross(tangent);
     for(int j=0;j<m;++j){
       double a=j*2.*piMeeting/m,h=sin(a),w=cos(a),extra=0;
       if(digit==dorsum){
         // Tendons fan out toward the four knuckles on the dorsum.
         double envelope=ease(-44,38,k.c.x)*ease(107,84,k.c.x)*std::max(0.,h);
         extra=envelope*(1.02*cos((9.+.036*k.c.x)*w+piMeeting)+.35*cos(23*w)+.8);
         double knuckle=std::max(0.,-cos(12.78*w-.22));
         extra+=2.83*ease(72,92,k.c.x)*ease(105,94,k.c.x)*knuckle*h;
       }
       if(digit==cuff){
         extra=(1.+.3*w)*sin(9*a+.01*k.c.x)+1.79*cos(3*a)+.3*cos(19*a);
       }
       V point=k.c+side*(w*k.width)+up*(h*k.height+extra);
       mesh[index(i,j)]={loc(point),k.shade};
     }
   }
   for(int i=0;i<n;++i)for(int j=0;j<m;++j){
     auto &v=mesh[index(i,j)];
     V along=mesh[index(i+1,j)].loc-mesh[index(i-1,j)].loc;
     V around=mesh[index(i,j+1)].loc-mesh[index(i,j-1)].loc;
     V normal=around.cross(along).unit();
     double d=.46*normal.x-.71*normal.y+.53*normal.z;
     double rim=1-std::abs(normal.z);
     double edge=std::max(0.,.84*normal.x-.54*normal.y);
     double glint=std::max(0.,.24*normal.x-.4*normal.y+.884*normal.z);
     double hot=ease(262,267.2,t)*ease(108,0,W-v.loc.x);
     double light=81+104*d+32*pow(glint,16)+edge*rim*72+11*hot-43*rim;
     if(digit==dorsum){
       light+=4*sin(.1*rings[i].c.x+2*j);
       if(early)light-=ease(98,14,rings[i].c.x)*48;
     }else if(digit==cuff){
       light=144+68*d+36*sin(.4*rings[i].c.x+3.*j)+17*cos(2.3*j);
     }else if(digit>=0){
       // Fine oval nail with a darker cuticle and a sliver of free edge.
       double u=(i-(n-6.3))/3.08, w=(j-.25*m)/(.112*m);
       double r=u*u+w*w;
       if(r<1.71)light+=r<1?(i>=n-4?51.:16.):-83.;
     }
     v.tone+=light;
   }
   for(int i=1;i<n;++i)for(int j=0;j<m;++j){
     auto a=mesh[index(i-1,j)],b=mesh[index(i-1,j+1)],p=mesh[index(i,j)],q=mesh[index(i,j+1)];
     triangle(a,b,p);triangle(b,p,q);
   }

   if(digit==dorsum){
     // Shallow veins turn over the back of the hand and divide again
     // between the knuckles. Their coordinates live on the surface.
     auto vein=[&](std::initializer_list<Pt> path){
       std::vector<Pt> points(path);
       V last;
       for(int p=1;p<int(points.size());++p){
         for(int j=0;j<=12;++j){
           double h=j/12.,u=points[p-1].x+h*(points[p].x-points[p-1].x);
           double a=(points[p-1].y+h*(points[p].y-points[p-1].y)+.005*sin(6*u))*m;
           int k=(int)u,r=(int)a;
           auto at=[&](int i){return mix(mesh[index(i,r)].loc,mesh[index(i,r+1)].loc,a-r);};
           V g=mix(at(k),at(k+1),u-k)+V{0,0,1.9};
           if(j>0){
             V side=V{(g-last).y,-(g-last).x,0}.unit()*1.24;
             double v=mesh[index(k,r)].tone;
             if(fabs(g.x-last.x)+fabs(g.y-last.y)>.002){
               triangle({last,v-46},{g,v-46},{g+side,v+28});
               triangle({last,v-46},{last+side,v+28},{g+side,v+28});
               triangle({last-side,v+14},{g-side,v+14},{g,v-51});
               triangle({last-side,v+14},{last,v-51},{g,v-51});
             }
           }
           last=g;
         }
       }
     };
     vein({{5,.243},{9,.253},{10,.23},{11.25,.226},{12.2,.205},{13.2,.214},{14.2,.19},{15.4,.183}});
     vein({{9,.253},{10.5,.277},{11.9,.279},{12.45,.269},{13.7,.283},{14.3,.283},{15.3,.277}});
     vein({{12.2,.205},{11.55,.169},{11.63,.146},{12.34,.138},{13.23,.127},{14.55,.137}});
     vein({{11.9,.279},{12.65,.332},{13.5,.353},{14.02,.381},{14.8,.387}});
     vein({{4,.145},{8.2,.169},{10.56,.144},{11.63,.146}});
     // Tangential hairs share the transform and depth of the skin.
     int count=early?5200:134;
     for(int l=0;l<count;++l){
       double k=salt(4*l+7)*(early?15.6:7.4),j=salt(l*13+38)*m;
       int i=int(k),a=int(j);
       auto at=[&](int f){return mix(mesh[index(f,a)].loc,mesh[index(f,a+1)].loc,j-a);};
       auto p=at(i),q=at(i+1);
       V root=mix(p,q,k-i)+V{0,0,1.4};
       V outward=(root-loc(mix(rings[i].c,rings[i+1].c,k-i))).unit();
       double d=(early?26:5)*(1+1.25*salt(l+2411))*ease(16.1,10.4,k);
       V sweep=(p-q).unit()*d+V{0,(salt(11*l)-.5)*.58*d,0};
       V mid=root+outward*(d*.19)+sweep*.47;
       double tone=mesh[index(i,a)].tone*(salt(l*9+56)<.18?1.62:.38);
       hair(root,mid,tone);hair(mid,root+sweep+outward*(d*.12),tone);
     }
   }
 }
 void sculpt(){
   // Sheet of forearm flexors, paired wrist bones and metacarpal fan.
   // The earlier hand has a wider wrist and a greater finger-to-palm
   // ratio. The later one has a longer, more opposable first ray.
   double b=bend(t),free=ease(257.21,260.9,t),open=ease(249,253,t);
   double reach=ease(261.55,266.87,t),resonance=ease(267,271.77,t);
   double cycle=sin(1.51*t+(early?0:2)),wag=sin(.82*t-.7);
   unit=early?.553:.568;
   angle=(early?-.215:.301)+.012*cycle+.12*b-.06*free+.02*resonance;
   roll=(early?.464:.623)-.26*b+.13*free-.091*reach+.022*wag;
   tilt=(early?-.047:-.112)+.016*wag+.04*b;
   double wrist=(early?-.235:.092)+.09*b+.14*free-.15*reach-.023*cycle;
   auto arm=[&](double x){return V{x,-1+wrist*x,-1-x*(early?.12:.06)};};
   std::vector<Knot> palm={
     {arm(-160),46,41},{arm(-121),41,38},{arm(-95),37,34},
     {arm(-73),33,29},{arm(-54),30,26},{arm(-35),29,23},
     {arm(-19),28,21.9},{arm(-9),28.1,21.1},{{-4,-1,0},29.9,20.4,5},
     {{2,-1,0},30,19.5,-9},{{7,-2,0},31,19,3},{{21,-4,-1},34,18.3},
     {{42,-4,-2},39,18},{{61,-2,-2},41.5,17.3},{{76,-.7,-1},41.7,16},
     {{85,-.7,-.8},41,15.5},{{92,-1.7,-.8},40.3,13.1},{{97,-3,-1.9},36.8,9.4},{{103,-4,-3.8},31,4.6},{{107,-5,-5.1},20,1}};
   if(early)for(auto &k:palm){
     double u=ease(99,46,k.c.x);k.width*=1+.108*u;k.height*=1+.164*u;
   }
   const double len[5][3]={{42,24,12},{46,27,13},{44,24,12},{34,19,10},{36,30,15}};
   const V root[5]={{94,-29,.4},{99,-9,.5},{96,10,-1},{89,27,-2.6},{25,-22,-7}};
   std::vector<Knot> tubes[5];
   // Separate proximal, middle and distal flexion. Motion rolls out from
   // the base of the index, leaving the other fingers loosely coupled.
   for(int f=0;f<=4;++f){
     auto &list=tubes[f];
     bool thumb=f==4;
     double rad=(f==3?7.86:f==4?11.55:9.24)*(early?1.132:1.);
     double stress=(1-open)*.39+b*.88+(1-free)*.15;
     double fold=(f==0?.218+.25*stress-.13*free+(early?.021:-.103)*reach:
             .624+.077*f+.23*b-.32*free+(early?.321:.185)*reach+.033*cycle-(early?.024:.068)*resonance);
     double stretch=early?(thumb?.93:1.052):1;
     V from=root[f];double yaw;
     if(f==0)yaw=-.095+.036*b+.066*reach;
     else if(thumb)yaw=(early?-1.142:-1.113)+.18*stress+.018*reach;
     else yaw=(f-1.5)*(.051+.088*(free-reach))+.025*wag;
     list.push_back({from+V{-17,0,-2.4},rad*.92,rad*.94});
     list.push_back({from+V{-7,0,-.24},rad*1.01,rad*1.07});
     list.push_back({from,rad*1.045,rad*1.118,2});
     V last;
     for(int j=0;j<3;++j){
       double flex=fold*(j==0?.57:j==1?1.67:2.18);
       if(f==0)flex+=j==0?-.082:j==1?.015:.075;
       if(thumb){
         flex=(j==0?.083:j==1?-.34:-.257)+.29*stress+.041*cycle;
         yaw+=j==0?0:j==1?.586:.242;
       }
       V axis={cos(flex)*cos(yaw),cos(flex)*sin(yaw),-sin(flex)};
       V next=from+axis*(stretch*len[f][j]);
       auto section=[&](double value,double r,double color){
         double s=rad*r;
         list.push_back({mix(from,next,value),s,s*(thumb&&j==0?1.21:1.),color});
       };
       if(j==0){
          section(.2,.97,-5);section(.57,.867,2);
          section(.78,.951,-1);section(.89,.922,-27);
          section(.948,.986,12);section(1,.971,-19);
       }else if(j==1){
          section(.116,.93,-18);section(.287,.859,0);section(.64,.815,3);
          section(.86,.826,-31);section(1,.857,2);
       }else{
          section(.22,.78,-27);section(.52,.742,3);
          section(.8,.788,1);section(1,.79,0);
       }
       from=next;last=axis;
     }
     // Round pulp, with its point of support offset from the distal bone.
     double r=rad*.79;
     for(int i=1;i<=5;++i){
       double a=i*piMeeting/10;
       list.push_back({from+last*(r*sin(a)),r*cos(a),r*cos(a)});
     }
     if(f==0){
       auto target=tip(t,early);
       double x=W-std::abs(target.x-centre.x)*scale;
       // The pads yield by a millimetre against the shared contact plane.
       // The depth tiles terminate exactly at that plane.
       x+=unit*scale*ease(meetTime-.03,meetTime+.19,t)*1.27;
       double y=H*.5+(target.y-centre.y)*scale;
       anch=V{x-r*unit*scale,y,0}-rotate(from)*(unit*scale);
     }
   }
   {
     // The web between thumb and index follows the first metacarpal.
     const V base=tubes[4][9].c;
     const V seam={91,-34,-3};
     std::vector<Knot> thenar={
       {base+V{-13,11,-5},4,4,-24},
       {base+V{-6,8,-3},8.5,9,-17},
       {base+V{0,5,0},10.5,10,-6},
       {mix(base,seam,.17)+V{1,3,1},10.5,10.5,4},
       {mix(base,seam,.36)+V{1,2,1},9.5,9,-3},
       {mix(base,seam,.63)+V{0,2,0},8.5,7.7,-9},
       {mix(base,seam,.88),8,6,-12},
       {seam+V{8,0,1},4,4,-6}
     };
     loft(thenar,web);
   }
   loft(palm,dorsum);
   if(!early){
     std::vector<Knot> linen={
       {arm(-136),53,46},{arm(-99),50,41},{arm(-76),44,37,-46},
       {arm(-71),45,38,19},{arm(-63),39.5,33,-35},{arm(-49),36.7,30.2},
       {arm(-45.2),37.2,30.5,-54},{arm(-42),36.9,30.4,22},
       {arm(-28),36.6,29.9,19},{arm(-25),36,29.3,-44},
       {arm(-22),36.1,29.4,29},{arm(-21),33.9,27.4,-57},
       {arm(-20.6),23.5,20.9,-120}};
     loft(linen,cuff);
   }
   for(int j=0;j<5;++j)loft(tubes[j],j);
 }
 void finish(){
   cairo_surface_flush(plate);
   auto* dst=(unsigned*)cairo_image_surface_get_data(plate);
   // Local depth attenuation at intersections, and a burin stroke where
   // a contour turns away from the sky. The paper texture is stationary.
   for(int y=0;y<H;y+=2)for(int x=0;x<W;x+=2){
     unsigned shade=0,weight=0;
     for(int dy=0;dy<2;++dy)for(int dx=0;dx<2;++dx){
       int i=(y+dy)*W+x+dx;
       auto s=tile[i];if(s.z<-1000)continue;
       double value=s.tone;
       if(x>16&&x<W-17&&y>16&&y<H-17){
         double contour=0,shadow=0;
         for(int d:{-1,1,-W,W}){
           double gap=s.z-tile[i+d*3].z;
           contour+=std::clamp((gap-2.)*.055,0.,1.);
           shadow+=std::clamp((tile[i+d*15].z-s.z-6.)*.056,0.,1.);
         }
         value-=std::min(37.,shadow*22)+std::min(87.,contour*71);
       }
       shade+=unsigned(std::clamp(value,0.,255.));++weight;
     }
     if(!weight){*dst++=0;continue;}
     double v=double(shade)/weight;
     double incise=sin(.622*x-.44*y+.42*sin(.176*y)+salt(x+y*W));
     double cross=cos(.478*x+.674*y+.35*sin(.14*x));
     v+=salt(x*283+y*733)*32-9;
     v-=ease(248,38,v)*(54*ease(.47,.91,incise)+33*ease(.71,.96,cross)-18);
     double amber=std::clamp(v*(255.-v)*.000061,0.,1.);
     auto byte=[&](double v){return unsigned(std::clamp(v,0.,255.)*weight*.25+.5);};
     *dst++=(byte(255)<<24)|(byte(20+.916*v+31*amber)<<16)|(byte(12+.873*v+5*amber)<<8)|byte(10+.794*v-4*amber);
   }
   cairo_surface_mark_dirty(plate);
 }
 void paint(cairo_t*c,double when,bool ancestor,double alpha){
   if(alpha<.001)return;
   t=when;early=ancestor;tile.assign(W*H,{-1.e5,0});
   sculpt();finish();
   cairo_save(c);cairo_translate(c,centre.x,centre.y);
   cairo_scale(c,(early?1.:-1.)*2/scale,2./scale);
   cairo_set_source_surface(c,plate,-W/2,-H/4);
   cairo_pattern_set_filter(cairo_get_source(c),CAIRO_FILTER_BILINEAR);
   // Edge clamping prevents a translucent seam where the two tiles meet.
   cairo_pattern_set_extend(cairo_get_source(c),CAIRO_EXTEND_PAD);
   cairo_rectangle(c,-W/2,-H/4,W/2,H/2);cairo_clip(c);
   cairo_paint_with_alpha(c,alpha);cairo_restore(c);
 }
};
inline void draw(cairo_t*c,double t){
 if(t<=247.28)return;
 static thread_local Hand hand;
 cairo_save(c);cairo_arc(c,centre.x,centre.y,142.5,0,2*piMeeting);cairo_clip(c);
 hand.paint(c,t,true,ease(247.28,249.5,t));
 hand.paint(c,t,false,ease(250,252.18,t));
 cairo_restore(c);
}
}
