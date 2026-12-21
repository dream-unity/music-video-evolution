#pragma once
#include "common.hpp"

// Two related time-lapses, staggered by the sung phrases. Both arms solve from
// the pad back to the wrist so the proportions can still change at contact.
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
// The seal revisits the fin-to-limb motif on two different clocks.
// A visual comparison of homologous structures across branches, not a
// reconstruction of a specific ancestral animal or a linear fossil record.
struct Form {
 double past,hook,opposition,pelt,robust,cloth,fan,web,spread,swim;
 explicit Form(double t=0,bool left=true){
   // The lag gradually increases so that different grips are opposed
   // at first contact. The other hand catches up under the growing tree.
   const double u=left?t:t-1.61-3.94*ease(255.88,267.,t);
   past=1-ease(248.31,269.16,u);
   fan=1-ease(250.85,255.88,u);
   web=1-ease(252.42,257.59,u);
   spread=1-ease(254.78,259.27,u);
   swim=1-ease(251.86,257.21,u);
   hook=ease(255.88,259.27,u)*ease(265.59,261.55,u);
   opposition=ease(260.34,266.22,u);
   pelt=ease(255.57,259.27,u)*ease(267.3,261.55,u);
   robust=ease(259.27,262.56,u)*ease(267.68,263.84,u);
   cloth=left?ease(265.59,269.16,u):0.;
 }
};
inline Pt tip(double t,bool left){
 const double u=left?t:t-1.61*ease(262,253,t);
 const double start=1-ease(247.28,250.85,u),take=1-ease(254.97,261.55,u);
 // Approach the contact plane at a small non-zero speed. Easing all
 // the way to zero would merge the two edges several frames early.
 const double close=std::clamp((t-265.09)/(meetTime-265.09),0.,1.);
 const double reach=1-ease(261.55,264.3,t),last=1-close*close*(1.43-.43*close);
 const double tide=bend(t),a=left?1:-1;
 double x=start*101+take*(left?15:18)+tide*(left?10:7)+reach*13+
           (left?6.:8.)*last;
 double y=a*(17*start+7*take+9*reach)+tide*(left?28:18)+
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
 bool left;
 Form form;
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
         extra=envelope*(1.49*cos((9.+.036*k.c.x)*w+piMeeting)+.39*cos(23*w)+.8);
         double knuckle=std::max(0.,-cos(12.78*w-.22));
         extra+=(3.08+1.4*form.robust)*ease(72,92,k.c.x)*ease(105,94,k.c.x)*knuckle*h;
         // A small peak over the ulnar styloid and a hollow at the wrist.
         extra+=ease(-32,-9,k.c.x)*ease(12,-4,k.c.x)*ease(.32,.91,w)*2.85;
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
     double light=86+96*d+26*pow(glint,16)+edge*rim*69+16*hot-38*rim;
     // Warm backlight moves from the pads towards the wrists at contact.
     double front=(t-meetTime)*172-(W-v.loc.x);
     light+=28*ease(-95.,0.,front)*ease(195.,0.,front);
     if(digit==dorsum){
       double x=rings[i].c.x,w=cos(j*2*piMeeting/m);
       double crest=cos((9+.037*x)*w+piMeeting);
       light+=ease(-11,46,x)*ease(104,91,x)*(13*crest-4*cos(3.*j));
       light+=3*sin(.1*x+2*j);
       light-=form.pelt*ease(118,19,x)*63;
       // Scallop the overlapping scales, fixed in lobe coordinates.
       double cut=sin(.34*x+2.21*cos(1.63*j));
       light+=form.swim*(19*cos(1.63*j)-54*ease(.6,.94,cut));
     }else if(digit==cuff){
       light=144+68*d+36*sin(.4*rings[i].c.x+3.*j)+17*cos(2.3*j);
     }else if(digit>=0){
       // Fine oval nail with a darker cuticle and a sliver of free edge.
       double u=(i-(n-6.3))/3.18, w=(j-.25*m)/(.121*m);
       double r=u*u+w*w;
       if(r<1.62){
         double nail=166+45*glint+15*hot+11*cos(2.6*w);
         if(u>.53)nail+=28;
         double end=r<1?.32*light+.68*nail:light-79.;
         light+= (end-light)*(1.-form.spread);
       }
       // Three skin creases over the second joint. Their positions stay
       // attached to the neighbouring rings through each flexion.
       double hinge=ease(.86,0.,fabs(j/double(m)-.25)*3.7);
       if(i==6||i==8||i==12)light-=hinge*(36+11*cos(.82*j+i));
       if(i==7||i==9||i==11)light+=hinge*(12+5*cos(.82*j+i));
       if(digit!=4)light-=form.pelt*ease(12,2,i)*30;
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
     // Keep roots fixed on the same triangles throughout the transformation.
     // Stagger recession by follicle to avoid popping between coat densities.
     for(int l=0;l<4900;++l){
       double k=salt(4*l+7)*16.7,j=salt(l*13+38)*m;
       double onset=.84*salt(l*19+1001);
       double density=ease(onset,onset+.16,form.pelt);
       if(l<154 && k<8) density=.17+.83*density;
       if(density<.001)continue;
       int i=int(k),a=int(j);
       auto at=[&](int f){return mix(mesh[index(f,a)].loc,mesh[index(f,a+1)].loc,j-a);};
       auto p=at(i),q=at(i+1);
       V root=mix(p,q,k-i)+V{0,0,1.4};
       V outward=(root-loc(mix(rings[i].c,rings[i+1].c,k-i))).unit();
       double d=density*(7+23*form.pelt)*(1+1.15*salt(l+2411))*ease(17.4,11.6,k);
       V sweep=(p-q).unit()*d+V{0,(salt(11*l)-.5)*.43*d,0};
       V mid=root+outward*(d*.22)+sweep*.47;
       double tone=mesh[index(i,a)].tone*(salt(l*9+56)<.16?1.49:.40);
       hair(root,mid,tone);hair(mid,root+sweep+outward*(d*.14),tone);
     }
   }
 }
 void sculpt(){
   // Sheet of forearm flexors, paired wrist bones and metacarpal fan.
   // The bore of the wrist, spread of the palm and proportions of the
   // thumb and fingers follow independent transitions on the same clock.
   form=Form(t,left);
   const double hook=form.hook,strong=form.robust,op=form.opposition;
   double fan=form.fan,webbing=form.web,spread=form.spread;
   double b=bend(t),free=ease(257.21,260.9,t),open=ease(left?248.31:250.85,left?253:254.97,t);
   double reach=ease(261.55,266.87,t),resonance=ease(267,271.77,t);
   double cycle=sin(1.51*t+(left?0:2)),wag=sin(.82*t-.7);
   unit=.623-.067*hook+.012*strong-.102*spread-.065*fan;
   // The pectoral lobes pitch across the swell and roll onto land.
   // The long middle rays fan out behind the forward ray.
   double beat=sin(1.79*t+(left?.52:2.45));
   auto adapt=[](double a,double b,double v){return a+v*(b-a);};
   angle=(left?-.215:.301)+.014*cycle+.12*b-.067*free+.021*resonance;
   roll=.632-.24*hook-.21*b+.13*free-.091*reach+.024*wag+.078*strong;
   tilt=-.116+.069*hook+.016*wag+.04*b;
   angle=adapt(angle,(left?-.37:-.12)+.112*beat+.23*b,spread);
   roll=adapt(roll,.14+.21*beat+.29*b,spread);
   tilt=adapt(tilt,-.09+.067*cycle,spread);
   double wrist=(left?-.235:.092)+.09*b+.14*free-.15*reach-.023*cycle;
   wrist=adapt(wrist,.084*wag,spread);
   auto arm=[&](double x){return V{x,-1+wrist*x,-1-x*(.06+.06*hook)};};
   std::vector<Knot> palm={
     {arm(-160),46,41},{arm(-121),41,38},{arm(-95),37,34},
     {arm(-73),33,29},{arm(-54),30,26},{arm(-35),29,23},
     {arm(-19),28,21.9},{arm(-9),28.1,21.1},{{-4,-1,0},29.9,20.4,5},
     {{2,-1,0},30,19.5,-9},{{7,-2,0},31,19,3},{{21,-4,-1},34,18.3},
     {{42,-4,-2},39,18},{{61,-2,-2},41.5,17.3},{{76,-.7,-1},41.7,16},
     {{85,-.7,-.8},41,15.5},{{92,-1.7,-.8},40.3,13.1},{{97,-3,-1.9},36.8,9.4},{{103,-4,-3.8},31,4.6},{{107,-5,-5.1},20,1}};
   for(auto &k:palm){
     double u=ease(99,46,k.c.x);
     k.width*=1+(.196*hook+.124*strong)*u;
     k.height*=1+(.244*hook+.149*strong)*u;
     double base=ease(5,89,k.c.x);
     k.width*=1-fan*(.34+.27*base);
     k.height*=1-fan*(.18+.46*base);
   }
   const double len[5][3]={{42,24,12},{46,27,13},{44,24,12},{34,19,10},{36,30,15}};
   const V root[5]={{94,-29,.4},{99,-9,.5},{96,10,-1},{89,27,-2.6},{25,-22,-7}};
   std::vector<Knot> tubes[5];
   // Separate proximal, middle and distal flexion. Motion rolls out from
   // the base of the index, leaving the other fingers loosely coupled.
   for(int f=0;f<=4;++f){
     auto &list=tubes[f];
     bool thumb=f==4;
     double rad=(f==3?7.69:f==4?11.68:9.09)*(1+.106*strong+(thumb?-.086:.085)*hook);
     rad=adapt(rad,6.22-.12*f,spread);
     rad=adapt(rad,2.84,fan);
     double stress=(1-open)*.39+b*.88+(1-free)*.15;
     double release=ease(257.21+.19*f,259.27+.28*f,t);
     double fold=(f==0?.218+.25*stress-.13*free+(.095*hook-.091)*reach:
             .553+.074*f+.174*b-.317*release+.221*reach+.030*cycle
                +.148*hook+.074*strong-.058*resonance);
     // A deeper curl keeps the other three fingertips tucked
     // clear of the shared centre plane as the index reaches out.
     if(!thumb&&f>0&&left)fold+=.213*ease(260.2,265.09,t);
     double stretch=thumb?.788+.247*op:1+.193*hook-.037*strong;
     // The radial edge is the last one to fold into the thumb.
     int order=thumb?0:f+1;
     double ray=(order-2)*.5;
     V from=mix(root[f],{89-10*ray*ray,ray*(33-19*fan)-1.,-.9},spread);
     double yaw;
     double length=thumb?81:len[f][0]+len[f][1]+len[f][2];
     stretch=adapt(stretch,(64-10*abs(ray))/length,spread);
     stretch=adapt(stretch,(129-38*ray*ray+14*ray)/length,fan);
     if(f==0)yaw=-.095+.036*b+.066*reach;
     else if(thumb)yaw=-1.275+.114*op+.070*stress-.04*reach+.046*wag;
     else yaw=(f-1.5)*(.073+.094*(release-reach)+.081*(1-release)*hook)+.019*wag;
     list.push_back({from+V{-17,0,-2.4},rad*.92,rad*.94});
     list.push_back({from+V{-7,0,-.24},rad*1.01,rad*1.07});
     list.push_back({from,rad*1.045,rad*1.118,2});
     V last;
     for(int j=0;j<3;++j){
       double flex=fold*(j==0?.57:j==1?1.67:2.18);
       if(f==0)flex+=j==0?-.082:j==1?.015:.075;
       if(thumb){
         flex=(j==0?.083:j==1?-.298:-.242)+.147*stress+.039*cycle+.059*op;
         yaw+=j==0?0:j==1?.447+.137*op:.241;
       }
       double ripple=.086*sin(1.95*t+.5*j-.8*ray+(left?0:1.32));
       yaw=adapt(yaw,ray*(.5+.24*fan)+.045*fan+.068*b+.086*fan*j,spread);
       flex=adapt(flex,.132+b*.12+.021*j+form.swim*ripple*(j+1),spread);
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
       auto target=tip(t,left);
       double x=W-std::abs(target.x-centre.x)*scale;
       // The pads yield by a millimetre against the shared contact plane.
       // The depth tiles terminate exactly at that plane.
       x+=unit*scale*ease(meetTime-.03,meetTime+.19,t)*1.27;
       double y=H*.5+(target.y-centre.y)*scale;
       anch=V{x-r*unit*scale,y,0}-rotate(from)*(unit*scale);
     }
   }
   if(webbing>.0001){
     // Ribbed membranes are meshed between the flexing rays, including
     // their distal joints. The rim recedes independently along each
     // ray to expose the digits. No cross-fades or doubled outlines.
     auto section=[&](int i,double p){
       const auto &ray=tubes[i?i-1:4];
       double x=2+15.*p;
       int k=int(x);
       return mix(ray[k].c,ray[k+1].c,x-k);
     };
     for(int n=0;n<4;n++){
       constexpr int nx=32,ny=25;
       Vertex prev[nx+1];
       for(int y=0;y<=ny;y++){
         Vertex last{},corner{};
         for(int x=0;x<=nx;x++){
           double u=x/double(nx),r=y/double(ny);
           double bow=sin(piMeeting*u);
           double v=webbing*r*(.995-.18*bow*(1-.59*fan));
           V p=mix(section(n,v), section(n+1,v),u);
           double pleat=cos(u*10*piMeeting);
           p.z+=bow*(.57+1.6*beat-2*r)+v*pleat*.86;
           double light=109+47*pleat+49*v+13*sin(14*v+u+2*n)-17*bow+40*(y==ny)+47*ease(.86,1,sin(9*v+1.3*n+u));
           Vertex q{loc(p),light};
           if(x&&y){triangle(corner,last,q);triangle(corner,prev[x],q);}
           if(y)corner=prev[x];
           prev[x]=last=q;
         }
       }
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
     for(auto &k:thenar){
       k.c=mix(k.c,V{84,-9,0},spread);
       k.height*=1-.86*spread;k.width*=1-.86*spread;
     }
     loft(thenar,web);
   }
   loft(palm,dorsum);
   if(form.cloth>0){
     std::vector<Knot> linen={
       {arm(-136),53,46},{arm(-99),50,41},{arm(-76),44,37,-46},
       {arm(-71),45,38,19},{arm(-63),39.5,33,-35},{arm(-49),36.7,30.2},
       {arm(-45.2),37.2,30.5,-54},{arm(-42),36.9,30.4,22},
       {arm(-28),36.6,29.9,19},{arm(-25),36,29.3,-44},
       {arm(-22),36.1,29.4,29},{arm(-21),33.9,27.4,-57},
       {arm(-20.6),23.5,20.9,-120}};
     for(auto &ring:linen) ring.c=arm(ring.c.x-115*(1-form.cloth));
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
     v+=salt(x*283+y*733)*21-8;
     v-=ease(248,38,v)*(42*ease(.47,.91,incise)+25*ease(.71,.96,cross)-15);
     double amber=std::clamp(v*(255.-v)*.000061,0.,1.);
     auto byte=[&](double v){return unsigned(std::clamp(v,0.,255.)*weight*.25+.5);};
     double wet=form.swim;
     double r=20+.916*v+31*amber,g=12+.873*v+5*amber,b=10+.794*v-4*amber;
     r+=wet*(.855*v-31*amber-r);
     g+=wet*(21+.91*v+10*amber-g);
     b+=wet*(34+.813*v+18*amber-b);
     *dst++=(byte(255)<<24)|(byte(r)<<16)|(byte(g)<<8)|byte(b);
   }
   cairo_surface_mark_dirty(plate);
 }
 void paint(cairo_t*c,double when,bool onLeft,double alpha){
   if(alpha<.001)return;
   t=when;left=onLeft;tile.assign(W*H,{-1.e5,0});
   sculpt();finish();
   cairo_save(c);cairo_translate(c,centre.x,centre.y);
   cairo_scale(c,(left?1.:-1.)*2/scale,2./scale);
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
 hand.paint(c,t,false,ease(248.89,251.11,t));
 cairo_restore(c);
}
}
