#include "world.hpp"
#include "lens.h"
#include "meeting.hpp"
#include "lineage.hpp"
#include "print.hpp"
#include "orogeny.hpp"
#include "coastline.hpp"
#include "passage.hpp"
#include <stdexcept>

int main(){
 constexpr int n = 8300;
 constexpr int contactFrame = 267 * 30;
 static_assert(lens::width >= 1920 && lens::height >= 1080);
 static_assert(lens::width*45 == lens::height*121);
 // Check the pine engraving in the same coordinate system as its
 // 138-unit inner rim. Leave both the outer stroke and every channel
 // between consecutive years visible at output resolution.
 for(int j=0;j<960;j++){
   double a=tide::tau*j/960.;
   Pt prev{710,203};
   for(int i=1;i<=33;i++){
     Pt p=passage::grain(i,a);
     double gap=(p.x-prev.x)*cos(a)+(p.y-prev.y)*sin(a);
     if(gap<1.4 || hypot(p.x-720,p.y-197)>138.)
       throw std::runtime_error("Pine rings cross or are clipped by the seal");
     prev=p;
   }
 }
 double maxTravel=0,maxSeparation=0;
 int visible=0,stable[4]={};
 double lastStage=-1,previousOpacity=0;
 if(engraving::posterOpacity(0)!=1 || engraving::posterOpacity(1./30)>.95 ||
    engraving::posterOpacity(.5)>.25 || engraving::posterOpacity(1)!=0)
   throw std::runtime_error("Opening plate is delayed or misregistered");
 // Both inked bodies and their wing tips must clear the developing sky.
 // Points are in the 1440 x 536 engraving coordinates.
 for(Pt q: {Pt{946,136},Pt{967,127},Pt{986,115},
            Pt{999,98},Pt{1030,91},Pt{1059,73}}){
   if(tide::flightInk(q.x,q.y)<.96f)
     throw std::runtime_error("The print leaves a second pair of gulls");
 }
 if(tide::flightInk(1030,50)>0 || tide::flightInk(970,150)>0)
   throw std::runtime_error("Takeoff mask reaches clear sky");
 for(int i=0;i<n;i++){
   double t=i/30.;
   lineage::Sequence pose(t);
   if(!std::isfinite(pose.opacity)||std::abs(previousOpacity-pose.opacity)>.08)
     throw std::runtime_error("Discontinuity in the lineage fade");
   previousOpacity=pose.opacity;
   if(pose.opacity>0){
     double stage=pose.from+pose.phase;
     if(t<=212.43||t>=218.88||pose.from<0||pose.to>3||pose.to<pose.from||
        pose.to>pose.from+1||stage<lastStage||(lastStage>=0 && stage-lastStage>.05))
       throw std::runtime_error("Out of order or lingering profile");
     visible++;lastStage=stage;
     if(pose.from==pose.to && pose.opacity>.95)stable[pose.from]++;
   }
   auto mark=lens::at(t);
   if(mark.x!=720 || mark.y!=268 || mark.z!=1)
     throw std::runtime_error("The camera moved or the composition was cropped");
   auto left=meeting::tip(t,true),right=meeting::tip(t,false);
   for(bool side:{false,true}){
     auto now=meeting::tip(t,side),prev=meeting::tip((i-1)/30.,side);
     if(!std::isfinite(now.x)||!std::isfinite(now.y))
       throw std::runtime_error("Nonfinite fingertip");
     maxTravel=std::max(maxTravel,hypot(now.x-prev.x,now.y-prev.y));
     meeting::Form grip(t,side),before((i-1)/30.,side);
     double step=before.past-grip.past;
     if(!std::isfinite(step)||step<-.000001||step>.008)
       throw std::runtime_error("Hand evolution reversed or skipped a stage");
   }
   if(i<contactFrame){
     if(left.x>=right.x)throw std::runtime_error("Premature finger contact");
   }else{
     maxSeparation=std::max(maxSeparation,hypot(left.x-right.x,left.y-right.y));
     if(maxSeparation>.01 || hypot(left.x-720,left.y-196)>.01)
       throw std::runtime_error("Lost centre contact");
   }
 }
 if(visible>194||visible<190||*std::min_element(stable,stable+4)<12)
   throw std::runtime_error("Missing or extended evolutionary study");
 printf("Four successive profile studies across %d frames\n",visible);
 if(maxTravel>3.)throw std::runtime_error("Hand discontinuity");
 // Check both clocks as well as the actual projected pad meshes. The
 // mathematical targets alone cannot catch a gap caused by a bent digit.
 for(bool left:{true,false}){
   const double lag=left?0.:5.55;
   meeting::Form first(250.85,left),middle(left?259.27:264.1,left);
   meeting::Form strong(263.5+lag,left),end(269.16+lag,left);
   if(first.fan<.99||first.web<.99||first.pelt>.01||middle.web>.01||
      middle.hook<.89||middle.pelt<.89||strong.robust<.98||
      end.pelt>.01||end.robust>.01||end.opposition<.99)
     throw std::runtime_error("Incomplete fin, web, climbing or manual study");
   if(meeting::Form(267.,left).pelt>(left?.05:1.)||
      (!left&&meeting::Form(267.,left).pelt<.9))
     throw std::runtime_error("Lost the offset between the two anatomical clocks");
   meeting::Hand h;
   for(int frame=contactFrame-1;frame<n;frame++){
     h.t=frame/30.;h.left=left;
     h.tile.assign(h.W*h.H,{-1.e5,0});
     h.sculpt();
     const int edge=(h.H/2)*h.W+h.W-1;
     bool touches=h.tile[edge].z>-1000 && h.tile[edge-h.W].z>-1000;
     for(int y=0;y<h.H;y++)
       if(std::abs(y-h.H/2)>15&&h.tile[y*h.W+h.W-1].z>-1000)
         throw std::runtime_error("Another digit crossed the centre plane");
     if(touches!=(frame>=contactFrame))
       throw std::runtime_error("Fingertip mesh missed the contact plane");
   }
 }
 printf("Both evolving grips align on the same rendered contact plane\n");
 // Subtract two neutral plates to isolate opacity from the changing ink.
 // Test the rendered boundary, including the scan limits. A fixed x=840
 // formerly cut the moving dissolve mid-fade beneath the seal at 0:57.
 {
   tide::setupWaves();
   constexpr int w=tide::W,h=tide::H;
   std::vector<unsigned> dark(w*h),light(w*h);
   int worstStep=0,peak=0;
   for(float t:{54.f,56.f,57.f,57.4f,60.f,65.f,69.8f,71.5f,75.5f,78.f}){
     std::fill(dark.begin(),dark.end(),0xff404040u);
     std::fill(light.begin(),light.end(),0xffc0c0c0u);
     tide::pelagic(dark.data(),t);
     tide::pelagic(light.data(),t);
     auto opacity=[&](int i){return 128-int((light[i]>>8)&255)+int((dark[i]>>8)&255);};
     for(int y=230;y<h;y++)for(int x=600;x<1040;x++){
       int i=y*w+x,a=opacity(i);
       peak=std::max(peak,a);
       worstStep=std::max({worstStep,abs(a-opacity(i-1)),abs(a-opacity(i-w))});
     }
   }
   if(peak<100 || worstStep>12)throw std::runtime_error("Missing or clipped marine dissolve");
   printf("Marine dissolve: largest adjacent opacity step %d/128\n",worstStep);
 }
 // Each change in the weather is derived from song time. Check the
 // principal events out of sequence to guard against history dependence.
 {
   if(tide::Grade(24).rain<.95 || tide::Grade(43.9).tide<.85 ||
      tide::Grade(105.84).moon<.99 || tide::Grade(142.90).impact<.99 ||
      tide::Grade(142.76).impact>.001 || tide::Grade(143.15).impact>.68 ||
      tide::Grade(143.15).impact<.66 ||
      tide::Grade(146.6).ash<.99 || tide::Grade(179).glacier<.99 ||
      tide::Grade(195.62).rain<.74 || tide::Grade(195.62).tide<.96 ||
      tide::Grade(205).rain>.01 || tide::Grade(271.77).finale<.99)
      throw std::runtime_error("Weather and lyric cues drifted");
 }
 // On the locked tripod the old western range wears down, a younger
 // eastern crest overtakes it, and the last glaciation cuts the pass.
 {
   auto terrain=[](double sec){return massif::Cycle(tide::Grade(sec));};
   if(terrain(1).west-terrain(34.28).west<.62 ||
      terrain(65).east-terrain(34.28).east<.56 ||
      terrain(114).east<terrain(114).west ||
      terrain(143).cut-terrain(116).cut<.44 ||
      terrain(177).ice<.97 || terrain(197).wet<.8)
      throw std::runtime_error("Lost a major landform or runoff phase");
   double prev=0;
   for(int f=0;f<n;f++){
      auto cycle=terrain(f/30.);
      if(f>0 && std::abs(cycle.west-prev)>.005)
         throw std::runtime_error("Discontinuous crest");
      prev=cycle.west;
   }
   printf("Western erosion, eastern uplift, incision, ice and runoff verified\n");
 }
 printf("%d locked views, maximum finger travel %.3f px/frame, %d contact frames with %.4f px separation\n",n,maxTravel,n-contactFrame,maxSeparation);
}
