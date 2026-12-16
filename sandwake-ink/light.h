// The low band of pale air and the dunes use the same clock.
static void atmosphere(void){}
// A stop is a complete set of pigments under one light. Every surface
// and the dust between surfaces changes with the hour, before rasterizing.
typedef struct {
 U zenith,rise,horizon,mist,key,bounce,high;
 U earth[12],stone[10];
 float aerial,cloth,daylight;
} Stop;

static const Stop stops[]={
 // 02 · White haze
 {0xe3ddd6,0xe2dcd2,0xfff7eb,0xf1e5d1,0xf0e0c5,0x9e8767,0xdfceaf,
 {0x3d3229,0x5e4a37,0x796448,0x8c7454,0x9e8766,0xa6906e,0xb09b79,0xb6a17e,0xc2ad8c,0xcdba9a,0xd7c6aa,0xe0d3ba},
 {0x0e0d0c,0x1c1815,0x322b23,0x493b2f,0x60503c,0x76604a,0x8a7356,0xa28a6f,0xb29d7f,0xd1bc9b},1.39f,.36f,.93f},
 // 01 · Red dunes
 {0x591100,0xb04416,0xd76830,0xbf5121,0xbd571f,0x772007,0xac4719,
 {0x180504,0x2e0503,0x430703,0x530e05,0x580e05,0x601205,0x681607,0x731a08,0x7d2009,0x862907,0x983709,0xb04a10},
 {0x090504,0x140504,0x220907,0x320c07,0x481008,0x5b1707,0x701d07,0x7e2508,0x97370c,0xaf4713},.90f,.84f,.82f},
 // 03 · Amber
 {0x923c0e,0xdb6b17,0xfda04a,0xe58a37,0xe4973b,0x9e4114,0xd3671d,
 {0x180808,0x290a06,0x3b1006,0x481405,0x531a06,0x631f08,0x702709,0x782a07,0x812f07,0x8f370b,0xa9490f,0xbb570e},
 {0x0b0606,0x150907,0x230c09,0x350e06,0x441205,0x591b06,0x6a270b,0x7d310a,0x9a450f,0xb95a16},1.04f,.415f,.33f},
};
static float airDepth,clothLux,paleDay;
static U bounce,highlight;
static void light(void){
 const Stop *a=&stops[firstLight],*b=&stops[secondLight];
 #define hue(key) tint(a->key,b->key,progress)
 paleDay=mix(firstLight==WHITE_HAZE,secondLight==WHITE_HAZE,progress);
 day=mix(a->daylight,b->daylight,progress);dusk=1-day;
 airDepth=mix(a->aerial,b->aerial,progress);clothLux=mix(a->cloth,b->cloth,progress);
 skyA=hue(zenith);skyB=hue(horizon);sun=hue(key);fog=hue(mist);
 bounce=hue(bounce);highlight=hue(high);
 pen=tint(0x261813,0x27120e,1-paleDay);
 lipX=1.14f-.37f*amberLight;lipZ=.65f+.49f*amberLight;
 for(int i=0;i<128;i++){
  int j=(int)clamp((i+2)/11,0,11),k=minf(9,(i+3)/13);
  sand[i]=hue(earth[j]);rock[i]=hue(stone[k]);
 }
 #undef hue
}
// The distant dune sheets are sampled in world space along the far
// rays. A few sparse angular outcrops break the softer second horizon.
static U pigment(U haze,U red,U amber){
 U keys[]={haze,red,amber};
 return tint(keys[firstLight],keys[secondLight],progress);
}
static U sandLit,sandLee,dustHue;
static void sky(void){
 sandLit=pigment(0xf5d7a6,0xa93910,0xcb601b);
 sandLee=pigment(0xc5a980,0x640f07,0x79270d);
 dustHue=pigment(0xffdfad,0xd55e21,0xf08028);
 U zen=tint(skyA,pigment(0x918f94,0x611807,0x97340c),.75f);
 U middle=tint(stops[firstLight].rise,stops[secondLight].rise,progress);
 int top=clamp(hor+H*.23f,0,H);
 if(!top)return;
 float scale=minf(H,W*1.53f);
 for(int y=0;y<top;y++){
  float alt=(hor-y)/scale;
  U col=tint(middle,zen,ss(.02f,.52f,alt));
  col=tint(col,skyB,ss(.19f,0,alt));
  for(int x=0;x<W;x++)pix[x+y*W]=col;
 }
 // A setting solar disc is only visible through a break in the haze.
 float sink=ss(7,22,skyTime)*ss(47,37,skyTime);
 if(sink>0){
  V p=add(cam,v(-135,0,420));
  S a=project(p);
  float radius=F*.093f;
  a.y=hor+radius*(1.37f-.93f*sink);
  U edge=tint(pen,skyB,.25f);
  for(int y=maxf(0,a.y-radius-1);y<minf(top,a.y+radius+1);y++){
   for(int x=maxf(0,a.x-radius-1);x<minf(W,a.x+radius+1);x++){
    float w=radius-len(x+.5f-a.x,y+.5f-a.y);
    if(w<-.5f)continue;
    pix[x+y*W]=tint(pix[x+y*W],tint(edge,0xf3844d,sat(w+.05f)),sat(w+.5f)*ss(.12f,.65f,sink));
   }
  }
 }
 for(int layer=0;layer<3;layer++){
  float span=F*(.052f-.011f*layer);
  U c=tint(fog,sandLee,.27f+.17f*layer);
  U border=tint(pen,fog,.43f-.065f*layer);
  for(int x=0;x<W;x++){
   float off=(x-mid)/F;
   float rx=sa+ca*off,rz=ca-sa*off;
   float r=1.f/(385-layer*69);
   float u=rx+cam.x*r,vv=rz+cam.z*r;
   float p=noise(3.82f*u+13*layer,4*vv);
   float b=noise(12*u,11*vv+15*layer);
   float crag=layer?0:ss(.53f,.89f,b)*(.42f+.58f*noise(71*u,57*vv));
   float h=hor-span*(p+.35f*b+.09f+crag)+layer*.008f*F;
   int j=clamp(fl(h),0,top);
   if(j<top)pix[x+W*j]=tint(border,pix[x+W*j],fract(h));
   if(j+1<top)pix[x+W*(j+1)]=tint(c,border,fract(h));
   for(int y=j+2;y<top;y++)pix[x+W*y]=c;
  }
 }
}
