import createModule from './thkkd.mjs';
import { Platform } from './platform.mjs';
import { Input } from './input.mjs';
import { installed } from './assets.mjs';
import { controls } from './controls.mjs';
import { PresentationClock } from './presentation-clock.mjs';
import { installDisplay } from './display.mjs';

const query = new URLSearchParams(location.search);
const canvas = document.querySelector('canvas');
const loading = document.querySelector('#loading');
const errorBox = document.querySelector('#error');
const saveRoot = '/savesthkkd';

let core, platform, configured = false, launched = false, stopping = false, first = false, options = {};
let raf = 0, lastTime = null, accumulator = 0, healthTime = 0, logicFrames = 0, displayFrames = 0;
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

const input = new Input(() => launched && !document.hidden && !stopping);
input.isGameplay = () => !!core && launched && core._thkkd_word(0xa8ce58) === 100 && core._thkkd_word(0xa78e2c) === 0 && core._thkkd_word(0xa73060) === 0;
input.isDialogue = () => !!core && launched && core._thkkd_word(0xa8ce58) === 100 && core._thkkd_word(0xa78e2c) === 0 && core._thkkd_word(0xa73060) !== 0;
input.bindings = () => Array.from({ length: 9 }, (_, index) => core._thkkd_word(0xa733dc + index * 4));
input.onRestart = () => { if (core?._thkkd_restart() !== 1) return false; input.resetRecording(); return true; };

const presentationClock = new PresentationClock();

const nativeError = () => core.UTF8ToString(core._thkkd_error());

function fatal(error) {
  launched = false;
  cancelAnimationFrame(raf);
  const message = error?.message || String(error);
  loading.textContent = '';
  errorBox.textContent = message;
  emit('error', { message });
  void platform?.suspend();
}

function path(value) {
  if (typeof value !== 'string') throw Error('用户文件路径无效');
  let name = value.replaceAll('\\', '/');
  if (name.startsWith(saveRoot + '/')) name = name.slice(saveRoot.length + 1);
  if (!/^(?:config\.txt|th_kaikeidou(?:01|_score00|_score10|_spell01|_spell10)\.dat|replay\/(?:[\p{L}\p{N} _().-]+\/)*[\p{L}\p{N} _().-]+\.rpy)$/iu.test(name) || name.split('/').some(p => p === '..' || p === '.')) {
    throw Error('用户文件路径超出允许范围');
  }
  return name;
}

function listFiles() {
  const files = [];
  const visit = dir => {
    for (const name of core.FS.readdir(saveRoot + dir)) {
      if (name === '.' || name === '..') continue;
      const full = saveRoot + dir + '/' + name;
      const stat = core.FS.stat(full);
      if (core.FS.isDir(stat.mode)) {
        visit(dir + '/' + name);
      } else {
        const relative = (dir + '/' + name).slice(1);
        try {
          path(relative);
          files.push({ path: relative, size: stat.size, mtime: stat.mtime.getTime() });
        } catch {}
      }
    }
  };
  visit('');
  return files;
}

async function stop(status = 'success') {
  if (stopping) return;
  stopping = true;
  launched = false;
  cancelAnimationFrame(raf);

  input.replaying = false;

  input.clear();
  core?._thkkd_stop();
  await sync();
  platform.resetGame();
  await platform.suspend();
  emit('exit', { code: 0, status });
  panel.exited();
  stopping = false;
}

function health(time) {
  if (time - healthTime >= 2000) {
    const elapsed = (time - healthTime) / 1000;
    emit('health', { fps: displayFrames / elapsed, logicFps: logicFrames / elapsed, ...platform.audioHealth() });
    healthTime = time;
    logicFrames = 0;
    displayFrames = 0;
  }
}

async function loadReplay(name) {
  const raw = core.FS.readFile(saveRoot + '/' + path(name));

  input.clear();
  input.resetRecording();

  input.replaying = true;

  core._thkkd_stop();
  platform.resetGame();
  if (core._thkkd_start() < 0) throw Error(nativeError());

  const temporary = 'replay/.thkkd-playback.rpy';
  core.FS.writeFile(saveRoot + '/' + temporary, raw);
  const nameBytes = new TextEncoder().encode(temporary + '\0');
  core.HEAPU8.set(nameBytes, core._thkkd_replay_path());
  try {
    if (core._thkkd_replay_open() < 0) throw Error(nativeError());
    if (core._thkkd_word(0xb4310c) !== 1) {
      throw Error('原生录像输入缓冲加载失败');
    }
  } finally {
    core.FS.unlink(saveRoot + '/' + temporary);
  }
}

