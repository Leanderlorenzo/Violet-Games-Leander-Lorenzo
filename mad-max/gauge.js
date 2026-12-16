// One indexed mesh, built once. Depth-tested in front of the convoy before
// the common contour and grain pass, without an image atlas or a second canvas.
import { T, Build, TAU, clamp, cos, sin, min, max, exp, rng, mesh } from './core.js'

function ironwork() {
  const b = new Build()
  const coal = 0x211b20,
    oxide = 0x683a28,
    steel = 0x9a8264,
    edge = 0xf1d59f
  const point = (a, z) => [a[0], a[1], z]
  // Chamfer each piece. The sun catches the upper and left bevels.
  function plate(outline, z, color, bevel = 1, kind = 0) {
    let x = 0,
      y = 0
    for (const [u, v] of outline) {
      x += u
      y += v
    }
    x /= outline.length
    y /= outline.length
    const rim = outline.map(([u, v]) => [
      u - bevel * clamp((u - x) * 0.5, -1, 1),
      v - bevel * clamp((v - y) * 0.5, -1, 1),
      z + bevel * 0.63,
    ])
    for (let i = 0; i < outline.length; i++) {
      const j = (i + 1) % outline.length
      const p = outline[i],
        q = outline[j],
        dx = q[0] - p[0],
        dy = q[1] - p[1]
      const light = 0.93 - (dy * 0.28 + dx * 0.52) / (Math.hypot(dx, dy) || 1)
      b.q(point(p, z), point(q, z), rim[j], rim[i], color, kind, light, light)
      b.tri([x, y, z + bevel * 0.63], rim[i], rim[j], color, kind)
    }
  }
  const bar = (left, right, bottom, top, lean = 0) => [
    [left, bottom],
    [right, bottom],
    [right + lean, top],
    [left + lean, top],
  ]
  function boss(x, y, r, z) {
    b.tube([x, y, z], [x, y, z + 0.4], r * 1.23, r * 1.2, coal, 0, 8)
    b.tube([x, y, z + 0.4], [x, y, z + 1.2], r, r * 0.74, steel, 0, 6)
    b.tube([x, y + 0.18 * r, z + 1.2], [x, y + 0.18 * r, z + 1.3], r * 0.52, r * 0.52, edge, 0, 5)
  }
  // Rusted box channel with a recessed dark bed and bolted end clamp.
  plate(
    [
      [14, -13],
      [205, -13],
      [214, -10],
      [223, 9],
      [220, 13],
      [20, 13],
    ],
    0,
    coal,
    2,
  )
  plate(
    [
      [25, -10.8],
      [211, -10.8],
      [220, 10.9],
      [26, 10.9],
    ],
    1.5,
    oxide,
    1.1,
  )
  plate(bar(22, 205, -8.8, 8.8, 7), 2.3, 0x271b1a, 1)
  plate(bar(23, 214, 9, 11.8, 1), 3.1, steel, 0.7)
  plate(bar(23, 206, -11.7, -9, 1), 3.1, 0x6d5542, 0.75)
  plate(bar(203, 211, -11.6, 11.8, 9), 4, 0xb59870, 1.7)
  boss(213.8, 6.2, 1.62, 5.2)
  boss(209.2, -5.7, 1.58, 5.2)
  for (let i = 0; i < 10; i++) {
    const x = 34 + i * 16.6
    plate(bar(x, x + 15.4, -7.1, 7.15, 5.75), 3.1, 0xff672b, 1.15, 1)
  }
  // Weld beads, clamp seams and wear along the rails.
  const random = rng(2718)
  for (const s of [-1, 1]) {
    for (let i = 0; i < 27; i++) {
      const x = 38 + random() * 160,
        y = s * (10 + 1.1 * random())
      b.tri([x, y, 3.97], [x + 1.7 + random() * 3.7, y, 3.97], [x + 1.4, y + 0.77, 3.97], i % 3 ? coal : edge)
    }
    for (const x of [42, 117, 198]) {
      plate(bar(x, x + 6, s * 10 - 2, s * 10 + 2, 1), 4.1, 0x776452, 0.63)
      boss(x + 3.6, s * 10, 1.25, 4.6)
    }
  }
  // Cast toothed collar and a worn enamel cross. All parts have real depth.
  const ring = (r, z, color) => b.tube([20, 0, z], [20, 0, z + 0.76], r, r - 0.64, color, 0, 18)
  ring(17.7, 4.6, coal)
  for (let j = 0; j < 12; j++) {
    const a = (j * TAU) / 12
    plate(
      [
        [14, -3.5],
        [19.6, -2.25],
        [19.6, 2.25],
        [14, 3.5],
      ].map(([u, v]) => [20 + u * cos(a) - v * sin(a), u * sin(a) + v * cos(a)]),
      5.3,
      j % 3 === 1 ? 0x655249 : 0x79634f,
      1.1,
    )
  }
  ring(16.4, 6.3, 0xc4a172)
  ring(14.6, 7.1, coal)
  ring(12.2, 7.9, 0x752416)
  ring(11.6, 8.7, 0xb7371d)
  for (const a of [0.7, 2.39, 3.84, 5.52]) boss(20 + 13.9 * cos(a), 13.9 * sin(a), 1.28, 8.2)
  plate(bar(17, 23, -9.2, 9.2, 0.3), 10, 0xffefd2, 0.63, 2)
  plate(bar(11.1, 29, -3.1, 3.1, 0.1), 10.4, 0xffefd2, 0.65, 2)
  return b.geo()
}

