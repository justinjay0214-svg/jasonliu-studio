#include <algorithm>
#include <cmath>
#include <stdint.h>
using namespace std;
float clamp1(float t){return clamp(t,0.f,1.f);}
float ss(float t){t=clamp1(t);return t*t*(3.f-2.f*t);}
float sq(float x){return x*x;}
extern "C" void release10(uint16_t* img,int n){
 bool day=n>=720&&n<1260, late=n>=1530, turn=n>=1260&&n<1463;
 bool track=(n>=405&&n<495)||(n>=540&&n<720)||(n>=1080&&n<1125);
 float fade=1-ss((n-1888.f)/31.f);
 const float m=1.f/65535.f;
 for(int y=0;y<1080;y++){
  float v=(y-522.f)/580.f,top=ss(.45f-v);
  for(int x=0;x<1920;x++){
   uint16_t* p=img+3*(y*1920+x);
   float u=(x-960.f)/1040.f;
   float b=p[0]*m,g=p[1]*m,r=p[2]*m;
   float a=.22f*r+.676f*g+.104f*b;
   float ch=max({b,r,g})-min({b,r,g});
   float warm=ss((r-b+.022f)*5.64f),cool=ss((b-r+.016f)*5.43f);
   float shade=ss(a*10)*(1-ss((a-.09f)*3.25f));
   float mid=4*a*(1-a), middle=(a-.417f);
   float whites=ss((a-.61f)/.335f);
   float edge=ss((u*u+v*v-.058f)*.706f);
   float roll=mid*middle*(late?.071f:turn?.092f:.084f);
   float desat=(day?.937f:late?.968f:turn?.952f:.965f)-.082f*whites-.042f*ss((ch-.36f)*3);
   float c=a+roll+.0065f*mid-.009f*whites;
   float air=late?0.f:day?.013f:.009f;
   float t=mid*warm*(1.f-whites);
   float l=late?shade*.0065f:shade*.009f;
   float deep=ss((.225f-a)*7)*shade;
   float cast=t*(late?.021f:.020f);
   float eye=(1.f-(late?.042f:.061f)*edge-.017f*top*cool)*fade+(1.f-fade);
   float bc=(b-a)*desat-.32f*cast+air*shade;
   float gc=(g-a)*desat+l+cast*.37f+mid*.008f;
   float rc=(r-a)*desat+cast-.58f*l-.80f*air*shade;
   if(late){
    gc-=.004f*shade;
    bc+=.007f*shade-.029f*warm*mid;
    rc+=.013f*warm*mid;
    c-=deep*.0115f;
   }else if(turn){
    bc+=mid*.024f*(1-warm);
    gc+=mid*.009f*warm;
   }
   // Keep the red car in gamut under full sun. A soft, colour-preserving top shoulder.
   float peak=c+max({rc,gc,bc});
   float shoulder=max(0.f,peak-.914f);
   c-=.48f*shoulder*shoulder/(shoulder+.083f);
   p[0]=uint16_t(clamp1((c+bc)*eye)*65535+.5f);p[1]=uint16_t(clamp1((c+gc)*eye)*65535+.5f);p[2]=uint16_t(clamp1((c+rc)*eye)*65535+.5f);
  }
 }
}
