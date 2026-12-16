static int onstage(V p,float rad){
 float z=sy(p.x,0,p.z)-cy;
 if(z-rad*.6f>H*.265f/zoom+1.3f||z<-29-rad)return 0;
 return absf(sx(p.x,p.z)-cx)<(W*.5f/zoom)*(1-z*convergence())+rad+1.6f;
}
static void basis(Vec p,int v){AX=v?Z:X;AY=Y;AZ=v?X:Z;base=p;}
static void hose(Vec a,Vec b,float r,U c){
 Vec across=AX;if(absf(vd(norm(vs(b,a)),across))>.9f)across=AY;
 Ring tube[]={{a,r,r,c},{b,r,r,c}};LOFT(tube,across,8);
}
static void rail(int side,float span,float m,float h,float step,int edge,int index,int detail){
 float f=m-step*.5f;
 U top=!level?0x94afc3:0xb9a6a8;
 if(edge&&!level){
  cube(m,.083f,0,step,.167f,.245f,0x56657c);
  cube(m,.172f,0,step,.062f,.272f,0x798895);
  if(!detail)return;
  float high=h*.77f+.16f;
  cube(f,high*.53f,0,.076f,high,.07f,0x566073);
  cube(f,.244f,0,.147f,.164f,.124f,COAL);
  cube(m,high,0,step+.018f,.057f,.076f,top);
  cube(m,high*.65f,0,step,.034f,.028f,0x494860);
  if(index%5==2){
   cube(f,high+.043f,0,.102f,.104f,.096f,COAL);
   cube(f,high+.139f,0,.081f,.101f,.084f,LIT|0xfd4936);
  }
  return;
 }
 cube(m,h*.5f,0,step,h,.21f,paper.wall);
 cube(m,h*.927f,0,step,.131f,.239f,paper.metal);
 cube(m,h+.019f,0,step,.057f,.268f,top);
 if(!detail)return;
 cube(m,h*.261f,.104f,step,h*.422f,.072f,paper.metal);
 cube(m,.074f,.111f,step,.141f,.133f,COAL);
 cube(m,h*.501f,.121f,step,.058f,.091f,level==4?0xcb493d:0xa5937f);
 cube(f+.031f,h*.521f,.029f,.065f,h*.951f,.264f,0x38334a);
 if(index%3==0){
  cube(f+.024f,h*.51f,.098f,.147f,h+.041f,.233f,paper.metal);
  cube(f+.024f,h*.936f,.09f,.151f,.176f,.32f,top);
  cube(f+.024f,h*.86f,.098f,.147f,.049f,.26f,paper.trim);
 }
 if(level==1&&(edge||index%3!=0)&&h>1.1f){
  cube(m,.71f*h,.118f,.864f*step,.34f*h,.044f,COAL);
  cube(m,.71f*h,.145f,.784f*step,.283f*h,.031f,(edge&&index%4==1)?LIT|0xffb971:0x46657c);
  for(int j=-1;j<=1;j++)cube(m,h*(.72f+.067f*j),.165f,.781f*step,.027f,.036f,0x8a9cab);
 }else if((index%4==2||level>=3)&&h>.85f){
  for(int j=-1;j<=1;j++)
   cube(m+.108f,.728f*h+.067f*j,.123f,.54f*step,.037f,.054f,COAL);
  cube(m-.376f*step,.751f*h,.125f,.113f,.198f,.06f,0x9b7352);
 }
}
static void duct(float w,float d,float h,U body,int fine){
 // Rounded impact guards, recessed end grilles and a lifting handle.
 cube(0,.39f*h,0,w*.94f,.74f*h,d*.932f,COAL);
 cube(0,.58f*h,0,w*.972f,.721f*h,d*.949f,body);
 cube(0,.962f*h,0,w*.911f,.101f*h,d*.88f,body);
 for(int j=-1;j<=1;j+=2){
  cube(.432f*w*j,.583f*h,0,.075f*w,.809f*h,d,PEN);
  cube(.389f*w*j,.583f*h,0,.041f*w,.813f*h,d*1.008f,0xb1afac);
  if(fine){
   for(int k=-1;k<=1;k+=2){
    cube(.422f*w*j,.231f*h,k*d*.494f,.12f,.18f,.09f,0x634535);
    cube(.422f*w*j,.291f*h,k*d*.525f,.082f,.037f,.044f,0xffd17d);
   }
   cube(.481f*w*j,.55f*h,0,.058f,.459f*h,d*.655f,COAL);
   for(int k=-2;k<=2;k++)cube(.512f*w*j,.554f*h+.081f*h*k,0,.042f,.028f,d*.5f,0x817783);
  }
 }
 if(!fine)return;
 // Stepped latches, struck corners, and recessed service panels.
 if(h<.97f||!level){
  cube(0,1.015f*h,0,w*.554f,.023f,d*.631f,0x423344);
  cube(0,1.036f*h,0,w*.502f,.021f,d*.583f,body);
  for(int j=-1;j<=1;j+=2){
   cube(.311f*w*j,h*.995f,0,.069f,.092f,d*.863f,0x403140);
   cube(.308f*w*j,h*.996f,0,.034f,.106f,d*.852f,0x88716a);
   for(int k=-1;k<=1;k+=2){
    cube(.438f*w*j,h*.938f,k*d*.4f,.113f,.167f,.139f,0x382a36);
    cube(.426f*w*j,h*1.032f,k*d*.396f,.044f,.028f,.054f,0xac9084);
   }
  }
  for(int j=0;j<3;j++)cube(.125f*w+j*.027f,h*1.054f,-.194f*d,.012f,.016f,.085f,COAL);
  cube(-.23f*w,h*1.05f,.184f*d,.151f,.024f,.083f,0xd9d0b1);
 }
 cube(.11f*w,.54f*h,.466f*d,w*.342f,h*.27f,.063f,0x393442);
 cube(.11f*w,.54f*h,.497f*d,w*.224f,h*.073f,.029f,0xe6cc9c);
 for(int k=-1;k<=1;k++){
  cube(-.212f*w+k*.037f,.74f*h,.477f*d,.015f,.084f,.027f,0x373043);
  cube(.04f*k,h*1.017f,.28f*d,.019f,.032f,.156f*d,0x453947);
 }
 for(int j=-1;j<=1;j+=2)cube(.114f*w*j,h*1.089f,-.101f*d,.05f,.103f,.069f,0x53363b);
 cube(0,1.141f*h,-.101f*d,.277f*w,.048f,.074f,PEN);
}
static void rotor(float h,float w,float d,float spin){
 float radius=min(w*.387f,d*.421f);
 Vec c=local(0,h+.054f,0);
 oval(c,Y,X,radius,.09f,radius,0x212132);
 c=off(c,Y,.083f);
 for(int j=0;j<7;j++){
  float a=j*TAU/7+spin;Vec dir=Q(cs(a),0,sn(a)),left=cross(Y,dir);
  panel(off(c,dir,.064f),off(off(c,dir,radius*.72f),left,-.204f*radius),off(c,dir,radius*.87f),
    off(off(c,dir,radius*.25f),left,.11f*radius),0x87939b);
 }
 oval(c,Y,X,.122f,.076f,.122f,0x534c57);
 for(int j=-3;j<=3;j++){
  float q=radius*j*.23f;
  cube(q,h+.206f,0,.016f,.019f,root(radius*radius-q*q)*2,0x3d4256);
 }
}
static void reservoir(float r,float h,int j,int fine){
 U col=r>.53f?0x608596:j%3==0?0xe07144:0x7a8593;
 Ring cell[]={{base,r*.85f,r*.85f,PEN},{local(0,.1f*h,0),r,r,col},
  {local(0,.75f*h,0),r,r,col},{local(0,.778f*h,0),r*1.023f,r*1.023f,COAL},
  {local(0,.817f*h,0),r*1.022f,r*1.022f,paper.trim},{local(0,.841f*h,0),r,r,col},
  {local(0,.953f*h,0),r*.77f,r*.77f,col},{local(0,h,0),r*.28f,r*.28f,col},
  {local(0,h,0),.003f,.003f,col}};
 LOFT(cell,X,16);
 if(!fine)return;
 oval(local(0,h,0),Y,X,r*.31f,.061f,r*.31f,COAL);
 cube(0,h+.071f,0,r*.26f,.046f,.129f,0x8c929a);
 if(r<.5f)return;
 for(int s=-1;s<=1;s+=2){
  hose(local(s*.22f,.091f,r),local(s*.22f,h*.85f,r),.031f,0xaaa5a0);
 }
 for(int b=0;b<6;b++)cube(0,h*(.129f+b*.128f),r+.03f,.445f,.047f,.051f,0x7b7378);
 hose(local(-r*.7f,.74f*h,-r*.7f),local(-r*.7f,h+.184f,-r*.7f),.079f,0xc07451);
}
static void lampMast(float ht,int i){
 cube(0,.36f*ht,0,.621f,.72f*ht,.613f,0x756477);
 cube(0,.67f*ht,0,.671f,.112f,.676f,paper.trim);
 float y=3.82f*ht;
 hose(local(0,.69f*ht,0),local(0,y,0),.044f,0xa49084);
 for(int k=0;k<5;k++)cube(0,y-(.29f+k*.193f)*ht,0,.849f-k*.093f,.031f,.051f,COAL);
 Vec a=local(0,y-.19f,0),c=local(-.236f,.52f,0);
 for(int n=1;n<=8;n++){
  float v=n*.125f;
  Vec p=off(vmix(a,c,v),AZ,.123f*sn(v*PI));
  hose(c,p,.012f,PEN);c=p;
 }
 cube(0,y,0,.093f,.212f,.093f,PEN);
 oval(local(0,y+.063f,0),Y,X,.077f,.086f,.074f,LIT|(sn(3.14f*cel()+i)>.38f?0xffb582:0xeb322b));
}
static void officeProp(int k,float w,float d,float h,int id,int fine){
 if(k==TREES){
  cube(0,.229f,0,.447f,.47f,.447f,0xa65a47);
  for(int j=0;j<9;j++){
   float a=j*2.468f;
   Vec n=norm(Q(cs(a),.73f+.132f*j,sn(a)));
   oval(off(local(0,.591f,0),n,.266f),n,AX,.089f,.42f,.084f,j%2?0x669482:0x3e736e);
  }
 }else if(k==DESK||k==GLASS||k==MAP){
  cube(0,.656f,0,w*.91f,.157f,d*.972f,0x936857);
  for(int j=-1;j<=1;j+=2)cube(.372f*w*j,.298f,0,.247f*w,.59f,d*.907f,paper.metal);
  if(!fine)return;
  if(k==MAP){
   cube(0,.739f,0,w*.83f,.022f,d*.828f,LIT|0x5b9299);
   for(int j=0;j<14;j++)cube(grain(j+71)*1.36f-.72f,.78f,grain(23+j)*.8f-.37f,.156f,.14f*grain(j)+.082f,.121f,0x9ac6c1);
   return;
  }
  cube(-.18f*w,.779f,-.1f,.466f,.131f,.376f,0x474155);
  cube(-.18f*w,1.06f,-.119f,.616f,.486f,.422f,0xaba694);
  cube(-.18f*w,1.061f,.101f,.493f,.374f,.047f,PEN);
  cube(-.18f*w,1.067f,.139f,.461f,.334f,.041f,LIT|0x457575);
  for(int j=0;j<4;j++)cube(-.18f*w-.052f,1.168f-.048f*j,.167f,.191f+grain(id+j)*.15f,.019f,.01f,LIT|0x9cf8c8);
  cube(.001f,.75f,.313f,.659f,.042f,.231f,0xc1b091);
  for(int j=-2;j<=2;j++)cube(.094f*j,.779f,.312f,.073f,.011f,.128f,0x6d5e5a);
  cube(.289f*w,.746f,.011f,.352f,.065f,.29f,0xdcc698);
 }else if(k==CHAIR){
  cube(0,.414f,0,w,.307f,d*.814f,0x743846);
  cube(0,.682f,d*.371f,w,.717f,d*.193f,0x934555);
  for(int j=-1;j<=1;j+=2)cube(.456f*w*j,.567f,0,.14f,.316f,d*.87f,0x653044);
 }else{
  int pc=k==SERVER;
  cube(0,h*.5f,0,w*.98f,h,d*.94f,pc?0x504d61:0x89685c);
  if(!fine)return;
  for(int j=0;j<5;j++){
   float y=h*(j*.185f+.118f);
   cube(0,y,d*.48f,w*.834f,h*.159f,.064f,pc?COAL:0x5f545c);
   cube(0,y,d*.524f,w*.366f,.046f,.03f,0xab9e8a);
   if(pc)cube(w*.326f,y,d*.516f,w*.051f,.031f,.047f,LIT|(sn(j*66+id+cel()*6)>.6f?0xf55331:0x89dccf));
  }
 }
}

