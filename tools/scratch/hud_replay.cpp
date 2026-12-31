// Replays "hud-edges #" log lines: hud_replay LOG... (oldest first). Reports old vs new placement.
#include "native/hud_anchor.h"
#include <cstdio>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
using namespace skate3::native_scene;
int main(int c, char** v) {
  std::vector<HudBounds> f; std::vector<int> old; std::string ts, first;
  long frames=0, changed=0, draws=0, wide=0, shown=0; std::map<std::string,int> diff;
  auto flush=[&]{ if(f.empty())return; ++frames; auto a=AssignHudAnchors(f); int n=0; std::string d;
    std::map<std::pair<int,int>,HudBounds> span; 
    for(size_t i=0;i<f.size();++i){ ++draws; char b[160];
      if(int(a[i])!=old[i]){++n; snprintf(b,160,"%d->%d (%.0f,%.0f)-(%.0f,%.0f)",old[i],int(a[i]),f[i].x0,f[i].y0,f[i].x1,f[i].y1); if(n<=6)d+=std::string("\n    ")+b; snprintf(b,160,"%d->%d",old[i],int(a[i])); diff[b]++;}
      bool full=f[i].x1-f[i].x0>=1152&&f[i].y1-f[i].y0>=648;
      if(!full&&((int(a[i])==-1&&f[i].x1>700)||(int(a[i])==1&&f[i].x0<580))){ if(wide++<40) printf("REACH %s anchor=%d (%.0f,%.0f)-(%.0f,%.0f)\n",ts.c_str(),int(a[i]),f[i].x0,f[i].y0,f[i].x1,f[i].y1);} }
    if(n){++changed; if(shown++<40) printf("CHANGED %s n=%d/%zu%s\n",ts.c_str(),n,f.size(),d.c_str());}
    f.clear(); old.clear(); };
  for(int i=1;i<c;++i){ std::ifstream in(v[i]); std::string l; int last=1<<30;
    while(std::getline(in,l)){ auto p=l.find("hud-edges #"); if(p==std::string::npos)continue; int id,an; float x0,y0,x1,y1;
      if(sscanf(l.c_str()+p,"hud-edges #%d anchor=%d bbox=(%f,%f)-(%f,%f)",&id,&an,&x0,&y0,&x1,&y1)!=6)continue;
      if(id<=last)flush(); last=id; ts=l.substr(0,25); f.push_back({x0,y0,x1,y1,true}); old.push_back(an);} }
  flush(); printf("frames=%ld changed=%ld draws=%ld reach=%ld\n",frames,changed,draws,wide); for(auto&d:diff)printf("%s: %d\n",d.first.c_str(),d.second);
}
