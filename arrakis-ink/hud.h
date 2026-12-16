static const U ivory=0xffe9cc,coal=0x201619;
static char textBuf[128];static int indexBuf;
static void put(const char*s){
 while(*s&&indexBuf<120)textBuf[indexBuf++]=*s++;
 textBuf[indexBuf]=0;
}
static void num(int val){
 if(val>9)num(val/10);
 textBuf[indexBuf++]='0'+val%10;textBuf[indexBuf]=0;
}
static char* format(const char*s,int n,const char*t){
 indexBuf=0;put(s);num(n);put(t);return textBuf;
}
#include "inscription.h"
static void wash(U c,float op){int a=256*sat(op);loop(i,W*H)page[i]=over(page[i],c,a);}
static int noHud,hover=-1,saveSize;
static int tapZone(float x,float y){
 if(mode==CONFIRM)return y>H*.205f&&y<H*.49f?1:2;
 if(mode!=PAUSE)return 0;
 if(y<H*.26f)return 1;
 if(y>H*.837f)return x<CX?7:6;
 if(y>H*.676f)return x<W*.333f?3:x<W*.667f?4:5;
 return 0;
}
static void menu(void){
 float u=wide?max(.48f,unit):W/654.f,small=bounded(wide?17*u:22*u,10,42);
 wash(blend(lead,0x170e0c,.53f),.74f);
 if(mode==CONFIRM){
  label(CX,H*.31f,55*u,5*u,"NEW HUNT?",1,1,1,ivory);
  label(CX,H*.415f,small,2*u,"START AGAIN AT 18 M",0,1,1,ivory);
  label(CX,H*.635f,small,2*u,"CANCEL",0,1,1,ivory);return;
 }
 label(CX,H*.146f,54*u,5*u,"RESUME",1,1,1,ivory);
 label(CX,H*.286f,small,1.5f*u,touch?"STEER LEFT OR RIGHT   /   UP TO SURGE":"A D   STEER      W S   SPEED",0,1,1,ivory);
 if(!wide){
  label(CX,H*.349f,small,1.5f*u,touch?"PULL DOWN TO DIVE":"HOLD SPACE TO DIVE",0,1,1,ivory);
  label(CX,H*.383f,small,1.5f*u,"RELEASE TO BREACH",0,1,.94f,ivory);
 }else label(CX,H*.359f,small,1.5f*u,touch?"PULL DOWN TO DIVE   /   RELEASE TO BREACH":"HOLD SPACE TO DIVE   /   RELEASE TO BREACH",0,1,1,ivory);
 if(!wide&&touch){
  label(CX,H*.435f,small,1.46f*u,"HUNT SMALLER WORMS",0,1,1,0xffc17c);
  label(CX,H*.476f,small,1.46f*u,"DIVE TO EVADE LARGER ONES",0,1,1,0xffc17c);
 }else if(!wide){
  label(CX,H*.435f,small,1.46f*u,"V  CHANGE VIEW     C  FRONT VIEW",0,1,1,0xffc17c);
  label(CX,H*.476f,small,1.46f*u,"H  HIDE HUD",0,1,1,0xffc17c);
 }else label(CX,H*.458f,small,1.5f*u,touch?"HUNT SMALLER WORMS   /   DIVE TO EVADE LARGER ONES":"V   CHANGE VIEW     C   FRONT VIEW     H   HIDE HUD",0,1,1,0xffc17c);
 if(!wide){
  label(CX,H*.54f,small*.94f,.75f*u,"36 M TRUCKS    68 M HARVESTERS",0,1,.94f,ivory);
  label(CX,H*.576f,small*.94f,.75f*u,"116 M HEAVIES",0,1,.94f,ivory);
 }else label(CX,H*.54f,small*.93f,.75f*u,"36 M TRUCKS   68 M HARVESTERS   116 M HEAVIES",0,1,.94f,ivory);
 indexBuf=0;num(total());put(" EATEN     ");num(largest);put(" BEST CHAIN     ");num((int)distRun);put(" M TRAVELLED");
 label(CX,H*(wide?.604f:.643f),small*.88f,1.49f*u,textBuf,0,1,.96f,ivory);
 label(W*.172f,H*.75f,small,1.7f*u,mute?"SOUND OFF":"SOUND ON",0,1,1,ivory);
 label(CX,H*.75f,small,1.7f*u,eye==2?"FRONT VIEW":eye?"FIRST PERSON":"CHASE VIEW",0,1,1,ivory);
 label(W*.825f,H*.75f,small,1.7f*u,reduced?"CALM CAMERA":"CAMERA SWAY",0,1,1,ivory);
 indexBuf=0;put(skyName[phaseOfDay]);put("   >");
 label(W*.277f,H*.91f,small,1.07f*u,textBuf,0,1,1,0xffcf94);
 label(W*.751f,H*.91f,small,2.0f*u,"NEW HUNT",0,1,1,0xffbc88);
}
// Measure the actual sky or land behind a label. Select warm bone or
// brown-black ink with hysteresis so lettering survives changes in elevation.
static float readings[8];static int bright[8];
static U ink(int n,float cx,float cy,float w){
 float l=0;
 loop(j,3)loop(i,13){
  int x=bounded(cx+w*(i/12.f-.5f),0,W-1),y=bounded(cy+unit*12*(j-1),0,H-1);
  U p=page[y*W+x];l+=.34f*((p>>16)&255)+.56f*((p>>8)&255)+.10f*(p&255);
 }
 readings[n]=mix(readings[n],l/39,readings[n]&&!webTurns?.72f:1);
 bright[n]=readings[n]>(webTurns?139:bright[n]?116:136);
 return bright[n]?coal:ivory;
}
static void metres(double v){
 if(v<1.e9){num((int)v);return;}
 int exponent=0;
 while(v>=10){exponent++;v*=.1;}
 num((int)v);put(".");num((int)(v*10)%10);put("E");num(exponent);
}
static void decimal(double v){
 if(v>=100000){metres(v);return;}
 int n=(int)(v*10+.5f);
 num(n/10);put(".");num(n%10);
}
static void bearing(V to,const char*what,int isWorm,float size){
 float a=angle(arc(to.x,to.z)-heading);
 indexBuf=0;if(a<-.066f)put(a<-.82f?"<<   ":"<   ");
 if(isWorm){metres(size);put(" M  ");}
 put(what);put("    ");num((int)len(to));put(" M");
 if(a>.066f)put(a>.82f?"   >>":"   >");
}
// Ray-shaded recessed metal dish and rounded moving cap. The same radius
// drives the input thresholds, including the pull-down detent.
static void thumbstick(void){
 if(!touch||mode!=PLAY||noHud||dying>0)return;
 float r=padRadius();
 float x=pressed?stickX:wide?W*.154f:CX;
 float y=pressed?stickY:wide?H*.767f:H*.837f;
 float alpha=pressed?.93f:.62f;
 float cx=x+.71f*r*padX,cy=y+.71f*r*padY;
 for(int j=max(0,y-r*1.21f);j<min(H,y+r*1.21f);j++)for(int i=max(0,x-r*1.21f);i<min(W,x+r*1.21f);i++){
  float dx=(i-x)/r,dy=(j-y)/r,d=root(dx*dx+dy*dy);
  float u=(i-cx)/(.356f*r),w=(j-cy)/(.356f*r),m=root(u*u+w*w);
  U c=page[j*W+i];
  float jitter=.019f*sn(11*dx+9*dy)+.012f*sn(24*dx-17*dy)+.00043f*flow[ix(i,j)];
  float t=d+jitter;
  c=blend(c,cream,.26f*alpha*ramp(1,.88f,t));
  if(t>.82f&&t<1.1f){
   float ring=ramp(.057f,.016f,absf(t-.941f));
   U edge=dy>.68f&&absf(dx)<.37f&&held?cream:atten>.45f?cream:lead;
   c=blend(c,edge,alpha*ring);
   if(held&&dy>.48f)c=blend(c,lead,alpha*ramp(.048f,.018f,absf(t-.846f))*charge);
  }
  m+=2*jitter;
  if(m<1.16f){
   U cap=blend(cream,0xabc8a2,ramp(.29f,.44f,u+.6f*w));
   c=blend(c,blend(cap,lead,ramp(.70f,.84f,m)),alpha*ramp(1.09f,.96f,m));
  }
  page[j*W+i]=c;
 }
}
#include "tracker.h"
static void ridingPrompts(float top,float u,float s,U c){
 Ride*r=&ride;
 float t=r->phase;
 int mount=r->mode==VAULT,toss=r->mode==FLUNG;
 float alpha=mount?ramp(.29f,.65f,t):toss?ramp(1.59f,.92f,t):1;
 float impulse=reduced?0:r->hit;
 const char*name=toss?"RIDER THROWN":"FREMEN RIDER";
 float line=max(14,34*u);
 label(CX,top-impulse*2*u,s*(1.14f+impulse*.1f),2.28f*u,name,0,1,alpha,c);
 if(!toss){
  float fade=mount?ramp(1.1f,jumpTime,t):1;
  const char*hint=webTurns?(r->effort>.16f?"STEER LEFT AND RIGHT":"DIVE TO SHAKE FREE"):
    r->effort>.16f?(touch?"ROCK LEFT AND RIGHT":"ALTERNATE A AND D"):
    touch?"PULL DOWN TO SHAKE FREE":"HOLD SPACE TO SHAKE FREE";
  label(CX,top+line,s*.91f,1.69f*u,hint,0,1,fade,c);
  // Twelve brush ticks wear away with the rider's remaining grip.
  float sep=12*u,y=top+line*1.95f;
  loop(i,12){
   float strain=sat((1-r->slip)*12-i);
   float h=(8+4*rand01(i+16)+strain*impulse*4)*u;
   float x=CX+(i-5.5f)*sep;
   stroke(x-.16f*h,y+h*.5f,h*.32f,-h,max(.81f,1.87f*u),c,fade*(.19f+.81f*strain),2843+13*i);
  }
 }
 thumbstick();
}
static void hud(void){
 float u=wide?unit:W/680.f;
 if(mode==COVER){
  float x=wide?.24f*W:CX;
  float y=wide?.14f*H:.127f*H;
  float tracking=(wide?.0094f:.0188f)*W;
  float px=W*(wide?min(.083f,.162f*H/W):min(.149f,.132f*H/W));
  label(x,y,px,tracking,"ARRAKIS",1,1,1,lead);
  float s=wide?max(10,min(H*.023f,W*.0127f)):min(.035f*W,.023f*H);
  label(x,y+min(.103f*H,px*1.06f),s,s*.184f,saveSize?"CONTINUE":touch?"TAP TO BEGIN":"PRESS SPACE TO BEGIN",0,1,.86f+.14f*sn(now*2.2f),lead);
  return;
 }
 if(mode==LOST){
  wash(blend(lead,0x170e0c,.53f),.67f);
  label(CX,H*.32f,67*u,7*u,"DEVOURED",1,1,1,ivory);
  indexBuf=0;metres(worms[slayer].size);put(" M SANDWORM     /     ");decimal(mass);put(" M AT THE END");
  label(CX,H*.432f,19*u,1.92f*u,textBuf,0,1,1,ivory);
  indexBuf=0;num(total());put(" EATEN     /     ");num((int)distRun);put(" M TRAVELLED");
  label(CX,H*.51f,17*u,1.6f*u,textBuf,0,1,.88f,ivory);
  label(CX,H*.714f,22*u,2.3f*u,touch?"TAP FOR A NEW HUNT":"SPACE   /   NEW HUNT",0,1,1,ivory);return;
 }
 if(webTurns&&mode==CONFIRM){
  wash(blend(lead,0x170e0c,.53f),.68f);
  label(CX,H*.45f,61*u,4*u,"NEW HUNT?",1,1,1,ivory);
  label(CX,H*.55f,26*u,1.2f*u,"CURRENT PROGRESS WILL BE LOST",0,1,1,ivory);return;
 }
 if(mode>=PAUSE){menu();return;}
 if(noHud||scene.type||dying>0||(!reduced&&intro<.17f))return;
 float edge=wide?38*u:W*.057f,base=wide?47*u:W*.102f;
 if(!wide)u=W/642.f;
 float small=max(10.8f,(wide?18.0f:22.5f)*u);
 U l=ink(0,edge+74*u,base+12*u,151*u);
 indexBuf=0;decimal(shownSize);put(" M");
 label(edge,base,(28+2.5f*chew)*u,1.27f*u,textBuf,0,0,1,l);
 const char*next=level==0?"TRUCKS AT 36 M":level==1?"HARVESTERS AT 68 M":level==2?"HEAVIES AT 116 M":level==3?"ELDER AT 195 M":"ELDER";
 if(level>=4){indexBuf=0;put("NEXT  ");metres(milestone(mass));put(" M");next=textBuf;}
 label(edge,base+35*u,small*.9f,1.38f*u,next,0,0,.98f,ink(6,edge+77*u,base+35*u,154*u));
 if(!webTurns)label(W-edge,base,28*u,2*u,"II",0,2,1,ink(1,W-edge,base,42*u));
 float top=wide?base+8*u:base+108*u;
 U c=ink(2,CX,top,254*u);
 if(rideScene()){ridingPrompts(top,u,small,c);return;}
 int lure=ride.mode==THUMPING&&ride.distance<68+2*girth&&dot(sub(ride.point,head),dir(heading))>-.26f*ride.distance;
 int danger=threat>=0&&dive<.65f;
 if(danger){
  Rival*r=worms+threat;
  bearing(sub(r->p,head),"WORM",1,r->size);
  float beat=.5f+.5f*sn(now*8.21f);
  label(CX,top,small*1.08f,1.91f*u,textBuf,0,1,1,c);
  label(CX,top+32*u,small*.91f,2.3f*u,webTurns?"DIVE TO EVADE":touch?"PULL DOWN TO EVADE":"HOLD SPACE TO EVADE",0,1,.78f+.22f*beat,c);
 }else if(lure&&banner<=0){
  bearing(sub(ride.point,head),"THUMPER",0,0);
  float beat=reduced?0:ramp(.42f,0,ride.beat);
  label(CX,top,small*(1+.09f*beat),u*(2+1.27f*beat),textBuf,0,1,.96f,c);
  trackLabel(top+max(36*u,small*1.6f),small,u,0);
 }else if(warning>0){
  label(CX,top,small,1.8f*u,format("NEEDS ",limit[nextStage]," M"),0,1,ramp(0,.26f,warning),c);
 }else if(banner<=0){
  float range=target<0?1e5f:len(sub(folk[target].p,head));
  int wormFirst=quarry>=0&&len(sub(worms[quarry].p,head))<range*1.25f;
  if(wormFirst)
   bearing(sub(worms[quarry].p,head),"WORM",1,worms[quarry].size);
  else if(target>=0)bearing(sub(folk[target].p,head),kind[folk[target].type],0,0);
  else textBuf[0]=0;
  int same=!wormFirst&&(target<0||rigPulse.i==target);
  if(!same)label(CX,top,small*.97f,1.71f*u,textBuf,0,1,.94f,c);
  trackLabel(same?top:top+max(36*u,small*1.6f),small,u,same);
 }
 if(!danger&&warning<=0&&banner<=0&&rigPulse.i>=0&&rigPulse.audible&&rigPulse.distance<92&&till<=0&&dive>.42f){
  float y=H*(wide?.354f:.248f);
  U dye=ink(3,CX,y,215*u)==coal?0x85390f:0xffd092;
  label(CX,y,small*.87f,2.36f*u,"SPICE SCENT",0,1,.95f*rigPulse.scent*ramp(.42f,.88f,dive),dye);
 }
 if(banner>0){
  float a=3.12f-banner,k=1-sq(1-ramp(0,.89f,a)),t=ramp(0,.29f,a)*ramp(0,.58f,banner);
  float y=H*(wide?(danger?.307f:.217f):.307f)+(1-k)*24*u;
  float px=(42+8*k)*u;
  U color=ink(3,CX,y,365*u);
  const char*name=level==1?"SPICE TRUCKS":level==2?"HARVESTERS":level==3?"HEAVY HARVESTERS":"ELDER";
  if(level==4&&mass>=250){indexBuf=0;metres(milestone(mass)*.5);put(" M");name=textBuf;}
  label(CX,y,px,(1+4.6f*k+1.57f*a)*u,name,1,1,t,color);
  if(level==4){indexBuf=0;put("NEXT  ");metres(milestone(mass));put(" M");}
  else format("",(int)limit[level+2]," M     /     NEW PREY");
  label(CX,y+51*u,small*.91f,(1.7f+.46f*a)*u,textBuf,0,1,t*ramp(.15f,.57f,a),color);
 }
 if(till>0){
  float k=ramp(1.46f,1.07f,till),t=ramp(0,.49f,till);
  float y=(wide?.542f:.512f)*H-(k*27+(1.46f-till)*9)*u;
  indexBuf=0;put("+");decimal(lastMass);put(" M");
  U hit=ink(4,CX,y,119*u);
  label(CX,y,(26+9*(1-k))*u,1.64f*u,textBuf,0,1,t,hit);
  indexBuf=0;put(kind[recent]);if(chain>1){put("    ");num(chain);put("X");}
  label(CX,y+32*u,small*.85f,1.7f*u,textBuf,0,1,t,hit);
 }
 if(webTurns){
  if(diving)label(CX,H-39*u,small,1.64f*u,"TAP BREACH TO SURFACE",0,1,1,ink(5,CX,H-39*u,288*u));
  return;
 }
 thumbstick();
 float bottom=touch&&!wide?H*.951f:H-42*u;
 U help=ink(5,CX,bottom,283*u);
 if(diving)label(CX,bottom,small,2.12f*u,charge>.95f?"RELEASE TO BREACH":"DIVING",0,1,1,help);
 else if(elapsed<4.1f)label(CX,bottom,small,1.69f*u,touch?"SLIDE LEFT OR RIGHT TO STEER":"A D   STEER      W S   SPEED",0,1,ramp(4.1f,3.4f,elapsed),help);
 else if(!learned&&elapsed<13)label(CX,bottom,small,1.39f*u,touch?"PULL DOWN TO DIVE   /   RELEASE TO BREACH":"HOLD SPACE TO DIVE   /   RELEASE TO BREACH",0,1,ramp(5.5f,6.1f,elapsed)*ramp(13,12.4f,elapsed),help);
}

void studioLabels(void){studioFace=1;}
static void violetText(void){
 if(!studioFace||mode==PLAY||mode==CONFIRM)return;
 U c=mode==COVER?coal:ivory;
 inscription(W*.0556f,H*.0336f,W*.037f,W*.0032f,"HOME",0,0,1,c,W*.182f);
 if(mode!=LOST)inscription(W*.9444f,H*.0336f,W*.037f,W*.0032f,"CLASSIC",0,2,1,c,W*.225f);
}