function frame(time) {
  if (!launched || stopping) return;
  try {
    display.check();
    if (document.hidden || panel.open) {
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
      input.replaying = !!core._thkkd_word(0xb4310c);
      input.syncToWasm();
      const result = core._thkkd_step();
      if (result < 0) throw Error(nativeError());
      if (result === 1) {
        void stop();
        return;
      }
      accumulator = Math.max(0, accumulator - 1000 / 60);
      logicFrames++;
    }

    if (presentationClock.due(time, options.limitPresentationTo60, ticks > 0)) {
      platform.syncVideos();
      platform.renderer.present(options.limitPresentationTo60 ? 0 : accumulator / (1000 / 60));
      displayFrames++;
      if (!first && platform.presented) {
        first = true;
        loading.textContent = '';
        emit('first-frame');
      }
    }
    health(time);
    raf = requestAnimationFrame(frame);
  } catch (error) {
    fatal(error);
  }
}

async function command(m) {
  if (input.command(m)) return {};
  switch (m.command) {
  case 'configure':
    if (launched) throw Error('游戏已启动');
    if (!['ogg', 'none'].includes(m.music)) throw Error('音乐模式无效');
    options = { limitPresentationTo60: false, touchEnabled: false, ...m.options };
    if (options.touchSensitivity !== undefined && (!Number.isFinite(options.touchSensitivity) || options.touchSensitivity < 100 || options.touchSensitivity > 300)) {
      throw Error('触控灵敏度无效');
    }
    input.configure(options);
    platform.renderer.setSmoothing(!options.limitPresentationTo60);
    core._thkkd_set_high_refresh(options.limitPresentationTo60 ? 0 : 1);
    core._thkkd_set_always_hitbox(options.alwaysHitbox ? 1 : 0);
    platform.music = m.music === 'ogg';
    configured = true;
    return {};
  case 'launch':
    if (!configured) throw Error('请先配置游戏');
    if (launched) throw Error('游戏已经运行');
    input.clear();
    input.resetRecording();
    presentationClock.reset();
    if (core._thkkd_start() < 0) throw Error(nativeError());
    core._thkkd_set_always_hitbox(options.alwaysHitbox ? 1 : 0);
    void platform.resume();
    launched = true;
    first = false;
    lastTime = null;
    accumulator = 1000 / 60;
    healthTime = performance.now();
    logicFrames = 0;
    displayFrames = 0;
    raf = requestAnimationFrame(frame);
    return {};
  case 'audio-levels':
    platform.bgmGain.gain.value = Math.max(0, Math.min(1, Number(m.music ?? 1)));
    platform.sfxGain.gain.value = Math.max(0, Math.min(1, Number(m.effects ?? 1)));
    return {};
  case 'list':
    return { files: listFiles() };
  case 'read':
    return { bytes: Array.from(core.FS.readFile(saveRoot + '/' + path(m.path))) };
  case 'write': {
    const name = path(m.path);
    if (!Array.isArray(m.bytes) && !(m.bytes instanceof Uint8Array)) throw Error('文件内容无效');
    const full = saveRoot + '/' + name;
    core.FS.mkdirTree(full.slice(0, full.lastIndexOf('/')));
    core.FS.writeFile(full, Uint8Array.from(m.bytes));
    await sync();
    return {};
  }
  case 'remove':
    core.FS.unlink(saveRoot + '/' + path(m.path));
    await sync();
    return {};
  case 'sync':
    await sync();
    return {};
  case 'load-replay':
    await loadReplay(m.path);
    return {};
  case 'retry-music':
    await platform.resume();
    return {};
  default:
    throw Error('不支持的运行命令：' + m.command);
  }
}

for (const [name, down] of [['keydown', true], ['keyup', false]]) {
  addEventListener(name, event => {
    if (panel.open) return;
    if (input.keyboard.event(event, down)) event.preventDefault();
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
  async resume(settings) {
    options = settings;
    input.configure(options);
    platform.renderer.setSmoothing(!options.limitPresentationTo60);
    core._thkkd_set_high_refresh(+!options.limitPresentationTo60);
    core._thkkd_set_always_hitbox(+options.alwaysHitbox);
    clear();
    await platform.resume();
  },
  async replay(file) {
    if (file.size < 63 || file.size > 24 * 1024 * 1024) throw Error('录像文件大小无效');
    const name = 'replay/import/' + file.name.replace(/[^\p{L}\p{N} _().-]/gu, '_');
    await command({ command: 'write', path: name, bytes: new Uint8Array(await file.arrayBuffer()) });
    await loadReplay(name);
  },
  sync: () => command({ command: 'sync' })
});
canvas.addEventListener('webglcontextlost', event => {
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
  else if (!panel.open && !platform?.playbackPaused) void platform?.resume();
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
  platform = new Platform(canvas, input, emit);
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

  const progress = value => { loading.textContent = '正在准备资源 ' + Math.round(value * 100) + '%'; };
  const dataUrl = query.get('data');
  const cached = !dataUrl && await installed();
  if (cached) {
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
  globalThis.__thkkdRuntime = { core, platform, input, command, stop, status: () => ({ launched, first, logicFrames, displayFrames }) };
  emit('ready');
  await command({ command: 'configure', music: 'ogg', options: panel.options });
  await command({ command: 'launch' });
  panel.ready();
})().catch(fatal);
