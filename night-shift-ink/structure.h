// Tall service galleries behind the occupied floors. Their fixed piers
// and suspended cable racks give the camera a second plane of parallax.
static void gallery(void){
 float z=-6.93f;
 float half=(W*.5f/zoom)*(1-(z-cy)*convergence())+7;
 Vec right=Q(SQ,0,-SQ),toward=Q(SQ,0,SQ);
 AX=right;AY=Y;AZ=toward;
 U stone=level==2?0x3b2838:level==3?0x183043:0x292743;
 U steel=level==4?0x4b3851:level==3?0x395665:0x514357;
 U light=level==4?0xf1583c:level==3?0x79d9da:0xf5b963;
 int from=(int)((cx-half)/5.8f)-1,to=(int)((cx+half)/5.8f)+1;
 for(int i=from;i<=to;i++){
  float u=i*5.8f;U key=salt(i+level*721);
  object(35+(i&7));base=lift(inverse(u,z,0),0);
  cube(0,4.25f,-.921f,5.81f,19,.38f,LIT|stone);
  for(int j=0;j<3;j++){
   float q=1.932f*(j-1);
   if(level==2){
    cube(q,5.24f,-.44f,1.871f,10,.25f,steel);
    for(int n=0;n<7;n++)cube(q,3.54f+.68f*n,-.23f,1.384f,.166f,.351f,COAL);
   }else{
    float r=level==3?.742f:.326f;
    Vec l=local(q,.46f,-.085f),h=local(q,11.1f,-.085f);
    Ring pillar[]={{l,r,r,steel},{h,r,r,steel}};
    LOFT(pillar,right,9);
    for(int n=0;n<=2;n++){
     float y=(3.86f*n+1.34f)+.61f*grain(key+21*j);
     Ring band[]={{local(q,y,-.085f),r*1.08f,r*1.08f,PEN},
      {local(q,y+.17f,-.085f),r*1.08f,r*1.08f,n&1?steel:0x84534d}};
     LOFT(band,right,9);
    }
   }
   if(level==4)for(int j2=0;j2<13;j2++){
    float h=j2*.52f+2.65f;
    cube(q,h,-.19f,1.46f,.329f,.12f,LIT|0x17142a);
    if(grain(j*90+key+3*j2)>.56f)cube(q+.41f,h,-.084f,.22f,.074f,.066f,LIT|light);
   }
  }
  // Exposed lower trusses. Omit their far sides in deep shadow.
  for(int n=0;n<2;n++){
   float y=n?9.21f:4.64f;
   cube(0,y,.846f,5.83f,.566f,.661f,LIT|0x151526);
   cube(0,y+.262f,.941f,5.83f,.061f,.71f,LIT|steel);
   cube(-2.39f,y+.872f,.722f,.108f,1.421f,.14f,PEN);
   cube(0,y+1.38f,.729f,5.83f,.125f,.129f,PEN);
   cube(0,y+.818f,.729f,5.83f,.081f,.093f,PEN);
   if((i+n)%2==0){
    cube(0,y-.311f,1.062f,2.356f,.128f,.326f,COAL);
    cube(0,y-.425f,1.092f,1.928f,.106f,.184f,LIT|light);
   }
   for(int j=0;j<4;j++)cube((j-1.5f)*1.33f,y+.787f,.72f,.056f,1.09f,.091f,COAL);
  }
  cube(-2.82f,5,.491f,.377f,12,.96f,PEN);
  cube(-2.816f,5,.97f,.489f,12,.106f,steel);
  if((i&1)==0){
   Vec a=local(-2.818f,9.16f,1.33f);
   for(int j=1;j<=10;j++){
    float f=j*.1f;
    Vec b=local(-2.818f+5.8f*f,9.16f-1.621f*sn(f*PI),1.33f);
    crate3(vmix(a,b,.5f),vs(a,b),vm(Y,.052f),vm(toward,.051f),PEN);
    a=b;
   }
  }
 }
 for(int k=0;k<W*H;k++){
  U c=frame[k];float light=(G(c)>145||R(c)>169)?.816f:.44f;
  frame[k]=blend(level==4?0x170e25:level==3?0x0c1726:0x180f23,c,light);
  dep[k]=-15000;
 }
}
// Parapet drop. Window mullions and the lower storeys remain visible
// beneath the edge of the roof until the lift takes the player inside.
static void facade(void){
 for(int side=0;side<2;side++){
  AX=side?Z:X;AY=Y;AZ=side?X:Z;
  float span=side?spanZ:spanX;
  object(45+side);
  base=side?Q(spanX,0,0):Q(0,0,spanZ);
  for(int j=0;j<(int)span;j+=2){
   float x=j+1;
   Vec at=local(x,0,0);
   if(absf(sx(at.x,at.z)-cx)>W/zoom+3.f)continue;
   cube(x,-3.11f,.019f,2.004f,6.22f,.162f,0x343149);
   cube(x,-.19f,.136f,2.007f,.245f,.296f,0x606479);
   cube(x-.931f,-3.1f,.114f,.12f,6.21f,.32f,0x454756);
   cube(x,-.41f,.137f,2.007f,.086f,.153f,0x171628);
   for(int n=0;n<=1;n++){
    float y=-1.54f-n*2.81f;
    U g=salt(2351+side*914+j*7+n);
    cube(x,y,.096f,1.58f,1.87f,.115f,0x101123);
    if(!level&&g%3==1){
     cube(x,y,.15f,1.416f,1.68f,.041f,LIT|0x886454);
     for(int t=-2;t<=3;t++)cube(x,y+.23f*t,.191f,1.441f,.091f,.054f,0x332936);
    }
    cube(x,y,.173f,.072f,1.866f,.086f,0x45405a);
    cube(x,y-.929f,.193f,1.727f,.119f,.27f,0x5b606b);
   }
  }
 }
}

