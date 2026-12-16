// Reconstruct the surface front to back. Adjacent samples bound a vertical
// span, with an independent depth for every visible grain of sand.
static float swell(float x,float z){
 float h=0;if(mode==DEAD)return 0;
 if(life>0&&absf(z-lure.z)<10){
  float d=len(x-lure.x,z-lure.z);
  h+=.11f*maxf(0,1-d*.11f)*sine(d*4+life*22);
 }
 if(beast.alpha>0&&absf(z-beast.p.z)<22){
  float dx=x-beast.p.x,dz=z-beast.p.z;
  float a=dx*beast.dir.x+dz*beast.dir.z;
  float b=dx*beast.dir.z-dz*beast.dir.x;
  float d=len(a<0?a*.27f:a,b);
  float submergence=beast.state==BREACH?ss(.33f,0,beast.age):1;
  h+=beast.alpha*submergence*(1.6f*ss(5,0,d)+.2f*sine(d*2-time*8)*ss(8,2,d))*ss(-20,-5,a);
 }
 if(beast.state==BREACH&&beast.age<1.48f){
  float d=len(x-impact.x,z-impact.z);
  float trail=hitRadius+21*(beast.age-.074f)-d;
  float front=ss(-1.35f,0,trail)*ss(5,0,trail)*ss(hitRadius+12,hitRadius,d);
  h+=front*(.39f+.24f*cs(2.5f*trail));
  // The high crown stays inside the mouth. Wider oscillations travel
  // through the surrounding sand, dissipating at the edge of the wake.
  float amplitude=.76f*ss(6.71f,3.5f,d)+.195f*ss(14,5,d);
  h+=ss(1.45f,.2f,beast.age)*amplitude*(sine(d*2.31f-beast.age*13)+1);
 }
 return h;
}
static V onSand(V p){
 float height=p.y-field(p.x,p.z),h=maxf(.01f,height);
 for(int n=0;n<3;n++)h=mix(h,maxf(.02f,p.y-field(p.x-lipX*h,p.z-lipZ*h)),.66f);
 V a=land(p.x-lipX*h,p.z-lipZ*h);a.y+=swell(a.x,a.z);return a;
}
typedef struct {S p;float edge,stone;} Bed;
static U litRamp[256],leeRamp[256],bedRamp[256];
// Interpolate form and light in perspective on the native dune mesh.
// A single hard transition describes the lee face. The silhouette gets
// its own pen farther down the pipe, shared with the dust and stone.
static void slopeTri(Bed a,Bed b,Bed c){
 if(minf(a.p.z,minf(b.p.z,c.p.z))<.16f)return;
 if(a.p.y>b.p.y){Bed q=a;a=b;b=q;}if(b.p.y>c.p.y){Bed q=b;b=c;c=q;}if(a.p.y>b.p.y){Bed q=a;a=b;b=q;}
 int lo=maxf(0,fl(a.p.y+.5f)),hi=minf(H,fl(c.p.y+.5f));
 if(lo>=hi||maxf(a.p.x,maxf(b.p.x,c.p.x))<0||minf(a.p.x,minf(b.p.x,c.p.x))>=W)return;
 float ax=a.p.x,ay=a.p.y;
 float bx=b.p.x-ax,by=b.p.y-ay,cx=c.p.x-ax,cy=c.p.y-ay;
 float det=bx*cy-cx*by;
 if(absf(det)<.0001f)return;
 float iz=1.f/a.p.z,jz=1.f/b.p.z,kz=1.f/c.p.z;
 V p=v(iz,iz*a.edge,iz*a.stone);
 V ab=sub(v(jz,jz*b.edge,jz*b.stone),p),ac=sub(v(kz,kz*c.edge,kz*c.stone),p);
 V dx=mul(sub(mul(ab,cy),mul(ac,by)),1/det);
 V dy=mul(sub(mul(ac,bx),mul(ab,cx)),1/det);
 float m=cx/cy,n=bx/maxf(.000001f,by),l=(cx-bx)/maxf(.000001f,cy-by);
 for(int j=lo;j<hi;j++){
  float y=j+.5f-ay;
  float x1=ax+m*y,x2=y<by?ax+n*y:b.p.x+l*(y-by);
  int start=maxf(0,fl(minf(x1,x2)+.5f)),end=minf(W,fl(maxf(x1,x2)+.5f));
  V t=add(p,add(mul(dx,start+.5f-ax),mul(dy,y)));
  for(int i=j*W+start;i<j*W+end;i++,t=add(t,dx)){
   if(dep[i]*t.x<=1)continue;
   float z=1/t.x;int k=(int)minf(255,z*1.53f);
   B id=t.z>0?FLOOR:t.y>0?DUNE:LEE;
   pix[i]=id==DUNE?litRamp[k]:id==LEE?leeRamp[k]:bedRamp[k];
   kind[i]=id;dep[i]=z;
  }
 }
}
static void ground(void){
 for(int i=0;i<256;i++){
  float t=i/255.f,haze=ss(.04f,1,t)*.62f+paleDay*.18f*ss(.05f,.62f,t);
  litRamp[i]=tint(sandLit,fog,haze);
  leeRamp[i]=tint(sandLee,fog,haze);
  bedRamp[i]=tint(cutStone,fog,haze);
 }
 int reach=sp>.75f?68:165;
 int x0=maxf(1,(int)(cam.x+OX)-reach),x1=minf(MX-2,(int)(cam.x+OX)+reach);
 int z0=maxf(1,(int)(cam.z+OZ)-reach),z1=minf(MZ-2,(int)(cam.z+OZ)+reach);
 Bed rows[2][MX];
 float view=maxf(mid,W-mid)/F;
 for(int j=z0;j<=z1;j++){
  Bed *row=rows[j&1],*prev=rows[1-(j&1)];
  int zi=j-OZ;
  float dz=zi-cam.z;
  for(int x=x0;x<=x1;x++){
   int xi=x-OX;float dx=xi-cam.x;
   float depth=dx*sa+dz*ca,lateral=dx*ca-dz*sa;
   int k=j*MX+x;float y=elev[k];
   float forward=depth*cp+sp*(cam.y-y);
   if(forward< -3||forward>161||absf(lateral)>maxf(0,forward)*view+5){
    row[x].p.z=-1;continue;
   }
   float h=swell(xi,zi);y+=h;
   S q=project(v(xi,y,zi));
   float edge=.463f-.78f*(elev[k+1]-elev[k-1])-.54f*(elev[k+MX]-elev[k-MX]);
   edge-=occluded[k]*.00112f+shade[k]*.0045f;
   if(h>.003f)edge+=1.7f*(h-swell(xi+.74f,zi+.54f));
   row[x]=(Bed){q,edge,solid[k]-134.f};
   if(j==z0||x==x0)continue;
   Bed a=prev[x-1],b=prev[x],c=row[x],d=row[x-1];
   if(minf(a.p.z,minf(b.p.z,d.p.z))<0)continue;
   slopeTri(a,b,c);slopeTri(c,d,a);
  }
 }
}
