import { T, scene, camera, Build, group, mesh, uni, PI, cos, sin, clamp, exp, max, min } from './core.js'
import { smoke } from './effects.js'
import { flashMesh, strike } from './cels.js'
export function strobes(h) {
  const finish = confirmations()
  const parent = group(h.rider.tip)
  parent.scale.setScalar(1.21)
  // Two shells of embers. Each cluster expands at a different rate
  // after the incandescent centre collapses, even at low refresh rates.
  const sprays = Array.from({ length: 2 }, (_, k) => {
    const b = new Build()
    for (let j = 0; j < 9; j++) {
      const a = j * 2.4 + k * 2.066,
        d = 0.27 + 0.59 * Math.abs(sin(j * 11.27 + k * 4.7))
      const x = cos(a) * d,
        y = sin(a) * d,
        z = -0.36 - 0.126 * (j % 5)
      b.tube(
        [x * 0.69, y * 0.69, z * 0.71],
        [x, y, z],
        0.018 + 0.016 * (j % 2),
        0.003,
        j % 3 === 0 ? 0xffe591 : k === 0 ? 0xff8332 : 0xffbf62,
        40,
        4,
      )
    }
    const m = b.done(parent)
    m.layers.set(3)
    return m
  })
  const core = flashMesh(parent)
  // A segmented white hit marker built out of small beveled prisms in
  // the same world space as the metal chips. The hull occludes it.
  const marker = group(scene)
  // Each notch has a charcoal edge behind the raised white face so it
  // stays legible against orange fire, pale roofs and dark asphalt.
  function blade(length, w, tip) {
    const b = new Build()
    b.tube([0, -0.023, -0.066], [0, length + 0.027, -0.066], w + 0.027, tip + 0.024, 0x150d13, 0, 6)
    b.tube([0, 0, 0], [0, length, 0], w, tip, 0xffffff, 42, 6)
    return b.geo()
  }
  const notch = blade(0.31, 0.044, 0.066),
    point = blade(0.111, 0.068, 0.054)
  const arms = Array.from({ length: 4 }, (_, i) => {
    const piece = mesh(notch, marker),
      tip = mesh(point, marker)
    const a = -PI * 0.25 - i * PI * 0.5
    piece.rotation.z = tip.rotation.z = a
    piece.layers.set(3)
    tip.layers.set(3)
    return { piece, tip, x: -sin(a), y: cos(a) }
  })
  const sight = new T.Vector3()
  let previous = null,
    localX = 0,
    localZ = 0
  const streak = new Build().tube([0, 0, 0], [0, 1, 0], 0.012, 0.056, 0xffb532, 40, 5).done(scene)
  streak.layers.set(3)
  const origin = new T.Vector3(),
    target = new T.Vector3(),
    dir = new T.Vector3(),
    up = new T.Vector3(0, 1, 0)
  let serial = 0,
    tick = 0,
    hitId = -1,
    age = 1
  function reset() {
    finish.reset()
    tick = serial = 0
    hitId = -1
    age = 1
    previous = null
    streak.visible = marker.visible = parent.visible = false
    uni.flare.value.w = uni.strike.value.w = 0
  }
  reset()
  return {
    reset,
    confirm: finish.add,
    draw(dt, s) {
      if (!s) {
        reset()
        return
      }
      finish.draw(dt)
      const a = uni.flare.value,
        b = uni.strike.value
      if (serial !== s.count) {
        serial = s.count
        tick = 0
        h.rider.tip.getWorldPosition(origin)
        if (serial % 3 === 1) smoke(origin.x, origin.y, origin.z, sin(h.a) * h.v * 3, -cos(h.a) * h.v * 3)
      } else tick += dt
      if (hitId !== s.hitId) {
        age = 0
        hitId = s.hitId
      } else age += dt
      a.w = b.w = 0
      const life = s.alternate ? 0.158 : 0.084
      parent.visible = serial > 0 && tick < life
      streak.visible = false
      if (parent.visible) {
        const phase = tick / life
        strike(core, phase, serial)
        core.scale.setScalar((s.alternate ? 1.63 : 1.234) + 0.087 * sin(serial * 12.19))
        for (let j = 0; j < sprays.length; j++) {
          const m = sprays[j],
            u = phase * j * 0.151 + phase
          m.visible = u < 1
          m.rotation.z = serial * 2.17 + j * 1.31 + 0.29 * phase
          m.position.set(0, 0.052 + u * u * 0.13, -0.17 - 0.48 * phase)
          const d = (s.alternate ? 1.26 : 0.87) * (0.69 + 1.24 * u)
          m.scale.set(d, d, d * (1.04 - 0.28 * j))
        }
        h.rider.tip.getWorldPosition(origin)
        const factor = (s.alternate ? 1.49 : 1.09) + 0.16 * sin(serial * 13)
        a.set(origin.x, origin.y, origin.z, (s.alternate ? 3.61 : 2.44) * (1 - phase) ** 2.21 * factor)
        if (!s.alternate && s.aim && tick < 0.043 && (s.lock?.aircraft || serial % 3 !== 1)) {
          const aim = s.aim
          target.set(aim.x, aim.y, aim.z)
          dir.subVectors(target, origin)
          const u = clamp(0.15 + tick * 13.2)
          streak.position.copy(origin).addScaledVector(dir, u)
          streak.scale.y = min(s.lock?.aircraft ? 3.25 : 2.16, dir.length() * 0.32)
          streak.quaternion.setFromUnitVectors(up, dir.normalize())
          streak.visible = true
        }
      }
      const duration = 0.149
      marker.visible = !!s.mark && !s.mark.down && !s.mark.car.dead && age < duration
      if (marker.visible) {
        const { car, dx, dz, hp } = s.mark
        const u = age / duration,
          w = cos(car.a),
          q = sin(car.a)
        const x = car.x + dx * w - dz * q,
          z = car.z + dx * q + dz * w
        b.set(x, car.y + car.height * 0.64, z, 1.19 * max(0, 1 - age / 0.075) ** 2)
        // Soften the travel between hits in one burst while keeping the
        // flash and the shower of metal precisely at the contact point.
        const lag = previous === car ? 1 - exp(-dt * 31) : 1
        previous = car
        localX += (dx * 0.63 - localX) * lag
        localZ += ((dz - 1.45) * 0.5 - localZ) * lag
        marker.position.set(
          car.x + localX * w - localZ * q,
          car.y + car.height * 0.74,
          car.z + localX * q + localZ * w,
        )
        sight.subVectors(camera.position, marker.position).normalize()
        marker.position.addScaledVector(sight, car.aircraft ? 2.51 : 1.91)
        marker.quaternion.copy(camera.quaternion)
        const size = clamp(
          camera.position.distanceTo(marker.position) * Math.tan((camera.fov * PI) / 360) * 0.032,
          0.47,
          1.26,
        )
        const snap = 1 - clamp(age / 0.054)
        const pop = 1.12
        marker.scale.setScalar(size * pop)
        const exit = clamp((u - 0.57) / 0.43)
        const spread = 0.135 + 0.157 * snap * snap + exit * exit * 0.123
        const remain = Math.ceil(hp * 4)
        for (let i = 0; i < 4; i++) {
          const { piece, tip, x, y } = arms[i]
          piece.position.set(x * spread, y * spread, 0)
          piece.scale.set((1.02 + 0.19 * snap) * (1 - exit ** 3), 1 - exit ** 2, 1 - exit ** 2)
          tip.visible = i < remain
          if (tip.visible) {
            const r = spread + 0.42
            tip.position.set(x * r, y * r, 0)
            tip.scale.setScalar(1 - exit ** 2)
          }
        }
      } else previous = null
    },
  }
}

