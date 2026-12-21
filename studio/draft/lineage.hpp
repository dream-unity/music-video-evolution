#pragma once
#include "world.hpp"

// A brief evolutionary time-lapse in the inner seal.
// The relief is cut from the studio's original copperplate. Only the
// profile, neck and mantle enter the design. Light rakes across its ridges
// as stone, flame and then moonlight appear on the shore.
namespace lineage {
using namespace tide;
constexpr int side=568;
struct Cameo {
 static constexpr int w=300,h=302;
 struct Facet {float nx,ny,nz,opacity; unsigned ink;};
 vector<Facet> facet;
 cairo_surface_t* plate=cairo_image_surface_create(CAIRO_FORMAT_ARGB32,w,h);

 void cut(cairo_surface_t* atlas,int id){
   int pitch=cairo_image_surface_get_stride(atlas)/4;
   auto src=(uint32_t*)cairo_image_surface_get_data(atlas)+627*(id%2)+627*pitch*(id/2)+318;
   // The contour turns at the chin. It then follows the underside of
   // the cheek down the cloak, excluding the outstretched upper arm.
   const Pt contour[][6]={
     {{335,149},{366,172},{403,180},{383,190},{389,242},{386,302}},
     {{339,147},{369,168},{419,176},{390,201},{382,235},{383,302}},
     {{326,135},{344,149},{326,165},{351,199},{354,246},{338,302}},
     {{341,145},{359,158},{406,170},{382,182},{380,235},{389,302}}
   };
   facet.resize(w*h);
   vector<float> relief(w*h),tmp(w*h);
   for(int j=0;j<h;j++){
     int n=0;
     while(n<4 && j>contour[id][n+1].y)n++;
     Pt p=contour[id][n],q=contour[id][n+1];
     float left=j<p.y?318:ler(p.x,q.x,(j-p.y)/(q.y-p.y));
     for(int i=0;i<w;i++){
       unsigned color=src[j*pitch+i];int a=color>>24;
       float m=E(left-3,left+4,i+318)*E(300,211,j)*E(617,572,i+318);
       int k=j*w+i;
       float strength=(a/255.f)*m;
       relief[k]=strength;
       facet[k].ink=color;
       facet[k].opacity=m;
     }
   }
   for(int n:{5,9,12}){
     for(int j=0;j<h;j++)for(int i=0;i<w;i++){
       float v=0;
       for(int r=-n;r<=n;r++)v+=relief[j*w+clamp(i+r,0,w-1)];
       tmp[j*w+i]=v/(n*2+1);
     }
     for(int j=0;j<h;j++)for(int i=0;i<w;i++){
       float v=0;
       for(int r=-n;r<=n;r++)v+=tmp[clamp(j+r,0,h-1)*w+i];
       relief[j*w+i]=v/(n*2+1);
     }
   }
   // A rounded lip surrounds each island of ink. The fine hatching is
   // shallower, so it catches light without flattening the skin tones.
   for(int k=0;k<w*h;k++)relief[k]=23*relief[k]+((facet[k].ink>>8)&255)*.0031f;
   for(int j=1;j<h-1;j++)for(int i=1;i<w-1;i++){
     int k=j*w+i;
     float u=.5f*(relief[k-1]-relief[k+1]),v=.5f*(relief[k-w]-relief[k+w]);
     float z=1.f/sqrtf(1+u*u+v*v);
     facet[k].nx=u*z;facet[k].ny=v*z;facet[k].nz=z;
   }
 }
 void light(float strength,float altitude,float flame,float tilt){
   cairo_surface_flush(plate);
   auto* dst=(uint32_t*)cairo_image_surface_get_data(plate);
   float lx=-.82f*cosf(altitude),ly=-.82f*sinf(altitude);
   for(int k=0;k<w*h;k++){
     const Facet& f=facet[k];
     auto col=f.ink;
     if(!((col>>24)&&f.opacity>0)){dst[k]=0;continue;}
     float nd=f.nx*lx+f.ny*ly+f.nz*.57f;
     float glint=sq(sq(sq(max(.0f,nd))));
     float spec=(.77f+.23f*tilt)*glint*89;
     float shade=.85f+.49f*nd+flame*.11f;
     int a=clamp(int((col>>24)*strength*f.opacity+.5f),0,255);
     auto ch=[&](int shift,float extra,float golden){
       float v=((col>>shift)&255)*shade+(spec*golden+extra)*((col>>24)/255.f);
       return clamp(int(v*strength*f.opacity+.5f),0,a);
     };
     dst[k]=(unsigned(a)<<24)|(ch(16,5+flame*24,1)<<16)|(ch(8,2+flame*8,.82f)<<8)|ch(0,3-flame*7,.48f);
   }
   cairo_surface_mark_dirty(plate);
 }
};
struct Studies {
 Cameo study[4];
 Studies(){
   auto* atlas=loadPNG("echo/lineage.png");
   if(cairo_image_surface_get_width(atlas)!=1254 || cairo_image_surface_get_height(atlas)!=1254)abort();
   for(int n=0;n<4;n++)study[n].cut(atlas,n);
   cairo_surface_destroy(atlas);
 }
};
// A single engraved profile advances through four stages. The eye stays
// registered as a line of reflected firelight travels over the brow,
// jaw and shoulders. Sampling the two cuts at the same point prevents
// separate figures or doubled silhouettes anywhere in the sequence.
struct Sequence {
 int from,to;
 float phase,opacity;
 explicit Sequence(double t){
   opacity=B(t,212.43,213.09,218.11,218.88);
   constexpr double turn[]={213.72,215.03,216.34};
   constexpr double duration=.79;
   from=to=0;phase=0;
   for(int i=0;i<3;i++){
     if(t<turn[i])break;
     to=i+1;
     if(t<turn[i]+duration){
       phase=(t-turn[i])/duration;
       break;
     }
     from=to;
   }
 }
};
struct Impression {
 static constexpr int width=320,height=320;
 static constexpr int eyeX=78,eyeY=118;
 cairo_surface_t* plate=cairo_image_surface_create(CAIRO_FORMAT_ARGB32,width,height);
 // The wave follows the grain rather than a straight or rectangular wipe.
 float delay[width*height];
 Impression(){
   for(int y=0;y<height;y++)for(int x=0;x<width;x++){
     float u=x-eyeX,v=y-eyeY,r=std::hypot(u,v);
     float grain=sn(u*.083f+v*.21f)*2.7+sn(u*.26f+v*.092f)*1.7+R(93*y+x)*3;
     delay[y*width+x]=std::clamp((r+grain)/310.f,0.f,.87f);
   }
 }
 void expose(Studies& art,const Sequence& s,float light,float lamp){
   // These landmarks are measured on the four original plates.
   constexpr int eye[][2]={{73,116},{77,117},{64,102},{77,101}};
   for(int id=s.from;id<=s.to;id++)art.study[id].light(1,light,lamp,1);
   auto sample=[&](int id,int x,int y){
      int i=x-eyeX+eye[id][0],j=y-eyeY+eye[id][1];
      if(i<0||j<0||i>=Cameo::w||j>=Cameo::h)return 0u;
      auto* src=(uint32_t*)cairo_image_surface_get_data(art.study[id].plate);
      return src[j*Cameo::w+i];
   };
   cairo_surface_flush(plate);
   auto* dst=(uint32_t*)cairo_image_surface_get_data(plate);
   for(int y=0;y<height;y++)for(int x=0;x<width;x++){
     int k=y*width+x;
     unsigned a=sample(s.from,x,y);
     if(s.from==s.to){dst[k]=a;continue;}
     float f=E(0,.13f,s.phase-delay[k]);
     unsigned b=sample(s.to,x,y);
     float glint=f*(1-f)*4;
     auto mix=[&](int shift){return ler((a>>shift)&255,(b>>shift)&255,f);};
     auto c=[&](int shift,float gain){
       return unsigned(ler(mix(shift),mix(24)*gain,glint*.70f)+.5f);
     };
     dst[k]=(unsigned(mix(24)+.5f)<<24)|(c(16,1)<<16)|(c(8,.79)<<8)|c(0,.38);
   }
   cairo_surface_mark_dirty(plate);
 }
};
inline void profiles(cairo_t*c,double t,float water,float sun,float sunY){
 Sequence s(t);
 if(s.opacity<=0)return;
 static Studies art;
 static Impression impression;
 float lamp=B(t,207.75,209.18,212.41,221.6)*(.83+.11*sn(4.1*t)+.052*sn(9.2*t));
 float x=38,y=-28;
 float light=clamp(atan2f(y+7-sunY,abs(x-sun)),-.73f,1.01f);
 impression.expose(art,s,light,lamp);
 cairo_save(c);
 cairo_rectangle(c,-145,-145,290,145+water);cairo_clip(c);
 haze(c,x-21,y-8,133,112,0xffe5aa,.81*s.opacity);
 cairo_translate(c,x,y);
 cairo_scale(c,-.80,.80);
 cairo_set_source_surface(c,impression.plate,-Impression::eyeX,-Impression::eyeY);
 cairo_pattern_set_filter(cairo_get_source(c),CAIRO_FILTER_BILINEAR);
 cairo_paint_with_alpha(c,s.opacity);
 cairo_restore(c);
}
// Half of the surface is reflected sky. Refraction and wave normals
// sample the actual rock relief above each fragment of water.
inline void pool(cairo_surface_t* tile,float t,float water,float sun,float sunY,float flame){
 cairo_surface_flush(tile);
 int stride=cairo_image_surface_get_stride(tile)/4;
 auto* data=(uint32_t*)cairo_image_surface_get_data(tile);
 float level=side/2+2*water;
 int horizon=clamp(int(level),2,side-1);
 float cross[side],light[side];
 for(int i=0;i<side;i++){
   float x=(i-side*.5f)*.5f;
   cross[i]=2.7f*sn(.049f*x-1.5f*t)+2.f*sn(.12f*x+1.8f*t)+1.18f*sn(.21f*x-2.95f*t);
   light[i]=gs((x-sun+cross[i]*.73f)*.047f);
 }
 float glimmer=.61f+.39f*flame;
 for(int j=horizon;j<side;j++){
   float depth=(j+1-level)*.5f,u=depth/(side*.5f-level*.5f),flat=E(0,6,depth);
   float row=15.7f*logf(1+depth*.22f);
   float pull=sn(2.81f*row-3.6f*t)+.62f*sn(row*4.1f-4.2f*t)+.31f*sn(row*8.3f+4.1f*t);
   float current=sn(row*.71f-2.54f*t)*.28f;
   float shade=.34f+.39f*E(0,.55f,u)+.15f*E(9,0,depth);
   float near=E(0,2.4,depth),lit=E(112,22,water-sunY);
   for(int i=0;i<side;i++){
     float ridge=sn(row+cross[i]*.22f+current-2.42f*t);
     float tilt=flat*(.44f*pull+.68f*ridge+.125f*cross[i]);
     float dx=flat*(cross[i]*(.36f+u)+pull*1.82f);
     float dy=depth*1.88f+tilt*(3+19*u);
     float px=clamp(i+2*dx,0.f,side-1.001f), py=clamp(level-1-2*dy,0.f,horizon-1.001f);
     int x=int(px),y=int(py);
     float fx=px-x,fy=py-y;
     auto* patch=data+y*stride+x;
     auto channel=[&](int shift){
       return ler(ler(patch[0]>>shift&255,patch[1]>>shift&255,fx),
                  ler(patch[stride]>>shift&255,patch[stride+1]>>shift&255,fx),fy);
     };
     float gleam=(16+62*glimmer)*light[i]*(.53f+.48f*lit);
     float hi=(E(.43f,1.31f,tilt)+.24f*E(.65f,.95f,ridge))*gleam;
     float glint=3.6f+16*tilt+hi+gleam*(.26f+1.05f*(1-near));
     float k=1-shade-.19f*tilt;
     data[j*stride+i]=rgb(channel(16)*k+shade*61+glint*1.35f,
                            channel(8)*k+shade*76+glint,
                            channel(0)*k+shade*91+glint*.44f);
   }
 }
 cairo_surface_mark_dirty(tile);
}

// Water, fire and sun share a path. The light is first lost to the
// flood, comes back through the embers, then climbs between generations.
struct Sky {
 float t,water,sun,y,fire,dark;
 explicit Sky(float t):t(t){
   fire=B(t,207.05,209.18,212.43,218.88);
   dark=B(t,194.,195.62,198.76,202.7)+.87f*B(t,204.72,207.72,212.7,218.51)
        +.73f*B(t,230.7,235.,240.54,245.83);
   water=35-53*B(t,194.,196.82,197.61,201.72)+27*E(199.1,203.98,t)
          +22*E(216.56,219.7,t)-17*B(t,222.39,226.24,227.3,231.74)
          -24*E(232.86,240.04,t)+4*sn(t*.96f)+1.37f*sn(t*1.78f);
   sun=43*sn(.41f*t)*E(201.72,194.,t)+6*sn(.41f*t);
   y=water+28-76*B(t,198.76,201.72,202.5,205.62)-61*B(t,207.56,209.32,212.43,215.46)
      -175*E(215.,224.22,t)+27*B(t,224.8,226.4,227.2,232.65)+76*E(241.1,247.28,t);
   // The last glint registers with the point of contact on the horizon.
   float meeting=E(247.28,250.85,t);
   sun=ler(sun,0,meeting);y=ler(y,-1,meeting);
 }
 void sky(cairo_t*c)const{
   cairo_pattern_t*g=cairo_pattern_create_linear(0,-144,0,water);
   auto stop=[&](double f,int amber,int blue){
     auto ch=[&](int n){return ler((amber>>n)&255,(blue>>n)&255,dark)/255.;};
     cairo_pattern_add_color_stop_rgb(g,f,ch(16),ch(8),ch(0));
   };
   stop(0,0xb78750,0x132b40);stop(.32,0xf4d194,0x315069);
   stop(.77,0xffedc5,0x7d887e);stop(1,0xcf9152,0xd6aa6a);
   cairo_set_source(c,g);cairo_paint(c);cairo_pattern_destroy(g);
   for(int i=0;i<222;i++){
     float x=R(i+17)*140, y0=water-(water+142)*rem(rn(11*i+92)+.006f*t);
     float a=E(water,water-20,y0)*(.61f+.39f*sn(t*1.86f+1.37f*i));
     dab(c,x,y0,.28+rn(i*92+34)*.82,0xfff8de,(.38+.61*dark)*a);
   }
   const float r=10+8*fire+3*E(222.39,226.24,t);
   haze(c,sun,y,96,104,0xffbe56,.94);
   haze(c,sun,y,42,45,0xffffdd,.86);
   dab(c,sun,y,r,0xfff5c8,.91);
   float pulse=B(t,211.75,212.43,216.56,219.12);
   for(int i=0;i<9;i++){
     double a=rem(i*.112f+t*.071f+.15f*E(211.75,213.46,t)+.11f*E(215.,216.56,t));
     ring(c,sun,y,r+154*a,.5+.6*pulse,0xfff8d3,(.28+.49*pulse)*sin(a*M_PI));
   }
   // Fine banks in the haze give scale to the water behind the carvings.
   for(int j=0;j<3;j++){
     for(int i=-146;i<=146;i++){
       float f=sn(i*.038f+3*j)*8+sn(i*.063f+2*j)*4+sn(i*.30f+j)+R(i+j*112)*1.1f;
       float level=water-(14+f)*(1-.19f*j)-9*(2-j)-abs(i)*.118f;
       cairo_line_to(c,i,level);
     }
     cairo_line_to(c,146,water+1);cairo_line_to(c,-146,water+1);cairo_close_path(c);
     ink(c,j==1?0x9a5f30:0x3e4545,.16+.045*j);cairo_fill(c);
   }
   haze(c,sun,water-8,81,31,0xffdf93,.62);
 }
};
// The descent of the roots begins under the flooded surface. The same
// shape turns upward on "in wisdom like trees" and grows over the seal.
struct Branches {
 cairo_t*c;
 float t,origin,opacity;
 int sign;
 void grow(float x,float y,float angle,float reach,float thick,float birth,int key,int level) const {
   float age=t-birth;
   if(age<=0)return;
   float q=E(0,1.17f,age);
   float bend=R(57*key)*.44f+.087f*sn(t*1.22f+.026f*y+key);
   float a=angle+bend;
   float dx=q*reach*sinf(a),dy=sign*q*reach*cosf(a);
   auto path=[&](float off,int color,float width,float strength){
     cairo_move_to(c,x+off,y);
     cairo_curve_to(c,x+dx*.26f+off+bend*reach*.18f,y+dy*.44f,
                    x+dx*.65f+off,y+dy*.58f,x+dx+off,y+dy);
     ink(c,color,strength*opacity);cairo_set_line_width(c,width);cairo_stroke(c);
   };
   path(0,0x493015,thick+.55f,.74);
   path(-.13f*thick,0xf6c067,thick,.93);
   path(-.22f*thick,0xffffdf,thick*.36f,.96);
   x+=dx;y+=dy;
   if(level==0){
     float leaf=E(.6f,1.7f,age);
     if(leaf>0){
       float u=.68f+.32f*sn(1.61f*t+key);
       cairo_save(c);cairo_translate(c,x,y);
       cairo_rotate(c,.175*sn(t*1.22f+key)-a*sign);
       oval(c,0,sign*1.44,1.24f*leaf,2.8f*leaf,key%2?0xf9d578:0xaa6b30,opacity*u);
       seg(c,0,0,0,2.5f*sign,.58f,0xfff1c1,opacity*u);
       cairo_restore(c);
     }
   } else {
     for(int i:{-1,1}){
       float scale=.62f+.22f*rn(3*key+i);
       float dir=.79f*a+i*(.39f+.28f*rn(12*key+i));
       grow(x,y,dir,reach*scale,thick*.73f,birth+.85f+.16f*R(8*key+i),key*2+i,level-1);
     }
   }
   if(q<1)dab(c,x,y,1.37,0xfff6d8,opacity*.96f);
 }
 void draw()const{
   if(opacity<.001)return;
   for(int d:{-1,1})grow(0,origin,d*.72f,30,2.2,t<218?198.76f:228.98f,d+17,5);
   grow(0,origin,.06,33,2.8,t<218?198.32f:228.51f,51,5);
 }
};
inline void draw(cairo_t*c,double t){
 if(t<=194||t>=252.5)return;
 float fade=B(t,194,196.36,247.28,252.5);
 if(fade<.001f)return;
 static auto* tile=cairo_image_surface_create(CAIRO_FORMAT_RGB24,side,side);
 auto* p=cairo_create(tile);
 cairo_translate(p,side/2,side/2);cairo_scale(p,2,2);
 cairo_set_line_cap(p,CAIRO_LINE_CAP_ROUND);cairo_set_line_join(p,CAIRO_LINE_JOIN_ROUND);
 Sky s(t);
 s.sky(p);
 float stem=B(t,218.88,225.58,240.04,246.94);
 if(stem>.001f){
   float reach=E(218.88,228.94,t);
   for(int i=0;i<7;i++){
     float x=0,y=s.water;
     for(int j=1;j<=48;j++){
       float u=j*reach/48.f;
       float v=sin(u*M_PI);
       float x1=v*(R(17*i)*7+6*sn(.68f*t+u*12+i*1.89f));
       float y1=ler(s.water,-61,u);
       seg(p,x,y,x1,y1,i%2?.83f:1.41f,i%2?0xffedb2:0x915424,.76f*stem);
       x=x1;y=y1;
     }
   }
   Branches{p,float(t),-61,stem,-1}.draw();
 }
 profiles(p,t,s.water,s.sun,s.y);
 pool(tile,t,s.water,s.sun,s.y,s.fire);
 Branches{p,float(t),s.water,B(t,198.15,200.07,205.6,212.42),1}.draw();
 for(int i=0;i<31;i++){
    float q=rem(rn(i*7)+t*(.065f+.08f*rn(i*7+1)));
    float x=R(93*i+31)*109+6*sn(2*t+i*.17f),y=s.water+86*q;
    float w=3+rn(7*i+91)*19;
    seg(p,x-w,y,x+w,y,.49f+.43f*rn(17*i),0xfff4ce,.69f*sin(q*M_PI));
 }
 cairo_destroy(p);cairo_surface_flush(tile);
 cairo_save(c);cairo_translate(c,720,197);
 cairo_arc(c,0,0,138,0,tau);cairo_clip(c);
 cairo_scale(c,.5,.5);
 cairo_set_source_surface(c,tile,-side/2,-side/2);
 cairo_paint_with_alpha(c,fade);
 cairo_restore(c);
}
}