const vertexShader = `
attribute vec3 tint;
attribute float kind;
varying vec3 metal;
varying vec2 pos;
varying float part;
void main(){
  pos=position.xy;
  metal=tint;
  part=kind;
  gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.0);
}`
const fragmentShader = `
uniform float life, trail, blow, repair, alarm;
varying vec3 metal;
varying vec2 pos;
varying float part;
float hash(vec2 p){
  vec3 q=fract(vec3(p.xyx)*vec3(.1163,.1027,.0973));
  q+=dot(q,q.yzx+19.19);
  return fract((q.x+q.y)*q.z);
}
void main(){
  float p=pos.x-.404*pos.y;
  float x=clamp((p-36.9)/164.8,0.,1.);
  float fleck=hash(floor(pos*1.36));
  float scuff=hash(floor(vec2(.28*p,1.4*pos.y)));
  vec3 col=metal;
  if(part>.5 && part<1.5){
    float h=clamp(.5+.07*pos.y,0.,1.);
    float live=1.-smoothstep(life-.003,life+.003,x);
    vec3 fire=mix(vec3(.96,.14,.052),vec3(1.,.57,.105),x*.90);
    fire=mix(fire,vec3(1.,.046,.024),alarm*.92);
    fire*=.79+.31*h;
    fire+=vec3(.19,.22,.14)*smoothstep(.73,.88,h);
    fire+=vec3(.28,.23,.17)*exp(-abs(pos.y-3.6)*2.1);
    fire+=blow*vec3(.21,.18,.08)*exp(-abs(life-x)*11.);
    fire+=vec3(.46,.57,.32)*repair*exp(-abs(life-x)*8.);
    vec3 spent=vec3(.214,.163,.161)*(.73+.36*h);
    vec3 ghost=mix(spent,vec3(1.,.85,.51),smoothstep(.0,.006,trail-x));
    col=mix(ghost,fire,live)*metal.r;
  }else if(part>1.5){
    col+=vec3(.23,.12,.06)*alarm;
  }else{
    col+=vec3(.29,.048,.014)*max(alarm*.86,blow);
    col*=.91+.14*scuff;
  }
  col*=.93+.12*fleck;
  if(fleck>.962 && scuff<.48) col*=.49;
  gl_FragColor=vec4(col,.36);
}`
export function gauge(node) {
  const group = new T.Scene()
  const lens = new T.OrthographicCamera(-1, 1, 1, -1, 0.1, 1000)
  lens.position.z = 34
  const uniforms = {}
  for (const name of ['life', 'trail', 'blow', 'alarm', 'repair']) uniforms[name] = { value: 0 }
  const dial = mesh(
    ironwork(),
    group,
    new T.ShaderMaterial({ uniforms, vertexShader, fragmentShader, side: T.DoubleSide }),
  )
  const quiet = matchMedia('(prefers-reduced-motion: reduce)')
  let dirty = true,
    last = 0,
    hold = 0,
    percent = 100
  const resize = () => {
    dirty = true
  }
  window.addEventListener('resize', resize)
  new ResizeObserver(resize).observe(node)
  return {
    reset() {
      node.hidden = true
      node.setAttribute('aria-valuenow', '100')
      uniforms.life.value = uniforms.trail.value = 1
      percent = 100
      last = hold = 0
      dirty = true
    },
    update(h, time, damage, heal) {
      if (node.hidden) node.hidden = false
      const dt = max(time - last, 0)
      const u = uniforms
      if (u.life.value - h > 0.002) hold = time + 0.18
      last = time
      u.life.value = h
      if (quiet.matches || h > u.trail.value) u.trail.value = h
      else if (time > hold) u.trail.value = h + (u.trail.value - h) * exp(-dt * 9)
      u.blow.value = quiet.matches ? 0 : exp(-max(0, time - damage) * 12)
      u.repair.value = exp(-max(0, time - heal) * 3)
      u.alarm.value = clamp((0.34 - h) * 8) * (quiet.matches ? 0.86 : 0.71 + 0.27 * cos(8 * time))
      dial.position.y = quiet.matches ? 0 : 1.4 * u.blow.value * sin((time - damage) * 56)
      const next = Math.ceil(h * 100)
      if (next !== percent) {
        percent = next
        node.setAttribute('aria-valuenow', String(next))
      }
    },
    render(renderer) {
      if (dirty) {
        const r = node.getBoundingClientRect()
        const c = renderer.domElement.getBoundingClientRect()
        if (!r.width || !c.height) return
        const scale = 224 / r.width
        lens.left = (c.left - r.left) * scale
        lens.right = lens.left + c.width * scale
        lens.top = (r.top - c.top + r.height / 2) * scale
        lens.bottom = lens.top - c.height * scale
        lens.updateProjectionMatrix()
        dirty = false
      }
      renderer.render(group, lens)
    },
  }
}
