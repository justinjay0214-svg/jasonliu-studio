#include <cmath>
#include <algorithm>
#include <cstdio>
using namespace std;
float clip(float y){return min(1.f,max(0.f,y));}
float smooth(float y){y=clip(y);return y*y*(3-2*y);}
float sq(float y){return y*y;}
float fold(float y){return abs(2*(.5f*y-floorf(.5f*y)) - 1.f);}
struct V {
 float b,g,r;
 V operator*(float a)const{return {b*a,g*a,r*a};}
 V operator*(V s)const{return {b*s.b,g*s.g,r*s.r};}
 V operator+(V s)const{return {b+s.b,g+s.g,r+s.r};}
 V operator-(V s)const{return {b-s.b,g-s.g,r-s.r};}
 float l()const{return .110f*b+.620f*g+.270f*r;}
};
V mix(V a,V b,float v){return a+(b-a)*v;}
const int ofs[]={0,98304,122880,129024,130560,130944,131040};
inline V fetch(const V*atlas,int id,float u,float v,int lod){
 int w=192>>lod,h=512>>lod;
 float x=u*(w-1.003f),y=v*(h-1.003f);
 int ix=int(x),iy=int(y);
 float x1=x-ix,y1=y-iy;
 const V*src=atlas+id*ofs[6]+ofs[lod]+iy*w+ix;
 return mix(mix(src[0],src[1],x1),mix(src[w],src[w+1],x1),y1);
}
inline V light(const V*atlas,int id,float u,float v,float scale){
 float L=clamp(log2f(max(1.f,scale)),0.f,4.999f);
 int i=int(L);
 return mix(fetch(atlas,id,u,v,i),fetch(atlas,id,u,v,i+1),L-i);
}
struct Pos{float d,x,y,z,i,j,k;};
inline V project(const V* a,const Pos &w,float focal,float &block,float &glaze,float &world,float &wt){
 float x=w.x,y=w.y,z=w.z,du=1,rev=1;
 float m=sqrtf(sq(w.i)+sq(w.j));
 float nx=w.i/(.0001f+m),ny=w.j/(.0001f+m);
 float h=x*nx+y*ny, across=x*ny-y*nx;
 if(ny>0.f){nx=-nx;ny=-ny;across=-across;h=-h;}
 float plane=h*.3951f+nx*23+ny*7.5f;
 block=sinf(plane*1.855f+.714f);
 float clr=sinf(plane*3.377f+1.51f);
 float alt=cosf(plane*.3421f+.715f);
 float co=.5f+.5f*sinf(plane*2.31f);
 float vertical=1.f/((54.f+19*alt)*.94f);
 float span=1.f/(30.f+9*clr);
 int id=1+int(46.9999f*(plane*2.314f-floorf(plane*2.314f)));
 if(id==32||id==45||id==47)id=26;
 if(id>=33)vertical*=1.48f;
 if(id>=33)span*=1.26f;
 if(id==20||id==21||id==19||id==1||id==3)vertical*=.71f;
 float u=fold(across*span+.5f*block+.12f),v=fold(1-z*vertical+.82f*alt);
 wt=(sq(x+466.53f)+sq(y-1569.64f)<sq(49.f)&&z>=52 && z<421.3f);
 if(wt){
  u=clip(.5f+(.965f*(x+466.53f)+.265f*(y-1569.64f))/(80-.053f*z));
  v=fold(1.f+(420.f-z)/183.f);
  if(z<237)u=1.f-u;
  vertical=1.f/183.f;span=1.f/68.f;
  id=0;block=.3f;clr=-.49f;
 }
 float scale=(w.d/focal)*(.69f*256*span+.34f*512*vertical);
 V c=light(a,id,u,v,scale*.735f);
 float lum=c.l();
 float hi=clamp((z-30.f)*.0055f,0.f,1.f);
 float sky=powf(max(.0f,.5f+.5f*(nx*.625f-ny*.745f)),5);
 float streak=(.5f+.5f*cosf((x*.15f-y*.092f)+.227f*sinf(.21f*z)+.41f*block));
 float floorGroup=.77f+.24f*sinf(z*.155f+plane)+.08f*cosf(z*.63f+block);
 float floorlevel=(.88f+.15f*sin(z*.033f));
 glaze=(.35f+.6f*hi)*(.52f+.28f*streak+.2f*clr)*(.14f+.77f*sky);
 world=.5f+.5f*sinf(.12f*x-.03f*y);
 float cool=.39f+.43f*clr;
 if(wt){cool=.84f;glaze=.88f*glaze+.4f;}
 V glass=V{.043f,.025f,.009f}*(glaze+.09f)+V{.012f,.015f,.023f}*(1.f-sky);
 V clean=mix(c,V{lum,lum,lum},.32f+.33f*cool);
 V chrome=mix(V{.73f,.876f,1.161f},V{1.31f,1.08f,.91f},cool);
 float spall=(1.f+.079f*sinf(1.611f*z))*floorGroup*floorlevel;
 V shade=clean*chrome*(1.07f+.22f*block)*spall;
 if(wt){
  shade=clean*V{1.16f,1.00f,.806f}*(.94f+.13f*sinf(z*.108f));
  if(z>414)shade=V{.52f,.52f,.48f};
 }
 return glass+shade;
}
extern "C" void walls10(const V* a, const Pos* q,const V* src,V*out,float* conf,int count,float focal, int mode,float strength){
 for(int i=0;i<count;i++){
  const Pos w=q[i];
  if(w.k!=1||w.d<255||w.z<2.f||w.z>425)continue;
  V s=src[i];float x=w.x,y=w.y,z=w.z;
  float area=smooth((w.d-255)/165)*smooth((w.z-2.f)/7.5f);
  float street=1.f-smooth((w.z-5.f)/30.f);
  float depth=smooth((w.d-850)/1920.f);
  float side=smooth((w.i*w.i+w.j*w.j-.17f)*1.5f);
  float block,glaze,world,wt;
  V t=project(a,w,focal,block,glaze,world,wt);
  V tint={.047f,.022f,.017f};
  V traffic={.005f,.026f,.101f};
  V scatter=V{.089f,.069f,.048f}*depth;
  V backdrop=tint+scatter+V{.019f,.014f,.011f}*block;
  float Y=s.l();
  float light=smooth((Y-.112f)/.35f);
  float amt=(.82f+.063f*block);
  float spec=(1.f-smooth((w.d-1900.f)/2300.f));
  float gain=(1.03f+.17f*block)*spec+.21f;
  float ambient=clamp(.31f+glaze+.2f*world,0.f,1.f);
  V tmp=backdrop+t*gain;
  if(wt)tmp=t*1.23f+V{.053f,.026f,.011f};
  if(mode==2){
   V baseline=s*V{.80f,.79f,.84f}+V{.017f,.009f,.009f}*(1-Y);
   tmp=baseline*(.16f+.045f*block)+tmp*.99f;
   tmp=tmp+V{.008f,.018f,.037f}*street;
   tmp=tmp+traffic*(.27f+.25f*block)*street;
   float sw=.5f+.5f*cosf((x*.13f-y*.064f)+.19f*cosf(z*.56f)+.45f*block);
   float lightzone=.7f+.32f*cosf(z*.221f+world*6.f);
   float pearl=(.2f+1.15f*sw)*lightzone;
   float lit=smooth((Y-.17f)/.48f);
   tmp=tmp+mix(V{.075f,.246f,.505f},V{.415f,.342f,.252f},powf(world,3.f))*((.52f+.24f*block)*lit*pearl);
   float p=sqrtf(sq(x+466.f)+sq(y-1569.f));
   if(wt)tmp=tmp+V{.09f,.08f,.04f}*lit;
   if(w.d<1130 && w.z<29 && y>0)amt*=.73f;
   if(w.z>80)tmp=tmp+V{.013f,.013f,.02f}*powf(glaze,3.f);
   tmp=tmp+V{.008f,.012f,.017f}*(1.f-depth)*(1.f-ambient);
   if(wt)tmp=tmp+V{.064f,.054f,.018f}*smooth((z-395.f)/14);
   if(z<60)amt*=.89f;
   if(wt)amt=.925f;
   if(!wt)tmp=tmp*clamp(.90f+.23f*block+.161f*glaze+.095f*world,.62f,1.09f);
   if(w.d<720 && y<60)amt*=.09f;
   if(w.d<1170 && y>100.f && w.z<32 && x<-320)amt*=.67f;
   if(w.d>2900)amt*=.68f;
   amt*=.51f+.49f*side;
  }else if(mode==0){
   tmp=V{.109f,.064f,.047f}+V{.032f,.046f,.084f}*(glaze+.28f)+t*.83f+scatter;
   amt=.63f*(.51f+.49f*side);
  }else if(mode==1){
   float corona=smooth((x+550.f)/450.f);
   V back=V{.080f,.055f,.089f}+V{.026f,.075f,.153f}*glaze+V{.037f,.064f,.088f}*depth;
   tmp=back+t*V{.39f,.52f,.70f}+V{.022f,.037f,.062f}*corona;
   amt=.54f*(.55f+.45f*side);
   if(s.r>.5f)amt*=1-.92f*smooth((s.r-.50f)/.39f);
  }else if(mode==3){
   tmp=V{.10f,.06f,.06f}+V{.062f,.03f,.071f}*glaze+t*.92f+scatter;
   amt=.62f*(.51f+.49f*side);
  }else if(mode==4){
   tmp=s*(.84f+.075f*block)+V{.067f,.041f,.027f}*glaze+t*.24f;
   amt=.46f*side;
  }
  float v=area*strength*amt;
  conf[i]=v;
  out[i]=(tmp-s)*v;
 }
}
