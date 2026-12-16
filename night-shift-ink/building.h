// Register physical footprints and their bespoke architectural assemblies together.
#define LIT 0x8000000
enum {RIM,SPINE,DOCK,POST,CARGO,TOWER,ROUND,GENERATOR,TUBE,SLAB,TREES,CHAIR,GLASS,DESK,FILES,SERVER,MAP};
static int prop[240];
static void tag(int k){prop[nr-1]=k;}
static void wall(int v,float line,float l,float r,float h,int win){
 if(r<=l+.002f)return;
 block(v?line:(l+r)*.5f,v?(l+r)*.5f:line,v?.22f:r-l,v?r-l:.22f,1);tag(SPINE);
}
static void partition(int v,float line,float a,float b,float u,float h){
 if(u<=a||u>=b){wall(v,line,a,b,h,0);return;}
 wall(v,line,a,u-.94f,h,0);wall(v,line,u+.94f,b,h,0);
 doors[countDoors++]=(Door){v?P(line,u):P(u,line),0,0,v};
 block(v?line-.68f:u+.94f,v?u+.94f:line-.68f,v?1.32f:.12f,v?.12f:1.32f,1);tag(POST);
}
static void plant(float x,float z,float s,int outside){block(x,z,.59f,.59f,0);tag(TREES);}
static void seat(float x,float z,float w,U c,int i){block(x,z,w,.863f,0);tag(CHAIR);}
static void desk(float x,float z,float w,int pc){block(x,z,w,.96f,0);tag(pc?DESK:GLASS);}
static void shelf(float x,float z,int n,int t){for(int i=0;i<n;i++){block(x+.84f*(i+.5f-n*.5f),z,.84f,.57f,1);tag(FILES);}}
static void motor(float x,float z,float w,float d){block(x,z,w,d,1);tag(GENERATOR);}
static void antenna(float x,float z){block(x,z,.72f,.78f,1);tag(TOWER);}
static void crate(float x,float z,float w,float d,float h,int t){block(x,z,w,d,h>=1.13f);tag(t?CARGO:SLAB);}
static void drums(float x,float z,int n){for(int i=0;i<n;i++){block(x+.772f*i,z,.69f,.69f,0);tag(ROUND);}}
static void tank(float x,float z,float r){block(x,z,r*1.94f,r*1.94f,1);tag(ROUND);}
static void pipes(int side,float u,float a,float b){
 for(float v=a;v<b;v+=1.5f){
  float w=min(b-v,1.5f),m=v+.5f*w;
  block(side?u:m,side?m:u,side?.26f:w,side?w:.26f,0);tag(TUBE);
 }
}
static void rack(float x,float z,int n){for(int i=0;i<n;i++){block(x+i*.932f,z,.92f,.98f,1);tag(SERVER);}}
static void rug(float x,float z,float w,float d){}
static void cabin(float x){block(x,1.15f,2.74f,2.31f,1);tag(DOCK);}
static void underlay(void){
 memset(prop,0,sizeof prop);
 for(int i=0;i<4;i++){
  int v=i&1;float e=i<2?0:v?spanX:spanZ;
  float length=v?spanZ:spanX;
  block(v?e:length/2,v?length/2:e,v?.3f:length,v?length:.3f,1);
 }
}
// Air, painted steel, terrazzo and light for each elevation.
typedef struct{U high,low,paving,shade,wall,metal,air,trim;} Palette;
static Palette paper;
static const Palette palettes[]={
 {0x18254a,0xc59fa6,0x45475b,0x161426,0x69788d,0x38344c,0x575270,0xffb227},
 {0x16162a,0x252139,0x504350,0x191323,0x809596,0x423348,0x483c60,0xe4ac70},
 {0x121324,0x281929,0x4c3a3f,0x180f1f,0x9c756b,0x403349,0x543342,0xf49c34},
 {0x0b1425,0x1a2b38,0x303b4d,0x100f20,0x568085,0x323348,0x274256,0xf67a42},
 {0x0f1022,0x241c35,0x37344b,0x0c0b18,0x666387,0x353047,0x422746,0xe65842}
};
static void sculpt(void){
 paper=palettes[level];
 if(level==LAST)tag(MAP);
}
#include "plans.h"
