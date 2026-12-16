// Sculpted additions in joint space. All fittings move with their owner.
static void mount(Joint b){AX=b.x;AY=b.y;AZ=b.z;base=b.p;}
static void band3(Joint b,float height,float radius,float width,U c){
 Vec a=map(b,Q(0,height,0));
 Ring r[]={{a,radius*.935f,radius*.91f,c},{off(a,b.y,width*.1f),radius,radius*.96f,c},
 {off(a,b.y,width*.91f),radius,radius*.96f,c},{off(a,b.y,width),radius*.95f,radius*.93f,c}};
 LOFT(r,b.x,12);
}
static void groom(int id,int chief){
 Joint b=bones[2];mount(b);
 U hair=chief?0xa5a0a4:0x2b2231;
 oval(local(0,.185f,-.014f),AY,AX,.106f,.088f,.129f,hair);
 if(!id||chief){
  // Locks over the brow and behind the ears.
  for(int j=-2;j<=2;j++){
   float f=.033f*j;
   Ring lock[]={{local(f,.191f,.105f-.012f*__builtin_abs(j)),.006f,.009f,hair},
    {local(f-.005f,.235f,.066f),.045f,.043f,j&1?hair:0x46354a},
    {local(f+.018f,.22f,-.062f),.044f,.049f,hair},
    {local(f+.029f,.151f,-.142f+.01f*__builtin_abs(j)),.004f,.009f,hair}};
   LOFT(lock,AX,7);
  }
  if(!chief)taper(local(-.068f,.245f,.054f),local(-.069f,.149f,.124f),.024f,.004f,0x221827);
 }else{
  // Short peaked uniform cap with an enamel band and brass badge.
  Ring crown[]={{local(0,.149f,-.005f),.122f,.135f,PEN},{local(0,.178f,0),.126f,.144f,0x353952},
  {local(0,.191f,0),.13f,.149f,0xd8964d},{local(0,.202f,0),.146f,.164f,0x222432},
  {local(.008f,.252f,.006f),.148f,.168f,0x596982},{local(.004f,.274f,-.005f),.123f,.129f,0x65798e},
  {local(0,.279f,0),.001f,.001f,0x65798e}};
  LOFT(crown,AX,16);
  oval(local(0,.154f,.148f),AY,AX,.124f,.014f,.102f,0x202034);
  oval(local(0,.219f,.176f),AX,AY,.029f,.025f,.011f,0xf4bb70);
  oval(local(.129f,.109f,.007f),AX,AY,.057f,.02f,.041f,COAL);
  taper(local(.144f,.085f,.009f),local(.119f,.061f,.144f),.007f,.005f,PEN);
 }
 for(int j=-1;j<=1;j+=2){
  taper(local(.021f*j,.144f,.117f),local(.067f*j,.152f,.098f),.011f,.008f,PEN);
  oval(local(.042f*j,.128f,.111f),AY,AX,.016f,.006f,.005f,PEN);
  if(id&& !chief)oval(local(.045f*j,.122f,.117f),AY,AX,.046f,.026f,.017f,0x262335);
 }
}
// Segmented sweeps around the pelvis. Each hem follows the leg on that side.
// Phase lag increases toward the vent. The tails split on the running beat.
static void tails(Actor*g,Performance*q,U outer){
 Joint b=bones[0];
 float t=clocktime,run=q->run,turn=g->lean,grip=q->hold;
 float energy=sat(g->pace*.32f)*(1-grip);
 float billow=sn(5.72f*t)*.012f+(level==0?.044f:0)+energy*.17f+q->kick*.08f;
 float side=(.065f*sn(3.52f*t+.2f)+.36f*turn*energy+.041f*sn(t*6.1f))*(1-grip*.61f);
 for(int j=-1;j<=1;j+=2){
  Vec last[11],row[11];
  float swing=vd(bones[j<0?3:8].y,b.z);
  for(int y=0;y<=5;y++){
   float f=y*.2f,fl=f*f;
   for(int i=0;i<=10;i++){
    float a=.143f+i*.293f-.02f*sn(t*3-f*2);
    float pleat=sn(5*a+.67f*sn(t*4)-2.3f*f)*(.003f+.023f*fl);
    float lift=fl*(.067f*energy+.032f*sn(t*7+a*2)+.055f*run);
    float back=ease(a,1,2.41f);
    float w=.19f+.077f*f+.051f*fl+pleat;
    float u=(sn(a)*w+.039f*fl*back)*j+fl*side;
    float z=cs(a)*(.161f+.089f*f+pleat)-fl*(billow+.031f*sn(6.36f*t-j-f*5))*(back+.21f);
    z-=swing*fl*(.13f+.21f*(1-back));
    Vec p=map(b,Q(u,.125f-.592f*f+lift,z));
    row[i]=p;
    if(y&&i){
     U c=(i==1||i==10)?0x766271:i==5||i==8?0x9995a1:outer;
     panel(last[i-1],last[i],p,row[i-1],c);
     if(y==5)taper(row[i-1],p,.007f,.007f,0x3b3141);
    }
   }
   memcpy(last,row,sizeof last);
  }
 }
}
static void wardrobe(Actor*g,int id,Performance*q){
 int chief=g->kind==2,guard=id&&!chief;
 plate=(U)(id+1)<<24;
 Joint b=bones[1],hip=bones[0];mount(b);
 haze=0;under=1;keyPower=.8f;
 flashRed=!id?q->kick*.99f:id==victim?.79f*sat(g->hit*7):0;
 lampWarm=guard&&!g->dead?.19f:0;signalRed=0;
 for(int j=1;j<total;j++){
  Actor* other=people+j;
  if(j==id||other->dead||other->kind!=1)continue;
  float d=dist(g->p,other->p);
  if(d<reach()+.3f&&inBeam(other,g->p)&&clear(other->p,g->p,0,1)){
   lampWarm=max(lampWarm,.516f+.32f*sat(1-d/5.6f));signalRed=max(signalRed,other->awake);
  }
 }
 U cloth=!id?0xc3bec1:chief?0xc99762:id&1?0x596a84:0x637886;
 U trim=guard?0xe6923d:chief?0x6f3c32:0x847784;
 pigment[0]=cloth;pigment[1]=0xf9b085;pigment[2]=chief?0x918e91:0x382c37;
 pigment[3]=chief?0xd58e6d:PEN;pigment[4]=0x251f2c;
 pigment[5]=chief?0x66503e:guard?0x414c65:0x454053;
 pigment[6]=guard?0x253246:0xf3ded0;pigment[7]=guard?COAL:0xe83426;pigment[8]=guard?0x35485e:0x4a4054;
 if(guard)SKIN(uniform);else SKIN(jacket);
 SKIN(face);SKIN(hands);SKIN(shoes);
 groom(id,chief);
 mount(b);
 for(int k=0;k<2;k++){
  int n=3+5*k,j=k?1:-1;
  Joint sleeve=bones[n+3],fore=bones[n+4],shin=bones[n+1];
  if(guard){
   band3(sleeve,-.219f,.084f,.032f,trim);
   oval(map(sleeve,Q(0,-.093f,0)),sleeve.y,sleeve.x,.094f,.132f,.098f,cloth);
   band3(fore,-.212f,.071f,.066f,COAL);
   band3(shin,-.36f,.084f,.19f,COAL);
   band3(shin,-.211f,.089f,.031f,0x675765);
   oval(map(shin,Q(0,-.001f,.078f)),shin.y,shin.x,.078f,.091f,.042f,0x272a40);
   taper(local(.148f*j,.322f,-.126f),local(.094f*j,.056f,-.166f),.032f,.022f,0x322c39);
   cube(.115f*j,.186f,.15f,.093f,.124f,.067f,0x423b46);
   cube(.115f*j,.22f,.19f,.098f,.03f,.023f,0x6d6261);
   cube(.115f*j,.193f,.195f,.016f,.019f,.011f,trim);
   cube(.153f*j,.298f,.017f,.133f,.045f,.154f,0x3b3948);
   cube(.165f*j,.321f,.058f,.058f,.014f,.097f,trim);
  }else{
   band3(fore,-.235f,.068f,.031f,0xeed9c1);
   if(!id){
    band3(fore,-.193f,.073f,.041f,0x81808b);
    oval(map(sleeve,Q(0,-.073f,0)),sleeve.y,sleeve.x,.095f,.129f,.089f,cloth);
    cube(j*.144f,.305f,.009f,.161f,.046f,.172f,0x9b99ac);
   }
   // Lapels and upturned collar.
   panel(local(j*.013f,-.029f,.166f),local(j*.15f,.25f,.146f),local(j*.106f,.328f,.137f),local(j*.053f,.308f,.165f),chief?0x855736:0x766f82);
   // Fold around the neck, then flare out at each lapel.
   Vec high=local(0,.395f,-.124f),low=local(0,.255f,-.153f);
   for(int n=1;n<=7;n++){
    float f=n/7.f,a=f*2.65f;
    Vec h=local(j*(.128f+.028f*f)*sn(a),.397f-f*f*.067f,-.126f*cs(a)+.03f*f);
    Vec l=local(j*.163f*sn(a),.27f+.016f*sn(PI*f),-.152f*cs(a)+.011f*f);
    panel(low,high,h,l,n==7?0x8e8293:cloth);
    taper(high,h,.007f,.007f,chief?0x97623f:0xd6c6c1);
    low=l;high=h;
   }
  }
 }
 if(guard){
  cube(0,.217f,-.15f,.247f,.213f,.101f,0x303146);
  cube(0,.227f,-.206f,.204f,.144f,.038f,0x484459);
  for(int k=-1;k<=1;k++)cube(.043f*k,.224f,-.23f,.021f,.089f,.012f,0xf7ad47);
  mount(hip);cube(0,.075f,.014f,.413f,.082f,.286f,COAL);
  for(int j=-1;j<=1;j+=2)cube(j*.201f,.081f,0,.077f,.138f,.125f,0x383043);
 }else if(!id){
  // Shoulder storm cape, belt, red tie and raised back seam.
  panel(local(-.184f,.308f,-.121f),local(.184f,.308f,-.121f),local(.161f,.204f,-.173f),local(-.166f,.184f,-.171f),0xaca8b2);
  taper(local(0,.195f,-.168f),local(0,-.096f,-.14f),.004f,.006f,0x615969);
  taper(local(0,.313f,.156f),local(0,.267f,.185f),.035f,.029f,LIT|0xc62225);
  Vec prev=local(0,.273f,.182f);
  for(int j=0;j<7;j++){
   float f=(j+1)/7.f;
   Vec p=local(.058f*f*f*sn(clocktime*7.6f-f*4)+g->lean*.088f*f,
    .273f-.371f*f+.032f*f*q->run,.181f+.026f*sn(f*PI)+.067f*f*q->run);
   taper(prev,p,.027f,j==6?.005f:.028f,LIT|0xd92620);prev=p;
  }
  mount(hip);tails(g,q,cloth);
  cube(0,.096f,0,.392f,.043f,.303f,0x534653);
  cube(0,.098f,-.151f,.119f,.06f,.023f,0xb19e8e);
  cube(0,.099f,-.165f,.081f,.037f,.016f,0x615366);
 }
 AX=b.x;AY=b.y;AZ=b.z;base=hip.p;
 lampWarm=signalRed=0;
}
