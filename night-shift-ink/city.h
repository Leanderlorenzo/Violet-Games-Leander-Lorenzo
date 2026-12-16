// The camera looks down the diagonal of the building. Keep the skyline
// fixed in world coordinates and draw remote geometry before the near deck.
static inline void object(int id){plate=(U)id<<24;}
static inline U salt(U n){return hash(n*5531u+3299u);}
static float cel(void){return (int)(clocktime*20)*.05f;}
static float fraction(float x){return x-__builtin_floorf(x);}
#include "structure.h"
static void distant(void){
 float horizon=H*.246f,moonX=.325f*W-cx*zoom*.008f,r=min(.083f*W,.06f*H),moonY=.111f*H;
 for(int y=0;y<H;y++){
  float v=sat(y/horizon);
  U sky=blend(paper.high,paper.low,v*v*.63f+v*.37f);
  if(level>1||y>horizon*1.48f){
   U c=blend(paper.high,paper.low,.38f*sat(y*1.f/H));
   for(int x=0;x<W;x++){
    int k=x+y*W;
    frame[k]=c;dep[k]=-16384;albedo[k]=0;
   }
   continue;
  }
  for(int x=0;x<W;x++){
   int k=y*W+x;float u=(x-moonX)/r,m=(y-moonY)/r,a=u*u+m*m;
   float wx=x*(764.f/H),wy=y*(764.f/H);
   float fog=wash(wx*.008f+cx*.018f+cel()*.158f,wy*.056f+15);
   float mist=wash(.026f*wx+cx*.047f+cel()*.475f,wy*.097f+13)*.32f+.68f*fog;
   float rad=61/(1+a*.672f);
   U c=plus(sky,rad+(mist-.5f)*21,rad*.79f,rad*.36f);
   c=blend(c,0xffedbb,ease(a,1.035f,.98f));
   c=blend(c,0x454866,(.125f*ease(mist,.32f,.64f)+.32f*ease(mist,.69f,.706f))*ease(v,.2f,.82f));
   frame[k]=c;dep[k]=-16384;albedo[k]=0;
  }
 }
 if(level>1)return;
 AX=X;AY=Y;AZ=Z;
 skylinePass=1;
 for(int row=0;row<3;row++){
  float z=-105+row*46,step=11-row*3;
  float width=(W*.5f/zoom)*(1-(z-cy)*convergence());
  int lo=(int)((cx-width)/step)-2,hi=(int)((cx+width)/step)+2;
  for(int i=lo;i<=hi;i++){
   U key=salt(i+205*row+571);
   float u=(i+.17f+.41f*grain(key+36))*step;
   float w=step*(.581f+.489f*grain(key));
   float y=(.06f+.94f*grain(key+1))*(row==0?16:row==1?13:7);
   if(row==2)y-=.81f;
   V pos=inverse(u,z+(grain(key+17)-.5f)*6,0);
   // The towers are fixed in world space even when they eclipse the moon.
   base=lift(pos,0);object(17+(row*8+(i&7)));
   U wall=blend(row==0?0x847797:row==1?0x525473:0x292e4a,0x23213a,.32f*grain(key+16));
   float bottom=-56;
   cube(0,(bottom+y)*.5f,0,w,y-bottom,w*.88f,LIT|wall);
   cube(.495f*w,y*.5f-11,0,.023f,y+22,w*.88f,LIT|tone(wall,.756f));
   cube(0,y+.15f,0,.82f*w,.41f,.71f*w,LIT|tone(wall,1.08f));
   cube(-w*.16f,y+.37f,.056f*w,w*.397f,.96f,w*.4f,LIT|tone(wall,.886f));
   if((key&3)==0){
    cube(.07f*w,y+1.58f,0,.094f,3.32f,.094f,LIT|wall);
    cube(.07f*w,y+3.23f,0,.22f,.181f,.22f,LIT|0xff6549);
   }
   float gap=row==0?1.68f:1.27f;
   for(int j=0;j<9;j++)for(int c=0;c<5;c++){
    U g=salt(key+17*j+c);
    if((g&7)>2)continue;
    U light=blend(wall,g%3?0xffcb7b:0xbbe4ff,.25f+.56f*grain(g+20));
    float f=(c-2)*w*.173f,b=y-.91f-j*gap;
    if(g&8)cube(f,b,w*.444f,w*.113f,.301f,.031f,LIT|light);
    else cube(w*.508f,b,f*.84f,.038f,.341f,w*.091f,LIT|light);
   }
  }
 }
 skylinePass=0;
}
// Screen-space rays intersect the 3D floor. Cell joints, rain pools,
// specular responses and ink skips use this intersection, never a decal.
static void environment(void){
 lampWarm=signalRed=0;
 prepareNoise();distant();
 if(level>=2)gallery();
 if(level<2){
  for(int y=0;y<H;y++){
   float fall=ease(y,H*.345f,H*.655f);
   for(int k=y*W;k<y*W+W;k++){
    dep[k]=-16000;
    if(fall>0)frame[k]=blend(frame[k],0x17192e,fall);
    if(fall>.83f)albedo[k]=0;
   }
  }
  if(W>H*.87f)lowerRoof();
 }
 facade();
 float iz=1/zoom,slope=convergence(),now=cel();
 for(int y=0;y<H;y++){
  float down=(y+.5f-H*.615f)*iz,m=1+down*slope;
  if(m<=.017f)continue;
  float v=cy+down/m;
  if(v<-.34f||v>sy(spanX,0,spanZ)+.34f)continue;
  float step=SQ*iz/m;
  V p=inverse(cx+(.5f-W*.5f)*iz/m,v,0);
  for(int x=0;x<W;x++,p.x+=step,p.z-=step){
   if(p.x<-.109f||p.x>spanX+.109f||p.z<-.109f||p.z>spanZ+.109f)continue;
   float u=p.x,z=p.z;
   int k=x+W*y;
   float a=level==1?.96f:level==3?1.52f:1.23f;
   float s=fraction((u+1.76f)*a),t=fraction((z+.49f)*a);
   float line=min(min(s,1-s),min(t,1-t));
   U id=salt((int)((u+1.76f)*a)+87*(int)((z+.49f)*a));
   float dry=wash(u*2.19f,z*1.97f),wet=wash(.881f*u+.091f*dry,z*.91f);
   float f=5*(grain(id)-.5f)+11*(dry-.5f)+17*(wet-.529f);
   float dist=sq(u-me.p.x)+sq(z-me.p.z);
   float fall=.65f+.35f/(1+.045f*dist);
   U c=plus(paper.paving,f,f*.94f,f);
   float radial=sat((line*5)*.8f);
   float shade=1-.07f*(1-radial);
   if(level)shade*=.761f;
   else shade*=.817f;
   c=tone(c,shade);
   if(!level||level==3){
    // Puddles spread along slab joints. Broken streaks of the far
    // windows and cold moonlight cross the surface at grazing angles.
    float along=u-z,deep=u+z;
    float film=wet*.83f+.31f*dry;
    if(film>.637f)film+=.06f*wash(6.54f*u,6.54f*z);
    float pool=ease(film+.035f*(1-radial),.733f,.755f);
    if(pool>.002f){
    float trace=wash(.659f*along,7.14f*deep+.36f*now);
    float bright=pool*(.313f+.21f*trace+.289f*ease(trace,.72f,.758f));
    c=blend(c,0x757b9c,bright);
    if(!level){
     float reach=fraction((along+.07f*trace)*2.42f);
     if(reach<.18f&&trace>.538f&&grain((U)((along+32)*2.42f))>.6f)
      c=blend(c,0xffbf77,pool*trace*.78f);
    }
    if(pool>.057f&&pool<.36f)c=blend(c,PEN,.42f);
    }
   }
   if(level==4&&u>1.27f&&u<7.89f&&z<6.08f&&z>1.52f)c=blend(c,0x883535,.79f);
   if((!level||level==2)&&absf(z-(level?12.04f:12.82f))<.04f&&fraction(u*1.11f)<.61f)c=blend(c,0xf1b463,.56f);
   if(line<.012f&&dry>.222f)c=blend(c,PEN,.42f);
   if(s<.057f&&t<.057f)c=blend(c,PEN,.63f);
   if((hash((U)(u*282+451)+9127u*(U)(z*282+361))&255)<2)c=blend(c,PEN,.77f);
   dep[k]=8192;frame[k]=tone(c,fall);albedo[k]=0;
  }
 }
 // Geometry in the playable building takes precedence over the skyline.
 for(int k=0;k<W*H;k++)if(dep[k]<8192){dep[k]=-4400;}else if(albedo[k]!=0)dep[k]=-4400;
}