// The side closest to the camera drops below a sight line as the agent
// passes behind it. Physical walls continue to block the patrol cones.
static void landing(float x,int i){
 int moving=mode==UP&&i!=arriving;
 float gap=moving?openGate:i?openGate:1-ease(chapter,0,.54f);
 basis(Q(x,0,1.32f),0);
 cube(0,.02f,0,2.71f,.04f,2.22f,0x827473);
 cube(0,1.16f,-1.101f,2.723f,2.333f,.133f,COAL);
 cube(0,2.407f,0,2.826f,.182f,2.299f,0x5d6472);
 cube(0,2.526f,0,2.4f,.099f,1.828f,paper.metal);
 for(int j=-1;j<=1;j+=2){
  cube(j*1.317f,1.176f,0,.143f,2.334f,2.28f,0x71767e);
  cube(j*1.284f,1.199f,1.111f,.19f,2.463f,.186f,0x36334a);
  cube(j*1.284f,1.697f,1.218f,.096f,.74f,.063f,LIT|(liftReady()&&i?0xa5ffe1:0xf55335));
  if(gap<.99f){
   float w=1.189f*(1-gap);
   float u=(1.189f-.5f*w)*j;
   cube(u,1.129f,1.102f,w,2.237f,.084f,0x626378);
   cube(u,1.18f,1.174f,w*.826f,1.773f,.082f,0x918790);
   cube(u,1.595f,1.223f,w*.676f,.321f,.052f,COAL);
   cube(u,.461f,1.204f,w*.846f,.087f,.062f,paper.trim);
   for(int a=-2;a<=2;a++)cube(u+a*.128f*w,1.595f,1.259f,.029f,.329f,.023f,0xa49b93);
  }
 }
 cube(0,2.337f,1.163f,1.053f,.104f,.137f,LIT|0xffe1a7);
 for(int j=-4;j<=4;j++)cube(j*.172f,2.606f,0,.082f,.086f,1.088f,0x898282);
 for(int k=-6;k<=6;k++)cube(k*.194f,.052f,1.247f,.131f,.042f,.32f,k%2?0xefaf2a:PEN);
 if(moving&&drop>0){
  float s=cel()*4.9f;
  for(int j=-1;j<=1;j+=2){
   cube(1.531f*j,.891f,.231f,.119f,6.337f,.157f,paper.metal);
   for(int n=-2;n<3;n++)cube(j*1.531f,n*1.457f+1.457f*fraction(s*.686f),.231f,.164f,.125f,1.678f,paper.trim);
  }
 }
}
static void settlement(void){
 for(int i=0;i<nr;i++){
  Rect r=obs[i];float w=r.r-r.l,d=r.b-r.t;
  V p=P((r.l+r.r)*.5f,(r.t+r.b)*.5f);
  int v=d>w;
  float span=max(d,w),thick=min(d,w);
  int k=prop[i];
  if(k==DOCK||!onstage(p,span))continue;
  basis(lift(p,0),v);object(60+i%123);
  float back=sy(p.x,0,p.z)-sy(me.p.x,0,me.p.z);
  float ht=1-.56f*ease(back,-.061f,.914f);
  int fine=back> -6.55f&&!shadowPass;
  haze=.49f*ease(-back,1.8f,10);
  float h=(r.solid?1.37f:.84f)*ht;
  if(k==RIM||k==SPINE){
   int n=(int)(span/1.423f+.51f);if(n<1)n=1;
   float step=span/n;
   for(int j=0;j<n;j++){
    float m=-span*.5f+(j+.5f)*step;
    V c=flat(local(m,0,0));if(!onstage(c,step))continue;
    float b=sy(c.x,0,c.z)-sy(me.p.x,0,me.p.z);
    float height=k!=RIM?1.54f:!level?.846f:(i<2?2.947f:1.142f);
    float top=height*(1-.59f*ease(b,-.324f,.937f));
    if(k==RIM&&level&&i<2)top=3.166f;
    if(shadowPass)cube(m,top*.51f,0,step,top,.214f,0);
    else rail(v,span,m,top,step,k==RIM,j+i,b> -9);
   }
  }else if(shadowPass){
   cube(0,h*.5f,0,span,h,thick,PEN);
  }else if(k==POST||k==TUBE){
   for(int j=0;j<3;j++)hose(local(-span*.5f,.17f+j*.174f,0),local(span*.5f,.17f+j*.174f,0),.081f,j>0?0xac6049:0x8d91a0);
  }else if(k==SLAB||k==CARGO||k==GENERATOR){
   int gen=k==GENERATOR;
   U c=gen?0x9a9ba4:k==CARGO?0xd86535:0x9f6653;
   if(!level&&!gen)c=i&1?0xd67d32:0xf4b51b;
   duct(span,thick,h,c,fine);
   if(gen&&fine)rotor(h,span,thick,cel()*2.6f);
  }else if(k==ROUND)reservoir(span*.482f,span<1?.883f:h*1.39f,i,fine);
  else if(k==TOWER)lampMast(ht,i);
  else{
   basis(lift(p,0),0);
   officeProp(k,w,d,k==SERVER?1.981f*ht:h,i,fine);
  }
 }
 haze=0;
 if(shadowPass)return;
 for(int i=0;i<countDoors;i++){
  Door d=doors[i];if(!onstage(d.pos,1.5f))continue;
  object(188+i);
  float h=2.073f-.891f*ease(sy(d.pos.x,0,d.pos.z)-cy,.001f,.92f);
  basis(lift(d.pos,0),d.side);
  for(int j=-1;j<=1;j+=2){
   cube(.918f*j,h*.5f,0,.145f,h,.302f,COAL);
   cube(.918f*j,h*.9f,0,.178f,h*.16f,.34f,paper.trim);
   cube(.919f*j,h*1.04f,0,.119f,.11f,.124f,LIT|(d.move>.25f?0x88e8dd:0xff492d));
  }
  Vec side=AX,normal=AZ;
  float a=1.54f*sm(d.move);
  AX=va(vm(side,cs(a)),vm(normal,sn(a)));
  AZ=va(vm(side,-sn(a)),vm(normal,cs(a)));
  base=va(base,vs(vm(side,.873f),vm(AX,.836f)));
  cube(0,h*.478f,0,1.678f,h*.929f,.119f,0x875742);
  for(int j=0;j<2;j++){
   cube(0,h*(.27f+j*.426f),0,1.421f,h*.368f,.141f,0x583b3b);
   cube(0,h*(.27f+j*.426f),0,1.274f,h*.277f,.159f,j?0x527387:0x9c634d);
  }
  cube(-.603f,.456f*h,.104f,.22f,.057f,.16f,paper.trim);
 }
 for(int i=0;i<2;i++)if(cabinX[i]>0&&onstage(P(cabinX[i],1.29f),2)){object(222+i);landing(cabinX[i],i);}
}
