// R10. Supplemental reflected light on measured surfaces. Camera and car in meters.
// Draw a compact z-buffer at video res. The occlusion and reflection passes share depth.
#include <cmath>
#include <cstdint>
#include <algorithm>
#include <vector>
using namespace std;
using F=float;
struct V{F x,y,z;};
inline V operator+(V b,V a){return {b.x+a.x,b.y+a.y,b.z+a.z};}
inline V operator-(V b,V a){return {b.x-a.x,b.y-a.y,b.z-a.z};}
inline V operator*(V b,F f){return {b.x*f,b.y*f,b.z*f};}
inline F dot(V a,V b){return a.x*b.x+a.y*b.y+a.z*b.z;}
inline V unit(V a){return a*(1.f/sqrtf(1e-18f+dot(a,a)));}
inline F eval(F *m,V p){return p.x*m[0]+p.y*m[1]+p.z*m[2]+m[3];}
inline F sq(F a){return a*a;}
inline F bell(F a){return 1.f/sq(1.f+.59f*a*a);}
inline F sat(F a){return min(1.f,max(0.f,a));}
inline F ramp(F x,F a,F b){F t=sat((x-a)/(b-a));return t*t*(3-2*t);}
struct Point{V p,n;};
struct Face{Point f[3];F type;};
struct Sample{F z,type;V p,n;};
static const int W=1920,H=1080;
static const F T=243.1542f;
inline F bars(F y) {
  F dist=y+T,step=dist<0?(526.62f-T)/51.f:T/44.f;
  return dist-roundf(dist/step)*step;
}
inline void draw(Sample *buf,F *mat,Face *tris,int N,F k,F zoom){
 F x[3],y[3],d[3];
 for(int i=0;i<N;i++){
  auto &t=tris[i];
  int j;
  for(j=0;j<3;j++){
   V p=t.f[j].p;
   F dep=eval(mat+12,p);
   if(dep<.04f)break;
   d[j]=1.f/dep;
   x[j]=959.5f+960.f*zoom*eval(mat,p)*d[j];
   y[j]=539.5f-540.f*zoom*eval(mat+4,p)*d[j];
  }
  if(j<3)continue;
  int left=max(0,int(ceilf(min({x[0],x[1],x[2]})))),right=min(W-1,int(max({x[0],x[1],x[2]})));
  int top=max(0,int(ceilf(min({y[0],y[1],y[2]})))),bottom=min(H-1,int(max({y[0],y[1],y[2]})));
  if(left>right||top>bottom)continue;
  F dx1=x[1]-x[0],dx2=x[2]-x[0],dy1=y[1]-y[0],dy2=y[2]-y[0];
  F area=dx1*dy2-dx2*dy1;
  if(fabsf(area)<1e-7f)continue;
  F a=1.f/area;
  for(int r=top;r<=bottom;r++){
   Sample* q=buf+r*W;
   for(int c=left;c<=right;c++){
    F w1=((c-x[0])*dy2-(r-y[0])*dx2)*a;
    if(w1<0||w1>1)continue;
    F w2=((r-y[0])*dx1-(c-x[0])*dy1)*a;
    F w0=1.f-w1-w2; if(w2<0||w0<0)continue;
    w1*=d[1];w2*=d[2];w0*=d[0]; F dep=w0+w1+w2;
    auto &p=q[c];
    if(dep<=p.z)continue;
    p.z=dep; p.type=t.type+k*10.f;
    F f=1.f/dep;
    p.p=(t.f[0].p*w0+t.f[1].p*w1+t.f[2].p*w2)*f;
    p.n=(t.f[0].n*w0+t.f[1].n*w1+t.f[2].n*w2)*f;
   }
  }
 }
}
// Project into the grid of transverse beams, steel side trusses and local road.
// Soft footprints integrate across the shutter interval.
inline V coat(V n,V v,V p,F typ,F shade,bool wet,int k,V src){
 V r=n*(2.f*dot(n,v))-v;
 F fres=1.f-fabsf(dot(n,v));
 F sky=ramp(r.z,.015f,.29f);
 F dz=max(.085f,r.z),tt=(5.28f-p.z)/dz;
 F ty=p.y+tt*r.y,tx=p.x+tt*r.x;
 F roof=ramp(r.z,.085f,.28f)*ramp(tx,1.91f,2.63f)*ramp(tx,12.90f,12.16f);
 F dist=bars(ty);
 F soft=.39f+tt*(typ==2?.0135f:.018f);
 F girder=bell(dist/soft)*roof*ramp(abs(ty+T),8.f,13.f);
 F lamp=bell((tx-8.94f)/.78f)*girder;
 F side=(r.x>0?12.55f-p.x:p.x-2.23f)/max(abs(r.x),.06f);
 F sy=p.y+side*r.y,sz=p.z+side*r.z;
 F near=ramp(sz,.64f,1.52f)*ramp(sz,5.62f,4.96f)*(1.f-roof);
 F u=bars(sy),di=abs(abs(u)-abs(sz-3.05f)*1.44f);
 F mast=near*(bell(u/(.39f+side*.018f))+.6f*bell(di/(.4f+side*.013f)));
 F wall=bell((sz-1.07f)/(.087f+.016f*side))*(1.f-roof);
 F skyline=ramp(r.z,-.11f,-.01f)*ramp(r.z,.3f,.065f);
 F strip=bell((r.z-.061f)/.039f)*ramp(abs(r.x),.46f,.79f);
 F cast=shade;
 F daylight=wet?.55f:1.f;
 F wood=bell((tx-2.72f)/.9f)*sky;
 F metallic=(.39f+.61f*fres);
 F glint=bell((r.x-.76f)/.082f)*bell((r.z-.47f)/.115f)*ramp(r.y,.12f,.38f);
 V cold={1.f,.86f,.757f}, warm={.62f,.805f,1.f};
 V spec=cold*((sky*.078f+strip*.209f+skyline*.017f+.049f*wall)*(1.f-.71f*girder-.63f*mast));
 spec=spec+warm*((wood*.060f+glint*.39f+lamp*(wet?.266f:.137f)));
 F loss=(.163f*girder+.096f*mast);
 if(typ==2.f){
  // Laminated windows reflect the warm lights and blue sky over the transmitted cockpit.
  V skyMix=spec*.79f+cold*.022f;
  return (skyMix*(.52f+.56f*fres)-src*(.139f+loss*1.24f+cast*.11f))*ramp(src.y,1.14f,.44f);
 }
 if(typ==3.f){
  F shield=ramp(src.z,.87f,.34f);
  return (spec*1.39f-src*(.07f+loss))*shield;
 }
 if(typ==6.f){
  F enamel=.020f+.048f*sat(n.z+.16f)+.060f*sat(n.y);
  return cold*(enamel*ramp(src.z,.21f,.03f)*(.58f+.42f*sat(n.x+.55f)));
 }
 if(typ==4.f)return src*(-.044f);
 if(typ==5.f)return spec*.18f-src*(.04f+loss*.5f);
 V tint=k==0?V{-.035f,-.037f,-.009f}:V{.016f,.011f,.004f};
 F guard=ramp(src.y+src.z,.14f,.42f)*ramp(src.y,.92f,.6f);
 F hard=sat(.87f+fres*.36f);
 V refl=spec*((.38f+metallic*.69f)*(.63f+.37f*guard));
 V dim=src*(.046f+loss*hard+cast*(.046f+.035f*daylight));
 F key=.28f+.72f*sat(n.z);
 F license=1-ramp(abs(p.x-(k?10.21f:7.19f)),.44f,.30f)*ramp(abs(p.z-.426f),.18f,.075f);
 return (refl+((src-V{.373f,.37f,.376f})*.071f+tint)*guard*key-dim)*ramp(src.y,1.13f,.66f)*(.58f+.42f*license);
}
extern "C" void autorace(F *img,F *out,F *trans,Face* f,int nf,Face* p,int np,int wet,F zoom){
 std::vector<Sample> buffer(W*H);
 draw(buffer.data(),trans,f,nf,0,zoom);
 draw(buffer.data(),trans+16,p,np,1,zoom);
 V *eye=(V*)(trans+32),*loc=(V*)(trans+38);
 V *src=(V*)img;
 for(int i=0;i<W*H;i++){
  Sample &s=buffer[i];if(s.z<=0)continue;
  int k=s.type>=10.f;
  V v=unit(eye[k]-s.p),N=unit(s.n);
  V pt=loc[k]+s.p;
  F top=5.22f-pt.z;
  F shade=bell(bars(pt.y+.53f*top)/.66f)*ramp(fabsf(pt.y+T),9.f,13.f);
  V col=coat(N,v,pt,s.type-k*10.f,shade,wet,k,src[i]);
  // Licence panels occupy distinct recessed surfaces in the silver bumper.
  if(k && fabsf(s.p.y)>2.11f) {
    F inside=ramp(abs(s.p.x),.284f,.232f)*ramp(abs(s.p.z-(s.p.y>0?.395f:.505f)),.092f,.048f);
    col=col*(1.f-inside);
  }
  F *q=out+4*i;
  q[0]=col.x;q[1]=col.y;q[2]=col.z;q[3]=1.f;
 }
}
// Separate copper bridge from silver / red enamel. Preserve color in strong sidelight.
extern "C" void emulsion(V* pixel,F* soft,F* coverage,F mask,F am,int n){
 bool wet=n<495;
 F day=wet?0.f:1.f;
 for(int y=0;y<H;y++){
  F high=ramp(y,700.f,142.f);
  for(int x=0;x<W;x++){
   int i=y*W+x;
   V c=pixel[i];
   F veh=mask==0?0:coverage[i*4+3]*mask;
   F bright=.117f*c.x+.67f*c.y+.213f*c.z;
   F orange=ramp(c.z-c.x,.027f,.31f)*ramp(c.z-c.y,.38f,.15f);
   F steel=high*orange*(1.f-veh);
   F reds=ramp(c.z-max(c.x,c.y),.043f,.268f)*veh;
   F bounds=ramp(bright,.005f,.127f)*ramp(bright,1.f,.61f);
   F dim=ramp(bright,.04f,.36f)*ramp(bright,.87f,.46f);
   F env=bell((x-985)*.0018f)*bell((y-458)*.00345f);
   F beam=(wet?.085f:.034f)*env*ramp(soft[i],.17f,.67f)*ramp(bright,.97f,.733f)*(1.f-veh*.93f);
   F contrast=(bright-soft[i])*.216f;
   contrast/=1.f+sq(contrast/.033f);
   F grad=(bright-.421f)*.092f*bounds+contrast*sat(bright*9.f)*ramp(bright,.997f,.74f);
   F side=1.f-bell((x-941.f)*.00121f);
   F density=.122f*steel+.056f*high*(1.f-veh)+.087f*side*(1.f-.76f*veh);
   F cold=ramp(bright,.018f,.227f)*ramp(bright,.68f,.34f);
   V d=V{grad,grad,grad}-c*(density*bounds);
   d=d+V{.012f,.006f,-.004f}*(cold*(.63f+.44f*day)*(1.f-veh));
   d=d+V{.03f,.011f,-.032f}*(steel*bounds);
   d=d+V{-.044f,-.027f,-.012f}*(reds*bounds);
   d=d+V{.56f,.78f,1.f}*beam;
   // Film shoulder. Roll the new pass into existing flare rather than cutting glints.
   pixel[i]=c+d*am;
  }
 }
}
