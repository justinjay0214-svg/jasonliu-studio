#include <algorithm>
#include <cstdint>
#include <cmath>
using namespace std;
const int W=1920,H=1080;
using S=uint16_t;
struct V{
 float b,g,r;
 V operator+(V y)const{return {b+y.b,g+y.g,r+y.r};}
 V operator-(V y)const{return {b-y.b,g-y.g,r-y.r};}
 V operator*(float x)const{return {b*x,g*x,r*x};}
};
V col(const S* p){return {float(p[0]),float(p[1]),float(p[2])};}
V tap(const S*p,float x,float y){
 int ix=int(x),iy=int(y);
 const S*t=p+3*(iy*W+ix);
 float u=x-ix,v=y-iy;
 return (col(t)*(1-u)+col(t+3)*u)*(1-v)+(col(t+W*3)*(1-u)+col(t+W*3+3)*u)*v;
}
float sat(float a){return clamp(a,0.f,1.f);}
float lum(V c){return .101f*c.b+.64f*c.g+.259f*c.r;}
float dot(const float*u,const float*x){return u[0]*x[0]+u[1]*x[1]+u[2]*x[2]+u[3];}
extern "C" void stabilize(const float*mat,const float* cameras,const S**seq,S*img,const unsigned char*mask,int n,float blend){
 const float gain[7]={.34f,.61f,.94f,0,.94f,.61f,.34f};
 for(int j=2;j<H-2;j++)for(int i=2;i<W-2;i++){
  int ix=j*W+i;const float*row=mat+7*ix;
  if(row[6]!=1||row[0]<347||row[3]<2.8f||row[3]>420)continue;
  if(mask && mask[(j/2)*960+i/2]!=0)continue;
  S*q=img+3*ix;V c=col(q);
  const float*xyz=row+1;
  float wt=1.f;V change{0,0,0};
  for(int k=0;k<7;k++){
   if(k==3)continue;
   auto v=cameras+k*12;
   float z=dot(v+8,xyz);
   float x=dot(v,xyz)/z-.5f,y=dot(v+4,xyz)/z-.5f;
   if(x<1||x>=W-2||y<1||y>=H-2||z<2.f)continue;
   V dif=tap(seq[k],x,y)-c;
   float gap=abs(lum(dif))*(1.f/65535.f);
   float kappa=sat((gap-.16f)*3.6f);
   float amount=gain[k]*(1.f-kappa*kappa);
   change=change+dif*amount;
   wt+=amount;
  }
  V v=c+change*(blend/wt);
  q[0]=uint16_t(v.b+.5f);q[1]=uint16_t(v.g+.5f);q[2]=uint16_t(v.r+.5f);
 }
}
