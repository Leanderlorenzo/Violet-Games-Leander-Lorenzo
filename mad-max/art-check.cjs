// Check the material changes, mesh exposures and actual heavy-wreck sequence
// along the same steering route used by the recorded run.
const { chromium, webkit } = require('playwright')
const { pathToFileURL } = require('node:url')
const { resolve } = require('node:path')
const assert = require('node:assert/strict')
const controls = require('./controls.cjs')
;(async () => {
  const wk = process.argv.includes('wk')
  const browser = wk
    ? await webkit.launch()
    : await chromium.launch({ channel: 'chrome', args: ['--enable-gpu', '--ignore-gpu-blocklist'] })
  try {
    const p = await browser.newPage({
      viewport: { width: 390, height: 844 },
      hasTouch: true,
      isMobile: true,
    })
    const errors = []
    p.on('pageerror', (e) => errors.push(e.message))
    p.on('console', (m) => {
      if (m.type() === 'error') errors.push(m.text().slice(0, 360))
    })
    await p.addInitScript(() => {
      window.AudioContext = undefined
    })
    await p.goto(pathToFileURL(resolve('crossfire-test.html')).href + '#capture')
    await p.waitForFunction(() => !!window.md)
    await p.evaluate(() => document.fonts.ready)
    const stats = await p.evaluate((controls) => {
      for (let i = 0; i < md.lineup.length; i++) {
        md.select(i)
        if (md.uni.ochre.value !== 1 || md.uni.twilight.value !== 0) throw Error('Incorrect garage sky')
      }
      md.select(1)
      const jet = md.hero.root.getObjectByName('Flame jet')
      const poses = new Set()
      for (let i = 0; i < 12; i++) {
        md.idle(1 / 16)
        poses.add(jet.geometry.uuid)
      }
      const sky = document.getElementById('sky')
      sky.click()
      if (md.uni.ochre.value !== 0 || md.uni.twilight.value !== 1)
        throw Error('Night run lighting changed')
      sky.click()
      md.select(0)
      const clouds = md.scene.getObjectByName('Blast plumes')
      const trails = md.scene.getObjectByName('Blast trails')
      const keys = new Map()
      for (const [at, k, frames] of controls) {
        keys.set(at * 2, k)
        keys.set((at + frames) * 2, 0)
      }
      md.begin()
      const flashes = new Set()
      let peak = 0,
        streaks = 0
      for (let tick = 0; tick < 120 * 5; tick++) {
        if (keys.has(tick)) keys.get(tick) ? md.press(keys.get(tick)) : md.lift()
        md.advance()
        if (tick % 2 === 0) {
          md.view(1 / 60)
          md.scene.traverseVisible((part) => {
            if (part.name === 'Flash') flashes.add(part.geometry.uuid)
          })
          peak = Math.max(peak, clouds.count)
          streaks = Math.max(streaks, trails.geometry.instanceCount)
          if (clouds.count > clouds.instanceMatrix.count) throw Error('Puff budget exceeded')
          if (trails.geometry.instanceCount > trails.geometry.getAttribute('motion').count)
            throw Error('Trail budget exceeded')
        }
      }
      const skyAtFive = md.uni.ochre.value
      md.select(0)
      if (clouds.visible || trails.visible || md.uni.afterglow.value.w)
        throw Error('Effects remained after reset')
      return {
        vehicles: md.lineup.length,
        poses: poses.size,
        flashPoses: flashes.size,
        peak,
        streaks,
        skyAtFive,
      }
    }, controls)
    assert.equal(stats.poses, 12)
    assert(stats.flashPoses >= 9)
    assert(stats.peak >= 60 && stats.streaks >= 24)
    assert.equal(stats.skyAtFive, 0)
    assert.deepEqual(errors, [])
    console.log(wk ? 'WebKit' : 'Chromium', stats)
  } finally {
    await browser.close()
  }
})().catch((e) => {
  console.error(e)
  process.exitCode = 1
})
