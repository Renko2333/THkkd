import createModule from './thkkd.mjs';
import { Platform } from './platform.mjs';
import { Input } from './input.mjs';
import { installed } from './assets.mjs';
import { controls } from './controls.mjs';
import { userData } from './user-data.mjs';
import { PresentationClock } from './presentation-clock.mjs';
import { installDisplay } from './display.mjs';

const query = new URLSearchParams(location.search);
const canvas = document.querySelector('canvas');
const loading = document.querySelector('#loading');
const errorBox = document.querySelector('#error');
const saveRoot = '/savesthkkd';

let core, platform, launched = false, stopping = false, first = false, options = {};
let raf = 0, lastTime = null, accumulator = 0;
let data, loadedCache = false, revision = 0;
let scheduled = false, lost = false;
const advanceChannel = new MessageChannel();
let savedQueue = Promise.resolve();

const display = installDisplay(canvas, () => platform?.fitFPS());
const emit = (event, fields = {}) => {
  window.dispatchEvent(new CustomEvent('thkkd:' + event, { detail: fields }));
};

function sync(restore = false) {
  const transfer = () => new Promise((resolve, reject) => {
    core.FS.syncfs(restore, error => error ? reject(error) : resolve());
  });
  const run = async () => {
    try {
      await transfer();
    } catch (error) {
      if (error.name !== 'InvalidStateError') throw error;
      const dbs = core.IDBFS.dbs;
      const stale = dbs[saveRoot];
      if (!stale) throw error;
      delete dbs[saveRoot];
      stale.close();
      await transfer();
    }
  };
  savedQueue = savedQueue.then(run, run);
  return savedQueue;
}

const input = new Input();

const presentationClock = new PresentationClock();

const nativeError = () => core.UTF8ToString(core._thkkd_error());

function fatal(error) {
  launched = false;
  cancelAnimationFrame(raf);
  const message = error?.message || String(error);
  loading.textContent = '';
  if (loadedCache && !first && !panel.open) panel.importOnly(message);
  else errorBox.textContent = message;
  emit('error', { message });
  void platform?.suspend();
}

async function stop(status = 'success') {
  if (stopping) return;
  stopping = true;
  launched = false;
  cancelAnimationFrame(raf);

  input.scene = 0;

  input.clear();
  core?._thkkd_stop();
  await sync();
  platform.resetGame();
  await platform.suspend();
  emit('exit', { code: 0, status });
  panel.exited();
  stopping = false;
}

function schedule() {
  if (!scheduled && (!input.scene ? core._thkkd_busy() : input.replaying && core._thkkd_fast())) {
    scheduled = true;
    advanceChannel.port2.postMessage(0);
  }
}
advanceChannel.port1.onmessage = () => {
  scheduled = false;
  if (!launched || stopping || lost || document.hidden || panel.open) return;
  try {
    if (core._thkkd_fast()) input.syncToWasm();
    const result = core._thkkd_advance(4000);
    if (result < 0) throw Error(nativeError());
    if (result === 1) return void stop();
    input.updateScene();
    panel.scene();
    if (!core._thkkd_busy() && !core._thkkd_fast()) {
      accumulator = 0;
      lastTime = performance.now();
      presentationClock.reset();
    } else schedule();
  } catch (error) { fatal(error); }
};

function updatePanel() {
  const current = core._thkkd_revision();
  if (current !== revision) {
    revision = current;
    const p = core._thkkd_settings() >>> 2;
    const a = core.HEAP32;
    applyOptions({
      limitPresentationTo60: !a[p], alwaysHitbox: !!a[p+1], musicEnabled: !!a[p+2],
      touchEnabled: !!a[p+3], mode: a[p+4], holdFire: !!a[p+5], slowToggle: !!a[p+6],
      doubleTapBombEnabled: !!a[p+7], touchSensitivity: a[p+8]
    });
    panel.configure(options.touchEnabled);
  }
  const action = core._thkkd_action();
  if (action) panel.command(action, core.UTF8ToString(core._thkkd_action_path()));
}

function frame(time) {
  if (!launched || stopping) return;
  try {
    display.check();
    if (document.hidden || panel.open) {
      if (!document.hidden) panel.poll();
      lastTime = null;
      accumulator = 0;
      raf = requestAnimationFrame(frame);
      return;
    }
    if (lastTime === null) lastTime = time;
    accumulator = Math.min(4 * 1000 / 60, accumulator + Math.max(0, time - lastTime));
    lastTime = time;
    let ticks = 0;
    while (accumulator + 1e-7 >= 1000 / 60 && ticks < 4) {
      ticks++;
      input.syncToWasm();
      const result = core._thkkd_step();
      if (result < 0) throw Error(nativeError());
      if (result === 1) {
        void stop();
        return;
      }
      accumulator = Math.max(0, accumulator - 1000 / 60);
      input.updateScene();
      panel.scene();
      if (!input.scene) updatePanel();
      if (panel.open) break;
    }
    if (ticks) schedule();

    if (presentationClock.due(time, options.limitPresentationTo60, ticks > 0)) {
      platform.movies.upload();
      platform.renderer.present(options.limitPresentationTo60 || (input.replaying && core._thkkd_fast()) ? 0 : accumulator / (1000 / 60));
      if (!first && platform.presented) {
        first = true;
        loading.textContent = '';
        emit('first-frame');
      }
    }
    raf = requestAnimationFrame(frame);
  } catch (error) {
    fatal(error);
  }
}