// Confirmations survive the next burst. The black ferrules and yellow
// faces are separate pieces so the flare and smoke can't erase the cross.
function confirmations() {
  const dark = new Build(),
    gold = new Build(),
    chips = new Build()
  for (let k = 0; k < 4; k++) {
    const a = PI * (0.25 + k * 0.5),
      p = (r) => [r * cos(a), r * sin(a), 0]
    dark.tube(p(0.092), p(0.7), 0.089, 0.134, 0x27180d, 0, 6)
    gold.tube(p(0.144), p(0.644), 0.055, 0.087, 0xffdc17, 0, 6)
    chips.tube(p(0.77), p(0.95), 0.074, 0.046, 0xffe85e, 0, 5)
  }
  const shapes = [dark.geo(), gold.geo(), chips.geo()]
  const mat = new T.ShaderMaterial({
    vertexShader: `attribute vec3 tint; varying vec3 ink;
      void main(){ ink=tint; gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.); }`,
    fragmentShader: `varying vec3 ink;void main(){gl_FragColor=vec4(ink,1.);}`,
    transparent: true,
    side: T.DoubleSide,
    depthWrite: false,
    depthTest: false,
  })
  mat.forceSinglePass = true
  const cues = Array.from({ length: 4 }, () => {
    const pivot = group(scene)
    pivot.name = 'Yellow confirmation'
    pivot.visible = false
    pivot.renderOrder = 200
    const parts = shapes.map((g, i) => {
      const m = mesh(g, pivot, mat)
      m.layers.set(3)
      m.renderOrder = 201 + i
      return m
    })
    return { pivot, parts }
  })
  let cursor = 0
  return {
    reset() {
      for (const q of cues) q.pivot.visible = false
    },
    add(car, rider) {
      const q = cues[cursor++ % cues.length]
      q.car = car
      q.rider = rider
      q.pivot.visible = true
      q.age = 0
    },
    draw(dt) {
      for (const q of cues) {
        const { pivot, car, rider, parts } = q
        if (!pivot.visible) continue
        const u = q.age / (rider ? 0.305 : 0.435)
        q.age += dt
        if (u >= 1) {
          pivot.visible = false
          continue
        }
        const [x, y, z] = rider ? car.seat : [0, min(car.height * 0.68, 2.76), 0]
        const rise = 0.42 + u * 0.74
        pivot.position.set(
          car.x + x * cos(car.a) - z * sin(car.a),
          car.y + y + rise,
          car.z + x * sin(car.a) + z * cos(car.a),
        )
        pivot.quaternion.copy(camera.quaternion)
        // Keep the cue readable on the wide chase camera as it pulls back.
        const size =
          camera.position.distanceTo(pivot.position) *
          Math.tan((camera.fov * PI) / 360) *
          (rider ? 0.036 : 0.051)
        const snap = 1 - clamp(u / 0.177),
          exit = clamp((u - 0.65) / 0.35)
        pivot.scale.setScalar(
          size * (1 + 0.53 * snap * snap + 0.13 * sin(PI * clamp(u / 0.52))) * (1 - exit ** 2),
        )
        parts[2].visible = u < 0.47
        parts[2].scale.setScalar(0.86 + u * 0.998)
      }
    },
  }
}
