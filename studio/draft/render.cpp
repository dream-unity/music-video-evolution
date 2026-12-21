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
cairo_surface_t* compose(cairo_t*c,double t){
 Grade k(t);cairo_save(c);cairo_set_line_cap(c,CAIRO_LINE_CAP_ROUND);cairo_set_line_join(c,CAIRO_LINE_JOIN_ROUND);
 atmosphere(c,k);fronts::cloud(c,k);
 auto output=lens::develop(cairo_get_target(c));
 cairo_restore(c);
 auto view=lens::at(t);
 engraving::project(output,k,view);
 engraving::summit(output,t);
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
