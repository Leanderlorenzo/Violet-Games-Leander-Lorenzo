// Interpolate the material coordinates and direct light at the pixel centre.
// These marks belong to a point on the model, including when the fabric
// deforms or the animal turns. No screen-space pattern or texture lookup.
typedef struct {S p; float u,v,l;} Sample;
static Sample sample3(V p,float u,float t,float l){
 return (Sample){project(p),u,t,l};
}
enum {BASALT,PLATE,HEM,INNER};
static U shroud[16],scaleInk[16],stoneInk[16];
static U clothLow,clothMid,clothHigh,cutStone;
static void pigments(void){
 clothLow=pigment(0x6a3030,0x44151c,0x3f1614);
 clothMid=pigment(0xa24742,0x922619,0x86271c);
 clothHigh=pigment(0xbc5749,0xda6031,0xc74a28);
 cutStone=pigment(0xb69d82,0x752612,0x813214);
 for(int i=0;i<16;i++){
  float k=i<3?.11f:i<7?.34f:i<11?.67f:.95f;
  scaleInk[i]=tint(pigment(0x372c28,0x290d0c,0x260e09),pigment(0xd4b593,0xc14b25,0xc76321),k);
  stoneInk[i]=tint(pigment(0x63534b,0x42120a,0x431609),pigment(0xe5c298,0xab411f,0xb75927),k);
  shroud[i]=i<4?clothLow:i<10?clothMid:clothHigh;
 }
}
static inline U surface(int style,float u,float w,float light,float z){
 U c;
 if(style==BASALT){
  float slant=u+.11f*w+.08f*sine(w*2.1f+u);
  float vein=fract(slant*.84f);
  float chip=fract(w*1.2f+sine(u*1.9f)*.29f);
  c=stoneInk[(int)clamp(light*.117f,0,15)];
  if((vein<.018f&&chip<.67f)||(chip<.027f&&vein<.29f))c=tint(c,pen,.73f);
 }else if(style==PLATE){
  float s=fract(w+.021f*sine(u*5.f)+.011f*sine(u*8.14f+w*3));
  float crack=fract(u*.88f+.18f*w+.042f*sine(w*8.1f+u));
  float ridge=light+(s<.10f?-3:s<.32f?12:5);
  c=scaleInk[(int)clamp(ridge*.125f,0,15)];
  if(s<.024f||s>.989f)c=pen;
  else if(s<.042f||s>.966f||(crack<.033f&&(s<.19f||s>.71f)))c=tint(pen,c,.28f);
  else if(s<.094f&&light>53)c=tint(c,sandLit,.56f);
  else if((crack<.064f||crack>.97f)&&s>.64f&&crack>.96f)c=tint(c,pen,.43f);
 }else if(style==HEM){
  float crease=u+.18f*sine(4*w+u*1.77f)+.13f*w;
  float level=light+19*sine(crease*3.14f);
  c=level<25?clothLow:level>85?clothHigh:clothMid;
  float fold=fract(crease*.53f);
  if(fold<.019f&&w>.07f&&w<.74f+.19f*sine(u*7))c=tint(pen,c,.3f);
  if(w>.925f||u<.095f||u>7.905f)c=clothLow;
  if((w>.885f&&w<.897f)||(w>.942f&&w<.96f))c=tint(c,pen,.86f);
  return c;
 }else c=light<24?pen:light<40?scaleInk[2]:scaleInk[4];
 return haze(c,z);
}
static inline Sample invZ(Sample a){
 float f=1.f/a.p.z;
 return (Sample){{a.p.x,a.p.y,f},a.u*f,a.v*f,a.l*f};
}
static inline V values(Sample a){return v(a.u,a.v,a.l);}
static void skinTri(Sample t,Sample u,Sample w,int style){
 if(minf(t.p.z,minf(u.p.z,w.p.z))<.085f)return;
 if(t.p.y>u.p.y){Sample h=t;t=u;u=h;}if(u.p.y>w.p.y){Sample h=u;u=w;w=h;}if(t.p.y>u.p.y){Sample h=t;t=u;u=h;}
 int lo=maxf(0,fl(t.p.y+.5f)),hi=minf(H,fl(w.p.y+.5f));
 if(lo>=hi||maxf(t.p.x,maxf(u.p.x,w.p.x))<0||minf(t.p.x,minf(u.p.x,w.p.x))>W)return;
 t=invZ(t);u=invZ(u);w=invZ(w);
 S a=t.p,b=u.p,c=w.p;
 float abx=b.x-a.x,aby=b.y-a.y,acx=c.x-a.x,acy=c.y-a.y;
 float area=abx*acy-acx*aby;if(absf(area)<.0001f)return;
 float inv=1.f/area;
 float dx=((b.z-a.z)*acy-(c.z-a.z)*aby)*inv,dy=(abx*(c.z-a.z)-acx*(b.z-a.z))*inv;
 V base=values(t),ab=sub(values(u),base),ac=sub(values(w),base);
 V tx=mul(sub(mul(ab,acy),mul(ac,aby)),inv),ty=mul(sub(mul(ac,abx),mul(ab,acx)),inv);
 float l=acx/acy,m=abx/maxf(aby,.00001f),n=(c.x-b.x)/maxf(c.y-b.y,.00001f);
 for(int y=lo;y<hi;y++){
  float yy=y+.5f,s=a.x+l*(yy-a.y),q=yy<b.y?a.x+m*(yy-a.y):b.x+n*(yy-b.y);
  int start=maxf(0,fl(minf(s,q)+.5f)),end=minf(W,fl(maxf(s,q)+.5f));
  float z=a.z+dy*(yy-a.y)+dx*(start+.5f-a.x);
  V point=add(base,add(mul(ty,yy-a.y),mul(tx,start+.5f-a.x)));
  int k=y*W+start;
  for(int x=start;x<end;x++,k++,z+=dx,point=add(point,tx)){
   if(z*dep[k]<=1)continue;
   float d=1.f/z;
   pix[k]=surface(style,point.x*d,point.y*d,point.z*d,d);
   dep[k]=d;kind[k]=style==HEM?SHAWL:paint;
  }
 }
}
static void skin(Sample a,Sample b,Sample c,Sample d,int style){
 if(throwingShade){quad(a.p,b.p,c.p,d.p,pen);return;}
 skinTri(a,b,c,style);skinTri(c,d,a,style);
}