// Setbacks on the roof. A shorter row of buildings frames the shaft
// of air below the parapet on wide screens.
static void lowerRoof(void){
 for(int side=0;side<2;side++){
  AX=side?Z:X;AY=Y;AZ=side?X:Z;
  float span=side?spanZ:spanX;
  base=side?Q(spanX,0,0):Q(0,0,spanZ);
  for(int j=-4;j<=8;j++){
   float x=4.5f*j;
   Vec p=local(x,0,6.15f);
   if(absf(sx(p.x,p.z)-cx)>W/zoom+9||sy(p.x,0,p.z)>cy+2.95f)continue;
   U g=salt(54*side+371+j);
   float y=-2.77f-3.98f*grain(g+7);
   U ink=LIT|blend(0x27283f,0x15182a,grain(g+29));
   object(18+(g&7));
   cube(x,y-9,6.84f,4.417f,18,6.12f,ink);
   cube(x,y-.039f,6.84f,4.447f,.24f,6.158f,LIT|0x3e405c);
   cube(x-1.87f,y+.121f,6.84f,.079f,.371f,5.886f,ink);
   cube(x+.14f,y+.187f,5.05f,2.73f,.41f,1.414f,ink);
   for(int n=-1;n<2;n++){
    cube(x+.18f,y+.397f,5.07f+.37f*n,2.644f,.07f,.156f,LIT|0x3c405a);
    cube(x+1.18f,y+.47f,7.68f+n*.76f,.68f,.94f,.679f,ink);
    cube(x+1.18f,y+.94f,7.68f+n*.76f,.79f,.098f,.779f,LIT|0x42415e);
   }
   if(g&2){
    cube(x-1.836f,y+.895f,4.28f,.081f,1.83f,.081f,LIT|PEN);
    cube(x-1.836f,y+1.836f,4.28f,.142f,.089f,.142f,LIT|0xcc5d4c);
   }
   for(int q=1;q<=5;q++)for(int j2=0;j2<3;j2++){
    float pos=x-1.37f+1.37f*j2;
    if(salt(g+q*4+j2)&2)cube(pos,y-q*1.91f,3.749f,.811f,.445f,.09f,LIT|0x977a6d);
   }
  }
 }
}
