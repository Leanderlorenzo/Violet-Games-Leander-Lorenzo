static float accumulator,camY,tracking,swoop,craneUp,glide,ridgePitch;
void size(int x,int y){W=(int)clamp(x,240,MAXW);H=(int)clamp(y,212,minf(MAXH,PIXEL_CAP/W));}
void insets(int l,int t,int r,int b,int app){
 padL=clamp(l,0,W/5);padR=clamp(r,0,W/5);
 padT=clamp(t,0,H/7);padB=clamp(b,0,H/7);embedded=app;}
void boot(int world,int stage,int silence){typeAge=0;typeMode=TITLE;glide=craneUp=ridgePitch=0;muted=silence;bake(world);atmosphere();initSound();start(0);region=stage>=0&&stage<LAST?stage:0;mode=TITLE;draped=0;for(int i=0;i<84;i++)drape(1.f/90);setSun(0);camY=hero.p.y;}
void advance(float dt){
 tickLetters(dt);
 accumulator+=clamp(dt,0,.116f);
 float tick=1.f/90;
 while(accumulator>=tick){
  step(tick);accumulator-=tick;
  if(mode==PAUSE)continue;
  // Rise above descending dunes, drop to the sand for a fast crossing.
  float down=hero.p.y-field(hero.p.x+hero.fwd.x*4,hero.p.z+hero.fwd.z*4);
  float high=ss(.53f,1.82f,down);
  float depart=ss(1,5,dist(hero.p,reef(region)))*ss(23,13,dist(hero.p,reef(region)));
  float overhead=mode==WALK&&beast.state==REST&&!knocked&&!release?
    maxf(ss(.32f,.9f,hero.moving)*high,depart*ss(.25f,.88f,hero.moving)):0;
  // Carry the overhead shot into the sprint, then swing down in
  // time for the first strike. No camera assistance during a chase.
  if(mode==WALK&&!knocked&&!release&&(beast.state==REST||(thumped&&beast.state==SEEK))){
   float lead=beast.state==REST?1:ss(1.52f,.46f,beast.age);
   float run=ss(.36f,.85f,hero.pace);
   overhead=maxf(overhead,lead*run);
  }
  if(time-bootTime<.018f)craneUp=glide=ridgePitch=0;
  // Ease up before a crest crosses the sightline. Sample one stride
  // ahead and use the underlying terrain, ignoring transient waves.
  float hill=0;
  if(mode==WALK&&!release&&beast.state!=RIDE){
   V lead=add(hero.p,mul(hero.vel,.11f));
   float length=8+10*swoop;
   float dx=length*sine(orbit),dz=length*cs(orbit),floor=field(lead.x,lead.z);
   for(int i=1;i<16;i++){
    float u=i/16.f;
    float y=field(lead.x-dx*u,lead.z-dz*u);
    float rise=y-floor-.17f-(1.77f+6.14f*swoop)*u;
    hill=maxf(hill,rise/(length*maxf(.2f,u)));
   }
  }
  float goal=clamp(1.41f*hill,0,.81f);
  ridgePitch=mix(ridgePitch,goal,tick*(goal>ridgePitch?6.2f:2.45f));
  craneUp=mix(craneUp,overhead,tick*(overhead>craneUp?2.18f:1.78f));
  glide=mix(glide,beast.state==RIDE?ss(.55f,1.8f,beast.age):0,tick*3.3f);
  float action=beast.state==LOCK||beast.state==BREACH;
  if(beast.state==SEEK)action=ss(.33f,1.8f,beast.age)*.52f;
  if(beast.state==SINK&&!retreat)action=ss(1.26f,0,beast.age);
  if(beast.state==RIDE)action=ss(1.19f,.71f,beast.age);
  if((beast.state==LOCK&&!locationKnown())||(inStorm()&&beast.state==SEEK))action*=.42f;
  float distance=(beast.state==SEEK?beast.tgt.z:impact.z);
  focusDist=mix(focusDist,action>0?clamp(hero.p.z-distance,0,23):0,tick*5);
  // For a rear strike, arc out to the flank. Latch the side once so
  // crossing the thumper line cannot flip the camera during a fall.
  float aim=0;
  if((beast.state==LOCK||beast.state==BREACH)&&mode!=DEAD){
   float x=impact.x-hero.p.x,behind=hero.p.z-impact.z;
   if(!orbitSide&&behind>1.1f)orbitSide=x<0?-1:1;
   float rear=ss(.37f,.939f,behind/maxf(1,dist(hero.p,impact)));
   float near=ss(17,5,behind);
   aim=orbitSide*rear*(.35f+.56f*near);
   if(beast.state==LOCK)aim*=!locationKnown()?0:ss(0,.82f,beast.age);
   if(beast.state==BREACH)aim*=1-.23f*ss(1.22f,1.87f,beast.age);
  }
  // Look through the turn so the waypoint moves across the rider's
  // heading as the worm banks. Unwind on the glide down to stone.
  if(beast.state==RIDE){
   float follow=rideYaw*(1+.20f*rideYaw*rideYaw);
   float arc=autoRide?(1.43f-.41f*portraitMix())*sine(.88f*beast.age-.73f):.31f*sine(beast.age*1.4f);
   // Hold the oblique view through takeoff until the shoulders
   // pass under the rider, then come around into the turn.
   float frame=ss(.55f,1.57f,beast.age)*(follow+arc*ss(13,34,dist(hero.p,target)));
   aim=mix(orbit,frame,ss(.26f,.51f,beast.age));
  }else if(mode==WALK&&beast.state==REST)aim=-(.35f+.43f*hero.pace)*craneUp+.16f*hero.fwd.x;

  // Keep the flank until the arch is submerged. Unwinding on
  // impact moves the camera straight through the descending body.
  if(beast.state==SINK&&!retreat&&beast.age<.48f)aim=orbit;
  orbit=mix(orbit,aim,(beast.state==RIDE?4.9f:aim==0?2.72f:6.9f)*tick);
  if(absf(orbit)<.001f)orbit=0;
  swoop=mix(swoop,action,4*tick);
  camY=mix(camY,hero.p.y+.54f*footLift,(release>0?15:hero.ride>0?6:10)*tick);
  if(absf(camY-hero.p.y)>8||time-bootTime<.015f)camY=hero.p.y;
  tracking=mix(tracking,hero.vel.x*.114f+hero.ride*hero.fwd.x*.24f,4*tick);
 }
}
U *pixels(void){
 for(int i=0;i<W*H;i++){dep[i]=999;pix[i]=0x37251b;kind[i]=AIR;}
 float tall=portraitMix();
 cp=1;sp=0;
 float intro=mode==TITLE?1:ss(1.22f,0,time-bootTime);
 float aboard=beast.state==RIDE?1-boarding:hero.ride;
 float catchUp=beast.state==RIDE?ss(1.31f,.58f,beast.age):0;
 float fold=plantingPose();
 float crane=swoop*maxf(1-aboard,catchUp)*(1-fold*.86f);
 float boom=shockPower*(beast.state==BREACH?ss(0,.18f,beast.age)*ss(.72f,.34f,beast.age):0);
 crane*=1-.932f*fallZoom;float reach=focusDist*crane;
 aboard*=1-catchUp;
 ca=cs(orbit);sa=sine(orbit);
 F=H*(1.03f-.06f*hero.pace-.145f*glide);mid=W*.50f;
 // A tall screen reveals more foreground. Widen the field of view at a
 // breach so a sidelong dodge and the point of impact stay in frame.
 F=minf(F,W*(1.34f-.22f*intro-.337f*crane-.21f*aboard));
 if(crane>0&&!(beast.state==LOCK&&!locationKnown())&&beast.state>=LOCK&&!retreat&&mode!=DEAD){
  float push=clamp(((impact.x-hero.p.x)*ca-(impact.z-hero.p.z)*sa)*1.12f,-8,8);
  mid-=crane*minf(H,W*.77f)*(.025f*push);
 }
 hor=H*(.455f-.013f*intro-.096f*crane-.069f*aboard-.043f*catchUp*(1-boarding));
 hor+=tall*H*(.045f+.06f*crane+.06f*aboard);
 V p=hero.p;
 // Open the horizon once the rider has taken the lines, leaving
 // a little more room in front of the direction of travel.
 float sweep=glide*aboard;
 hor+=H*(.117f-.033f*tall)*sweep;
 mid-=W*.097f*(1-.6f*tall)*sweep*sa;
 float zoom=2.44f*sine(PI*release)+5.60f-1.45f*intro-.93f*fold-.45f*fallZoom+12.7f*crane+4.4f*aboard+reach*.91f;
 // Keep the far jaw in view as it rolls down the lee slope. Only
 // retreat when it would otherwise pass the near edge of the lens.
 float arc=beast.state==BREACH?ss(.31f,1.83f,beast.age):
           beast.state==SINK&&!retreat?ss(.91f,.08f,beast.age)*ss(.31f,1.83f,ridePhase):
           beast.state==RIDE?ss(.64f,0,beast.age)*ss(.31f,1.83f,ridePhase):0;
 float dolly=arc*ss(1,10,focusDist)*crane;
 zoom+=dolly*(9.8f+4.62f*tall);
 zoom+=intro*.66f+(1-intro)*(1-crane)*(2.75f+4.67f*glide)*(1-.36f*tall);
 float jitter=shake*(.61f+.39f*sine(31*time));
 float vibration=(shake+.38f*stumble)*H;
 mid+=vibration*(.007f*cs(time*52)+.0036f*cs(time*85));
 hor+=vibration*(.0098f*sine(time*62)+.004f*cs(time*92));
 hor-=H*(.062f*fold+.143f*fallZoom);
 hor-=H*.119f*boom;
 cam=v(p.x+.88f*(1-tall)*(1-intro)*(1-crane)*(1-aboard)+intro*(1.04f-.49f*tall)+tracking*(1-.28f*tall)+.32f*fold*handSide+.056f*jitter*cs(46*time),camY+2.045f+dolly*2.63f+zoom*.142f*boom+fallZoom*.56f-.174f*intro-.16f*fold+6.51f*crane+2.07f*aboard+reach*.067f+.057f*jitter*sine(time*74)+.017f*hero.moving*sine(hero.stride*2),p.z-zoom);
 cam.y-=glide*(1.46f+.46f*cs(time*1.4f));
 if(orbit!=0){
  float x=cam.x-p.x;
  cam.x=p.x+x*ca-zoom*sa;
  cam.z=p.z-x*sa-zoom*ca;
 }
 if(mode==DEAD){ca=1;sa=0;cam.y=field(impact.x,impact.z)+4.65f;cam.z=impact.z-10;cam.x=impact.x;hor=H*.44f;zoom=10;}
 // Sight the whole ray to the walker. On a steep lee slope a
 // foreground crest can hide the walker even with a clear lens.
 float clearance=0;
 for(int i=1;i<=26&&(mode==WALK||mode==PAUSE)&&beast.state!=RIDE&&!release;i++){
  float u=i/29.f;
  V q=lerp(cam,p,u);
  float floor=field(q.x,q.z);
  float shortfall=floor+.26f-q.y-.45f*u;
  clearance=maxf(clearance,shortfall/maxf(.22f,1-u));
 }
 for(int i=1;i<7&&mode!=DEAD;i++){
  float x=cam.x+(p.x-cam.x)*i/7,z=mix(cam.z,p.z,i/7.f);
  cam.y=maxf(cam.y,field(x,z)+.43f+.245f*i);
 }
 if(mode==WALK&&(release>0||knocked)){
  // Stay centred through the descent, even over a steep slip face.
  float feet=hor+F*(cam.y-p.y-footLift)/zoom;
  hor-=clamp(feet-H*.795f,0,H*.36f);
 }else if(mode==WALK&&crane<.4f&&aboard<.01f){
  float feet=hor+F*(cam.y-p.y)/zoom;
  hor-=clamp(feet-H*.884f,0,H*.114f);
 }
 // Fit the approaching mouth and the feet together. This move is
 // gated by the reveal to avoid giving the strike away inside a storm.
 if(mode!=DEAD&&!retreat&&((beast.state==LOCK&&locationKnown())||beast.state==BREACH||beast.state==RIDE||beast.state==SINK)){
  float action=beast.state==LOCK?ss(0,.69f,beast.age-lockSpan+warningSpan):
   beast.state==RIDE?ss(.95f,.12f,beast.age):
   beast.state==SINK?ss(.96f,.04f,beast.age):1;
  action*=1-fallZoom;
  V dir=beast.state==LOCK?breachAxis():strikeDir;
  float length=beast.state==BREACH?clamp(beast.age,.72f,1.79f):beast.state==RIDE?ridePhase:beast.state==SINK?minf(ridePhase,1.79f):.72f;
  V head=add(impact,mul(dir,8.76f*length));
  float z=depthOf(head);
  if(action>0){
   z=maxf(z,4.4f);
   float center=lateral(hero.p)/maxf(1,depthOf(hero.p));
   float diff=lateral(head)/z-center;
   float radius=4.25f/z;
   float fit=minf(F,maxf(.557f*W,W*.71f/(absf(diff)+radius)));
   float change=ss(.24f,.49f,F*(absf(diff)+radius)/W);
   float bias=clamp(-diff*.46f*fit,-.245f*W,.245f*W);
   mid=mix(mid,W*.50f+bias-center*fit,action*change);
   F=mix(F,fit,action*change);
  }
 }
 if(tall>0&&mode!=DEAD){
  // Follow the player through a rear strike and the arc onto the back.
  float eye=project(add(hero.p,v(0,footLift,0))).x;
  mid+=clamp(eye,W*.245f,W*.755f)-eye;
 }
 if((craneUp>.001f||fallZoom>.001f||clearance>.01f||ridgePitch>.001f)&&mode!=DEAD){
  // Pitch about the player, with a true camera-space depth for the
  // high shots. Move out on the arc before reaching the top.
  float w=maxf(ease(craneUp),.63f*ease(fallZoom));
  w=maxf(w,maxf(ridgePitch,clamp(1.15f*clearance/zoom,0,.83f)));
  float pitch=1.14f*w,rad=zoom+.22f*w;
  cp=cs(pitch);sp=sine(pitch);
  float pull=cp*rad;
  cam.x+=sa*(zoom-pull);cam.z+=ca*(zoom-pull);
  float h=cam.y-p.y;
  cam.y+=rad*sp;
  hor+=w*(H*.662f-hor)-F*(rad*sp+w*h)/(cp*(rad+h*sp));
 }
 U simulationSeed=seed;
 light();pigments();sky();ground();pebbles();
 paint=CRAG;stones();
 int mounted=beast.state==RIDE&&boarding<.06f;
 if(!mounted)figureLight();
 paint=CHIP;tracks();paint=HIDE;worm();
 if(mounted)figureLight();
 inkContours();motes();squall();ui();
 seed=simulationSeed;
 for(int k=0;k<W*H;k++){
 U a=pix[k];
 if(flash>.01f&&mode==WALK)a=tint(a,sun,flash*.13f);
#ifdef PHONE
 pix[k]=a|0xff000000;
#else
 pix[k]=0xff000000|rgb(BL(a),G(a),R(a));
#endif
 }
 return pix;
}
int status(int k){
 switch(k){
  case 0:return mode;case 1:return region==LAST?0:region;case 2:return muted;
  case 3:return routeSeed;case 4:return beast.state;case 5:return (int)distance;
  case 6:return canRide();case 7:return (int)(hero.noise*100);
  case 8:return (int)(hero.p.x*100);case 9:return (int)(hero.p.z*100);
  case 10:return safe;case 11:return rideCount;case 12:return steps;
  case 13:return (int)(storm*100);case 14:return knocked;case 15:return (int)(plantTime*1000);
  case 16:return shockCount;case 17:return castMiss;case 18:return throws;
  case 19:return (int)(100*gripLeft);case 20:return (int)(100*rideYaw);
  case 21:return beast.state==RIDE&&autoRide;case 22:return (int)(100*rein);case 23:return (int)(100*bank);
  case 24:return locationKnown();case 25:return (int)(100*equipment);case 26:return exitRequested;case 27:return held;case 28:return typeAge<1.30f;
  default:return 0;
 }
}
void touchMode(int v){touchUI=v;}
