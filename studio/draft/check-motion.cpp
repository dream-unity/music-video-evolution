#include "world.hpp"
#include "lens.h"
#include "meeting.hpp"
#include "lineage.hpp"
#include "print.hpp"
#include <stdexcept>

int main(){
 constexpr int n = 8300;
 constexpr int contactFrame = 267 * 30;
 static_assert(lens::width >= 1920 && lens::height >= 1080);
 static_assert(lens::width*45 == lens::height*121);
 double maxTravel=0,maxSeparation=0;
 int visible=0,stable[4]={};
 double lastStage=-1,previousOpacity=0;
 if(engraving::posterOpacity(0)!=1 || engraving::posterOpacity(1./30)>.95 ||
    engraving::posterOpacity(.5)>.25 || engraving::posterOpacity(1)!=0)
   throw std::runtime_error("Opening plate is delayed or misregistered");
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
      tide::Grade(105.84).moon<.99 || tide::Grade(143.15).impact<.98 ||
      tide::Grade(146.6).ash<.99 || tide::Grade(179).glacier<.99 ||
      tide::Grade(195.62).rain<.74 || tide::Grade(195.62).tide<.96 ||
      tide::Grade(205).rain>.01 || tide::Grade(271.77).finale<.99)
      throw std::runtime_error("Weather and lyric cues drifted");
 }
 printf("%d locked views, maximum finger travel %.3f px/frame, %d contact frames with %.4f px separation\n",n,maxTravel,n-contactFrame,maxSeparation);
}
