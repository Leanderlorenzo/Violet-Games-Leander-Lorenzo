static void smallWave(V pos,float r,float power){
 V a=add(pos,P(r,0));
 for(int n=1;n<=12;n++){
  V p=add(pos,mul(dir(n*(TAU/12)),r));
  if(n%4)line3(a,.04f,p,.04f,0xcce6ed,power,1);
  a=p;
 }
}
static void footSplash(Fragment f,int id){
 if(f.age>=.439f)return;
 float t=f.age/.44f;
 smallWave(flat(f.p),(.17f+f.size.x)*root(t),.53f*(1-t));
 if(t>.72f)return;
 for(int j=0;j<4;j++){
  V pos=add(flat(f.p),mul(dir(j*2.41f+id),t*.26f));
  float h=.036f+.09f*sn(t*4.36f);
  line3(pos,h,pos,h+.029f,0xebfaff,.8f*(1-t),1);
 }
}
static void weather(void){
 float t=cel();
 if(!level&&mode!=UP){
  for(int i=0;i<622;i++){
   U g=salt(i+12);
   float a=fraction(t*(1.54f+grain(g+56)*.45f)+grain(g+33));
   V p=P(31*grain(g)-3+a*1.3f,23*grain(g+14)-3+a*.215f);
   float h=6.2f-6.52f*a,sz=.073f+.181f*grain(i+7);
   float x=pxh(p,h),y=py(p,h);
   if(x<0||y<0||x>=W||y>=H||h<0)continue;
   int k=(int)y*W+(int)x;
   if(dep[k]>8192+h*magnify(p,h)*2048)continue;
   line3(p,h,add(p,P(sz*.19f,sz*.04f)),h-sz,0xb5dbef,.14f+.32f*grain(g+381),1);
  }
  for(int i=0;i<74;i++){
   U g=salt(i+481);
   V p=P(26*grain(g),18*grain(g+98));
   if(!onstage(p,0))continue;
   float a=fraction(t*1.926f+grain(g+234));
   smallWave(p,.085f*a,.31f*(1-a));
  }
 }
 for(int i=1;i<total;i++){
  Actor*g=people+i;if(g->dead||g->kind!=1)continue;
  Screen p=project(lampsAt[i]);
  float r=clamp(.386f*zoom*magnify(g->p,1),3,64);
  if(p.x<0||p.x>=W||p.y<0||p.y>=H)continue;
  if(dep[(int)p.y*W+(int)p.x]>8310+p.h*2048)continue;
  for(int y=max(0,p.y-r);y<min(H,p.y+r);y++)
  for(int x=max(0,p.x-r);x<min(W,p.x+r);x++){
   float d=(sq(x-p.x)+sq(y-p.y))/sq(r);if(d>1)continue;
   float l=1.3f*sq(1-d)/(1+d*27);
   int k=y*W+x;frame[k]=plus(frame[k],l*179,l*(g->awake?37:139),l*76);
  }
 }
}
