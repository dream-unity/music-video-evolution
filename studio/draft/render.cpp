#include "story.hpp"
#include "succession.hpp"
#include "botany.hpp"
#include "menagerie.hpp"
#include "squall.hpp"
#include "salt.hpp"
#include "wisdom.h"
#include "lens.h"
#include "print.hpp"
#include "light.hpp"
#include "fronts.hpp"
#include "passage.hpp"
#include "trace.hpp"
#include "relics.hpp"
#include "lineage.hpp"
#include "meeting.hpp"
#include "inheritance.hpp"
using namespace tide;
// The three circles belong to the original print. The atmosphere pass
// already contains a reduced copy. Re-register the printer's finer ink
// once, at output resolution, and replace only that lost information.
// The difference is applied before any particles, silhouettes or studies,
// so it cannot darken a moving edge or trail behind the hands.
namespace imprint {
struct Plate {
 static constexpr int diameter=312;
 static constexpr int width=(diameter*lens::width+W-1)/W;
 static constexpr int height=(diameter*lens::height+H-1)/H;
 static constexpr int left=(lens::width-width)/2;
 static constexpr int top=(197-diameter/2)*lens::height/H;
 float difference[height][width]{};
 Plate(){
   const auto &source=engraving::print();
   auto *sheet=cairo_image_surface_create(CAIRO_FORMAT_RGB24,width,height);
   auto *cr=cairo_create(sheet);
   cairo_translate(cr,-left,-top);
   cairo_scale(cr,double(lens::width)/source.w,double(lens::height)*684/(source.h*H));
   cairo_set_source_surface(cr,source.original,0,0);
   cairo_pattern_set_filter(cairo_get_source(cr),CAIRO_FILTER_BEST);
   cairo_paint(cr);cairo_destroy(cr);cairo_surface_flush(sheet);
   const auto col=lens::mapAxis<W,lens::width>();
   const auto row=lens::mapAxis<H,lens::height>();
   for(int y=0;y<height;y++){
     auto *p=(unsigned*)(cairo_image_surface_get_data(sheet)+y*cairo_image_surface_get_stride(sheet));
     for(int x=0;x<width;x++){
       int i=left+x,j=top+y;
       float u=(i+.5f)*W/lens::width,v=(j+.5f)*H/lens::height;
       // Stop before animated water and drifting clouds outside the rim.
       float mask=E(155,145,hypot(u-720,v-197));
       if(mask<=0)continue;
       float reduced=0;
       for(int m=0;m<4;m++)for(int n=0;n<4;n++)
         reduced+=col[i].w[m]*row[j].w[n]*base.p[row[j].i[n]*W+col[i].i[m]];
       float full=((p[x]>>8)&255)+.46f*source.sample(u*source.w/W-.5f,v*source.h/684.f-.5f);
       difference[y][x]=(full-reduced)*mask;
     }
   }
   cairo_surface_destroy(sheet);
 }
 void restore(cairo_surface_t *frame,const Grade &k) const {
   cairo_surface_flush(frame);
   for(int y=0;y<height;y++){
     auto *p=(unsigned*)(cairo_image_surface_get_data(frame)+(top+y)*cairo_image_surface_get_stride(frame))+left;
     float density=1-.68f*k.ash*E(392,169,(top+y+.5f)*H/lens::height);
     for(int x=0;x<width;x++){
       unsigned q=p[x];float d=difference[y][x]*density;
       p[x]=rgb(((q>>16)&255)+d,((q>>8)&255)+d,(q&255)+d);
     }
   }
   cairo_surface_mark_dirty(frame);
 }
};
}
cairo_surface_t* compose(cairo_t*c,double t){
 Grade k(t);cairo_save(c);cairo_set_line_cap(c,CAIRO_LINE_CAP_ROUND);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);
 atmosphere(c,k);fronts::cloud(c,k);
 auto output=lens::develop(cairo_get_target(c));
 cairo_restore(c);
 auto view=lens::at(t);
 engraving::project(output,k,view);
 engraving::summit(output,t);
 static const imprint::Plate plate;
 plate.restore(output,k);
 c=cairo_create(output);
 cairo_scale(c,lens::width/1440.,lens::height/536.);
 cairo_set_line_cap(c,CAIRO_LINE_CAP_ROUND);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);
 skyart(c,k);
 tides(c,k);
 banks(c,k);sails(c,k);
 seal(c,k);refraction(c,t);trace::whorl(c,t);trace::descent(c,t);passage::river(c,t);passage::recovery(c,t);
 lineage::draw(c,t);
 brine::draw(c,t);inheritance::draw(c,t);
 plants::distance(c,t);succession::distance(c,t);trace::seam(c,t,1);
 fauna::draw(c,t);menagerie::draw(c,t);relics::village(c,t);
 basebank(c,k);trace::seam(c,t,-1);rail(c,k);relics::draw(c,t);plants::draw(c,t);succession::draw(c,t);botany::draw(c,t);meteor(c,k);flight::draw(c,t);rain(c,k);
 pre(c,k);trace::path(c,t);
 flood(c,k);squall(c,t);
 wisdom::draw(c,t);meeting::draw(c,t);
 post(c,k);
 if(cairo_status(c)!=CAIRO_STATUS_SUCCESS)abort();
 cairo_destroy(c);cairo_surface_flush(output);light::finish(output,k,view);
 engraving::open(output,t);return output;
}
int main(int ac,char**av){
 if(ac<3)return 2;
 setup();auto*im=cairo_image_surface_create(CAIRO_FORMAT_RGB24,W,H);auto*c=cairo_create(im);
 if(!strcmp(av[1],"--poster"))return engraving::poster(av[2]);
 bool sing=!strcmp(av[1],"-s");int first=sing?2:atoi(av[1]),last=sing?ac:atoi(av[2]);
 for(int i=first;i<last;i++){
  double t=sing?atof(av[i]):i/30.;
  auto output=compose(c,t);cairo_surface_flush(im);if(cairo_status(c)!=CAIRO_STATUS_SUCCESS){fprintf(stderr,"render error t=%.3f\n",t);return 1;}
  if(sing){char f[78];sprintf(f,"review/%03d.png",i-2);cairo_surface_write_to_png(output,f);}
  else if(fwrite(cairo_image_surface_get_data(output),lens::width*lens::height*4,1,stdout)!=1)return 1;
 }
 cairo_destroy(c);cairo_surface_destroy(im);
}
