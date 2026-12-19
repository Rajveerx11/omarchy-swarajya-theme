// Run with Node on Omarchy. No desktop session or plugin installation needed.
import assert from 'node:assert/strict'
import { execFileSync } from 'node:child_process'
import { copyFileSync, mkdtempSync, readFileSync, rmSync } from 'node:fs'
import { tmpdir } from 'node:os'
import { join } from 'node:path'
import { runInNewContext } from 'node:vm'

const source = join(process.env.OMARCHY_PATH || '/usr/share/omarchy', 'shell/plugins/notifications')
const dir = mkdtempSync(join(tmpdir(), 'swarajya-test-'))
const layout = {}
try {
  for (const file of ['Service.qml', 'Toast.qml', 'Layout.js'])
    copyFileSync(join(source, file), join(dir, file))
  execFileSync('patch', ['-p0', '--batch', '--forward', '--fuzz=0'], {
    cwd: dir, input: readFileSync(new URL('compact.patch', import.meta.url))
  })
  const js = readFileSync(join(dir, 'Layout.js'), 'utf8').replace('.pragma library', '')
  runInNewContext(js, layout)
} finally {
  rmSync(dir, { recursive: true, force: true })
}

assert.equal(layout.compactWidth(1200, 20, 314), 314)
assert.equal(layout.compactWidth(1200, 20, 600), 360)
assert.equal(layout.compactWidth(480, 20, 314), 240)
assert.equal(layout.compactWidth(240, 48, 314), 192)

function stack(groups, heights, expanded = false) {
  return layout.compute(groups.map((app, i) => ({ app, key: String(i) })), {
    expanded, deckGap: 6, heightOf: key => heights[key]
  })
}
const burst = stack(['a', 'b', 'c', 'd'], [65, 65, 65, 65])
assert.equal(layout.viewportLimit(burst, 640, false), 207)
assert.equal(layout.viewportLimit(burst, 360, false), 65)
assert.equal(layout.viewportLimit(burst, 360, true), 198)
assert.equal(layout.viewportLimit(stack(['a'], [500]), 400, false), 136)

const apps = ['a', 'a', 'a', 'a', 'b']
const sizes = [65, 90, 70, 70, 100]
const closed = stack(apps, sizes)
assert.equal(layout.viewportLimit(closed, 400, false), 85)
const open = stack(apps, sizes, true)
assert.equal(layout.viewportLimit(open, 400, true), 220)
assert.equal(open.placements['3'].hidden, false)
assert.ok(open.placements['4'].y > 220, 'overflow remains available for scrolling')
console.log('Compact notification layout passed')