function applyOptions(settings) {
  options = settings;
  input.configure(options);
  if (platform.music !== options.musicEnabled) {
    platform.music = options.musicEnabled;
    platform.bgmGain.gain.value = platform.music ? 1 : 0;
    if (platform.music) void platform.resume();
  }
  platform.renderer.setSmoothing(!options.limitPresentationTo60);
  core._thkkd_set_high_refresh(+!options.limitPresentationTo60);
  core._thkkd_set_always_hitbox(+!!options.alwaysHitbox);
}

for (const [name, down] of [['keydown', true], ['keyup', false]]) {
  addEventListener(name, event => {
    if (panel.open) return;
    if (input.key(event, down)) event.preventDefault();
    if (down) void platform?.context.resume();
  });
}

const clear = () => {
  input.clear();
  lastTime = null;
  accumulator = 0;
  presentationClock.reset();
};

const panel = controls(input, display, {
  async pause() { clear(); await platform?.suspend(); },
  complete(message, path) {
    if (!launched) return;
    core.ccall('thkkd_complete', null, ['string','string'], [message,path]);
    clear();
    input.updateScene();
    if (!document.hidden) void platform.resume();
  },
  get data() { return data; },
  canImport: () => launched && !!core._thkkd_can_import(),
  sync
});
canvas.addEventListener('webglcontextlost', event => {
  lost = true;
  event.preventDefault();
  clear();
  cancelAnimationFrame(raf);
  void platform.suspend();
  loading.textContent = '正在恢复显示';
});
canvas.addEventListener('webglcontextrestored', async () => {
  try {
    if (!launched) return location.reload();
    await platform.restoreGraphics();
    lost = false;
    if (!panel.open && !document.hidden) void platform.resume();
    clear();
    loading.textContent = '';
    raf = requestAnimationFrame(frame);
  } catch (error) {
    fatal(error);
  }
});
addEventListener('pointerdown', () => {
  if (platform && !panel.open && platform.context.state === 'suspended') void platform.resume();
}, { capture: true });
addEventListener('blur', clear);
document.addEventListener('visibilitychange', () => {
  clear();
  if (document.hidden) {
    void platform?.suspend();
    if (launched) void sync().catch(fatal);
  }
  else if (!panel.open) void platform?.resume();
});
addEventListener('pagehide', event => {
  if (event.persisted) return;
  clear();
  if (launched) void sync().catch(fatal);
  launched = false;
  cancelAnimationFrame(raf);
  display.dispose();
  void platform?.destroy();
});

(async () => {
  core = await createModule({ print: () => {}, printErr: message => console.error(message) });
  display.bind(core);
  platform = new Platform(canvas, emit);
  core.thkkdPlatform = platform;
  platform.bindWasm(core);
  input.bindWasm(core);
  platform.onFileSaved = () => {
    void sync().catch(fatal);
  };
  core.FS.mkdirTree(saveRoot);
  core.FS.mount(core.IDBFS, {}, saveRoot);
  await sync(true);
  core.FS.mkdirTree(saveRoot + '/replay');
  data = userData(core, saveRoot, sync);

  const progress = value => { loading.textContent = '正在准备资源 ' + Math.round(value * 100) + '%'; };
  const dataUrl = query.get('data');
  const cached = !dataUrl && await installed();
  if (cached) {
    loadedCache = true;
    await platform.loadEntries(cached, progress);
  } else {
    const response = await fetch(dataUrl || './thkkd.data', { method: 'GET' });
    if (response.ok && !response.headers.get('content-type')?.includes('text/html')) {
      await platform.load(await response.arrayBuffer(), progress);
    } else if (dataUrl) {
      throw Error('无法读取资源包 HTTP ' + response.status);
    } else {
      loading.textContent = '';
      panel.importOnly();
      return;
    }
  }
  await document.fonts.load('16px "Thkkd Unifont"');
  await document.fonts.ready;
  globalThis.__thkkdRuntime = { core, platform, input, data, status: () => ({ launched, first }) };
  input.clear();
  if (core._thkkd_start() < 0) throw Error(nativeError());
  updatePanel();
  if (!document.hidden) void platform.resume();
  input.updateScene();
  launched = true;
  accumulator = 1000 / 60;
  raf = requestAnimationFrame(frame);
  panel.ready();
  const restored = sessionStorage.getItem('thkkd-restore');
  if (restored !== null) {
    sessionStorage.removeItem('thkkd-restore');
    for (const file of restored.split('\n')) core.ccall('thkkd_restore_entry', null, ['string'], [file]);
  }
})().catch(fatal);
