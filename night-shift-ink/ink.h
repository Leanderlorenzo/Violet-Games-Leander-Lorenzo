// Rasterize ink plates and pigments together. The high byte of albedo
// identifies the visible 3D surface for edge detection after occlusion.
#define PEN 0x10101d
#define WHITE 0xffefd2
#define COAL 0x232437
#define EMBER 0xf82e21
static U plate;
static float haze;static int skylinePass;
static float lampWarm,signalRed;
static int shadowPass;
static inline float grain(U i){return (hash(i)&65535)/65535.f;}
// Cache lattice coefficients only. All interpolation, light response,
// wetness and perspective are evaluated at the actual surface hit.
static float coeff[257*257];
static void prepareNoise(void){
 if(coeff[0]>0)return;
 for(int j=0;j<=256;j++)for(int i=0;i<=256;i++)
  coeff[j*257+i]=grain(1016+i+(1016+j)*8191);
}
static inline float wash(float x,float y){
 x+=1024;y+=1024;
 int i=x,j=y;float a=sm(x-i),b=sm(y-j);
 if((U)(i-1016)<256&&(U)(j-1016)<256){
  const float *c=coeff+(i-1016)+(j-1016)*257;
  return mix(mix(*c,c[1],a),mix(c[257],c[258],a),b);
 }
 U h=i+8191*j;
 return mix(mix(grain(h),grain(h+1),a),mix(grain(h+8191),grain(h+8192),a),b);
}
static inline Vec castpoint(Vec v){
 return Q(v.x+.55f*v.y,.003f,v.z+.73f*v.y);
}
static inline Vertex paint(Vec v,U c){
 Screen s=project(v);
 return (Vertex){s.x,s.y,8192+s.h*2048,R(c),G(c),B(c)};
}
static inline Vertex vertex(Vec v,Vec n,U c){
 if(shadowPass)return paint(castpoint(v),0);
 if(c&LIT)return paint(v,c);
 float incidence=-.47f*n.x+.791f*n.y+.37f*n.z;
 float sky=sat(.19f+incidence*1.02f);
 float broad=ease(incidence,.18f,.261f),edge=ease(incidence,.617f,.663f);
 float lit=.292f+.176f*sky+.176f*broad+.201f*edge;
 float ao=.731f+.269f*sat(v.y*3);
 float rim=sat(.4f-vd(n,Q(.5657f,.6f,.5657f)))*sat(.43f+n.y-.49f*n.x);
 float r=R(c),g=G(c),b=B(c);
 float added=0,warm=0;
 if(who>=0){
  lit+=!who?.232f:.054f;
  lit+=.114f*skinBounce;
  added=rim*(!who?68:45);
  warm=lampWarm*sat(.4f+n.y*.6f+n.x*.46f);
  if(who>0&&skinBounce>.3f)lit+=.15f;
 }
 float hot=flashRed*92+signalRed*warm*66;
 float shade=lit*ao;
 U color=rgb(r*(shade*.967f+.58f*warm)+edge*6+added+hot,
  g*(shade+.371f*warm)+edge*6+added*.98f+hot*.19f,
  b*(shade*1.131f+.169f*warm)+(1-sky)*13+added*.89f+7+hot*.09f);
 if(haze>0)color=blend(color,paper.air,haze);
 return paint(v,color);
}
static void tri(Vertex a,Vertex b,Vertex c){
 float u=b.x-a.x,v=b.y-a.y,s=c.x-a.x,t=c.y-a.y,d=u*t-v*s;
 if(absf(d)<.019f)return;
 int l=max(0,min(a.x,min(b.x,c.x))),r=min(sampleW,max(a.x,max(b.x,c.x))+1);
 int top=max(0,min(a.y,min(b.y,c.y))),bot=min(sampleH,max(a.y,max(b.y,c.y))+1);
 if(l>=r||top>=bot)return;
 float ax=t/d,ay=-s/d,bx=-v/d,by=u/d;
 int solid=!shadowPass&&a.r==b.r&&a.g==b.g&&a.b==b.b&&a.r==c.r&&a.g==c.g&&a.b==c.b;
 U surface=solid?rgb(a.r,a.g,a.b):0;
 for(int y=top;y<bot;y++){
  float p=(l+.5f-a.x)*ax+(y+.5f-a.y)*ay,q=(l+.5f-a.x)*bx+(y+.5f-a.y)*by;
  int k=y*sampleW+l;
  for(int x=l;x<r;x++,k++,p+=ax,q+=bx){
   if(p<-.0001f||q<-.0001f||p+q>1.0001f)continue;
   if(shadowPass){
    if(dep[k]==8192){
     frame[k]=blend(frame[k],paper.shade,.79f);
     dep[k]=8194;
    }
    continue;
   }
   float f=1-p-q,h=a.z*f+b.z*p+c.z*q;
   int wall=occluded&&dep[k]>8490&&dep[k]==surfaceDepth[k];
   if(!skylinePass&&h<7620&&dep[k]>=8192)continue;
   if(h<=dep[k]&&!(!who&&wall))continue;
   dep[k]=(int)clamp(h,-32000,32600);
   albedo[k]=plate;
   if(who>0&&who==selected){
    if(x<selL)selL=x;
    if(x>selR)selR=x;
    if(y<selT)selT=y;
    if(y>selB)selB=y;
   }
   U color=solid?surface:rgb(a.r*f+b.r*p+c.r*q,a.g*f+b.g*p+c.g*q,a.b*f+b.b*p+c.b*q);
   frame[k]=(wall&&h<surfaceDepth[k])?blend(color,0x989bc9,.22f):color;
  }
 }
}
static void panel(Vec a,Vec b,Vec c,Vec d,U color){
 Vec n=norm(cross(vs(b,a),vs(d,a)));
 if(vd(n,Q(.56f,.6f,.56f))<0)n=vm(n,-1);
 Vertex e=vertex(a,n,color),f=vertex(b,n,color),g=vertex(c,n,color),h=vertex(d,n,color);
 tri(e,f,g);tri(e,g,h);
}
static void crate3(Vec p,Vec a,Vec b,Vec c,U col){
 Vec view=Q(.566f,.6f,.566f);
 if(vd(view,a)<0)a=vm(a,-1);
 if(vd(view,b)<0)b=vm(b,-1);
 if(vd(view,c)<0)c=vm(c,-1);
 Vec q=va(p,vm(va(a,va(b,c)),.5f));
 Vec l=vs(q,a),m=vs(q,b),r=vs(q,c);
 panel(q,l,vs(l,b),m,col);panel(q,l,vs(l,c),r,col);panel(q,m,vs(m,c),r,col);
}
static void slab(Vec p,float w,float h,float d,U c){crate3(p,Q(w,0,0),Q(0,h,0),Q(0,0,d),c);}
static Vec local(float x,float y,float z){return va(base,va(vm(AX,x),va(vm(AY,y),vm(AZ,z))));}
static void cube(float x,float y,float z,float w,float h,float d,U c){crate3(local(x,y,z),vm(AX,w),vm(AY,h),vm(AZ,d),c);}
static Vec Y={0,1,0},X={1,0,0},Z={0,0,1};
