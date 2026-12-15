import { Renderer } from './renderer.mjs';
import { Movies } from './movies.mjs';
import { PresentationStats } from './presentation-stats.mjs';
import { TextRenderer, defaultFont, fontStyle } from './text.mjs';

const normalized = name => name.replaceAll('\\', '/').replace(/^\.\//, '').replace(/^assets\//, '').toLowerCase();
const signed = value => value | 0;

export class Platform {
  constructor(canvas, emit) {
    this.renderer = new Renderer(canvas);
    this.emit = emit;
    this.assets = new Map();
    this.movies = new Movies(this);
    this.sounds = new Map();
    this.fonts = new Map([
      [0, defaultFont()],
      [0xffffffff, { size: 12, weight: 400, edge: 1, antialias: true, italic: false }],
    ]);
    this.textRenderer = new TextRenderer();
    this.presentationStats = new PresentationStats();
    this.fpsLabel = document.querySelector('#fps');
    this.fitFPS = () => {
      const rect = canvas.getBoundingClientRect();
      if (this.fpsLabel) this.fpsLabel.style.transform = `translate(${rect.left + 572 * rect.width / 640}px,${rect.top + 465 * rect.height / 480}px) scale(${rect.width / 640},${rect.height / 480})`;
    };
    this.fitFPS();
    addEventListener('resize', this.fitFPS);

    this.core = null;
    this.renderHeaderPtr = 0;

    this.renderer.onPresent = time => {
      this.presentationStats.presented(time);
      let showFPS = false;
      if (this.core && this.renderHeaderPtr) {
        const H32 = this.core.HEAPU32;
        const hBase = this.renderHeaderPtr >>> 2;
        if (H32[hBase + 11] > 0) this.presented++;
        showFPS = H32[hBase + 10] !== 0;
      }
      if (this.fpsLabel) {
        this.fpsLabel.hidden = !showFPS;
        if (showFPS && (!this.fpsTime || time - this.fpsTime >= 100)) {
          this.fpsLabel.textContent = this.presentationStats.fps.toFixed(1) + 'FPS';
          this.fpsTime = time;
        }
      }
    };

    this.next = 1;
    this.defaultSize = 16;
    this.divHandles = [];
    this.music = true;
    this.context = new AudioContext();
    this.bgmGain = this.context.createGain();
    this.sfxGain = this.context.createGain();
    this.bgmGain.connect(this.context.destination);
    this.sfxGain.connect(this.context.destination);
    this.urls = [];
    this.presented = 0;
  }

  bindWasm(core) {
    this.core = core;
    this.renderHeaderPtr = core._thkkd_render_header();
    this.renderer.bindWasm(core, this.renderHeaderPtr, this.textRenderer, (handle, defaultSize) => {
      const style = this.fonts.get(handle) || this.fonts.get(0);
      const size = (handle !== 0 && this.fonts.has(handle)) ? style.size : (defaultSize || this.defaultSize);
      return { style, size };
    });
  }

  async load(buffer, progress = () => {}) {
    const bytes = new Uint8Array(buffer), view = new DataView(buffer);
    if (new TextDecoder().decode(bytes.subarray(0, 6)) !== 'THKKD1') throw Error('海惠堂 DATA 格式无效');
    const size = view.getUint32(8, true), header = JSON.parse(new TextDecoder().decode(bytes.subarray(12, 12 + size))), base = 12 + size;
    if (header.schema !== 'thkkd/web-assets/1') throw Error('海惠堂资源版本无效');
    const entries = header.files.map(row => {
      if (row.offset < 0 || row.bytes <= 0 || base + row.offset + row.bytes > bytes.length) throw Error('海惠堂资源范围无效');
      const ext = row.file.split('.').pop();
      const type = { png: 'image/png', ogg: 'audio/ogg', mp3: 'audio/mpeg', wav: 'audio/wav', webm: 'video/webm' }[ext];
      return { ...row, blob: new Blob([bytes.subarray(base + row.offset, base + row.offset + row.bytes)], { type }) };
    });
    return this.loadEntries(entries, progress);
  }

  async uploadImage(blob, ext, texId) {
    let image;
    if (ext === 'thimg') {
      const bytes = await blob.arrayBuffer(), view = new DataView(bytes);
      image = { width: view.getUint32(4, true), height: view.getUint32(8, true), data: new Uint8Array(bytes, 13) };
    } else {
      image = await createImageBitmap(blob, { premultiplyAlpha: 'none', colorSpaceConversion: 'none' });
    }
    const graph = this.renderer.texture(image, texId);
    image.close?.();
    return graph;
  }

  async restoreGraphics() {
    const { canvas, smoothing, onPresent } = this.renderer;
    this.renderer = new Renderer(canvas);
    this.renderer.onPresent = onPresent;
    this.renderer.setSmoothing(smoothing);
    this.textRenderer = new TextRenderer();
    this.bindWasm(this.core);
    for (const asset of this.assets.values()) {
      if (!asset.graph) continue;
      const graph = await this.uploadImage(asset.blob, asset.file.split('.').pop(), asset.graph.texId);
      Object.assign(asset.graph, graph);
    }
    this.movies.restore();
  }

  async loadEntries(entries, progress) {
    let next = 0, done = 0;
    const decode = async () => {
      while (next < entries.length) {
        const { blob, ...item } = entries[next++];
        const ext = item.file.split('.').pop();
        if (ext === 'thimg' || ext === 'png') {
          item.blob = blob;
          item.graph = await this.uploadImage(blob, ext);
          item.graph.alpha = item.intrinsicAlpha;
        } else if (ext === 'wmv') {
          this.movies.prepare();
          item.blob = blob;
        } else if (ext === 'wav') {
          item.buffer = await this.context.decodeAudioData(await blob.arrayBuffer());
        } else {
          item.url = URL.createObjectURL(blob);
          this.urls.push(item.url);
        }
        this.assets.set(normalized(item.source), item);
        progress(++done / entries.length);
      }
    };
    await Promise.all([decode(), decode(), decode()]);
  }

  asset(name) {
    const a = this.assets.get(normalized(name));
    if (!a) throw Error('缺少资源：' + name);
    return a;
  }

  stopSound(sound) {
    sound.playSerial = (sound.playSerial || 0) + 1;
    if (sound.node) {
      const elapsed = Math.max(0, this.context.currentTime - (sound.started || 0));
      sound.offset = (sound.offset || 0) + elapsed;
      if (sound.node.loop) sound.offset %= sound.buffer.duration;
      try { sound.node.stop(); } catch {}
      sound.node.disconnect();
      sound.node = null;
    }
    if (sound.audio) sound.audio.pause();
    sound.playing = false;
  }

  playSound(sound, mode, restart) {
    if (!sound) return -1;
    if (sound.bgm) {
      sound.audio.loop = !!(mode & 2);
      if (restart) sound.audio.currentTime = 0;
      sound.playing = true;
      this.playMedia(sound);
      return 0;
    }
    if (sound.node) this.stopSound(sound);
    if (restart) sound.offset = 0;
    const node = this.context.createBufferSource();
    node.buffer = sound.buffer;
    node.loop = !!(mode & 2);
    node.connect(sound.gain);
    sound.offset = (sound.offset || 0) % sound.buffer.duration;
    sound.started = this.context.currentTime;
    node.start(0, sound.offset);
    sound.node = node;
    sound.playing = true;
    node.onended = () => {
      if (sound.node === node) { sound.node = null; sound.playing = false; sound.offset = 0; }
      node.disconnect();
    };
    return 0;
  }

  playMedia(media) {
    if (this.seeking || this.suspended || (media.bgm && !this.music)) return;
    const serial = media.playSerial = (media.playSerial || 0) + 1, element = media.audio || media.video;
    element.play().then(() => {
      if (media.audio && media.playSerial === serial && media.failure) {
        delete media.failure;
        this.emit('audio-health', this.audioHealth());
      }
    }).catch(error => {
      if (media.playSerial !== serial || !media.playing || this.suspended) return;
      if (media.audio) {
        media.failure = { state: error.name === 'NotAllowedError' ? 'blocked' : 'error', error: String(error) };
        this.emit('audio-health', this.audioHealth());
      } else {
        this.emit('error', { error: '视频播放失败：' + error.message });
      }
    });
  }

  audioHealth() {
    const failure = this.music && ([...this.sounds.values()].find(sound => sound.bgm && sound.failure)?.failure || this.missingMusic?.values().next().value);
    return failure || { state: this.context.state };
  }

  call(api, a, t, bytes) {
    const n = i => signed(a[i]);
    switch (api) {
    case 0x43c090: {
      const asset = this.asset(t[0]), handle = this.next++;
      if (asset.graph) {
        const graph = asset.graph;
        this.core._thkkd_set_graph_meta(handle, graph.texId, graph.width, graph.height, 0, 0, 1, 1, graph.alpha ? 1 : 0, 0);
      } else if (asset.file.endsWith('.wmv') || asset.file.endsWith('.webm')) {
        this.movies.open(handle, asset);
      } else {
        throw Error('图像格式无效：' + t[0]);
      }
      return handle;
    }
    case 0x43c2c0: {
      const asset = this.asset(t[0]);
      this.divHandles = [];
      for (let i = 0; i < a[0]; i++) {
        const h = this.next++;
        const x = (i % a[1]) * a[3], y = Math.floor(i / a[1]) * a[4], w = a[3], hpx = a[4];
        const graph = asset.graph;
        this.divHandles.push(h);
        this.core?._thkkd_set_graph_meta(
          h, graph.texId, w, hpx,
          x / graph.width, y / graph.height, w / graph.width, hpx / graph.height,
          graph.alpha ? 1 : 0, 0
        );
      }
      return 0;
    }
    case 0x403e20: {
      this.movies.close(a[0]);
      this.core?._thkkd_remove_graph_meta(a[0]);
      return 0;
    }
    case 0x432800: { const h = this.next++; this.fonts.set(h, fontStyle(a)); return h; }
    case 0x432c20: return 0;
    case 0x4331b0: this.defaultSize = n(0); return 0;
    case 0x437bd0: case 0x437c20: {
      const font = (api === 0x437c20 && a[0] !== 0 ? this.fonts.get(a[0]) : null) || this.fonts.get(0);
      const size = api === 0x437c20 && a[0] !== 0 ? font.size : this.defaultSize;
      return this.textRenderer.width(t[0], font, size);
    }
    case 0x4434d0: {
      const name = normalized(t[0]), bgm = name.startsWith('bgm/'), asset = this.assets.get(name);
      if (!asset) {
        if (!bgm) throw Error('缺少资源：' + t[0]);
        if (this.music) {
          this.missingMusic ??= new Map();
          this.missingMusic.set(name, { state: 'error', error: '缺少音乐资源：' + t[0] });
          this.emit('audio-health', this.audioHealth());
        }
        return -1;
      }
      this.missingMusic?.delete(name);
      const handle = this.next++;
      if (bgm) {
        const audio = new Audio(asset.url);
        audio.preload = 'auto';
        const gain = this.context.createGain();
        gain.connect(this.bgmGain);
        const sound = { bgm: true, audio, playing: false, gain };
        audio.addEventListener('ended', () => { sound.playing = false; });
        audio.addEventListener('error', () => {
          sound.failure = { state: 'error', error: '音乐资源解码失败：' + t[0] };
          this.emit('audio-health', this.audioHealth());
        });
        try { const media = this.context.createMediaElementSource(audio); media.connect(gain); sound.media = media; } catch {}
        this.sounds.set(handle, sound);
      } else {
        const gain = this.context.createGain();
        gain.connect(this.sfxGain);
        this.sounds.set(handle, { buffer: asset.buffer, gain, offset: 0, playing: false });
      }
      return handle;
    }
    case 0x43e0d0: return 0;
    case 0x43e010: {
      const s = this.sounds.get(a[0]);
      if (s) {
        this.stopSound(s);
        s.media?.disconnect();
        if (s.gain && s.gain !== this.bgmGain && s.gain !== this.sfxGain) s.gain.disconnect();
        if (s.audio) { s.audio.removeAttribute('src'); s.audio.load(); }
        this.sounds.delete(a[0]);
      }
      return 0;
    }
    case 0x43fd40: { const s = this.sounds.get(a[1]); if (s) s.gain.gain.value = Math.min(255, a[0]) / 255; return 0; }
    case 0x440240: { const s = this.sounds.get(a[0]); if (s) this.stopSound(s); return 0; }
    case 0x441b20: { const s = this.sounds.get(a[0]); return s?.audio && this.music ? +(!s.audio.paused && !s.audio.ended) : +!!s?.playing; }
    case 0x4425f0: return this.playSound(this.sounds.get(a[0]), a[1], a[2]);
    case 0x406770: this.movies.seek(a[0], a[1]); return 0;
    case 0x406690: this.movies.setPlaying(a[0], true, !!(a[1] & 2)); return 0;
    case 0x406700: this.movies.setPlaying(a[0], false); return 0;
    case 0x4067e0: return +!!this.movies.active.get(a[0])?.playing;
    case 0x443d80: case 0x40db50: case 0x41f450: case 0x42e940: case 0x4463a0: case 0x446510: case 0x4494c0: case 0x444500: case 0x444530: case 0x444540: return 0;
    default: throw Error('未实现的浏览器平台调用：0x' + api.toString(16));
    }
  }

  transport(seeking, handle, music) {
    this.seeking = !!seeking;
    if (seeking) {
      this.sfxGain.gain.value = 0;
      for (const sound of this.sounds.values()) if (sound.audio) sound.audio.pause();
    } else {
      const bgm = this.sounds.get(handle);
      if (bgm?.audio && bgm.playing) {
        const length = bgm.audio.duration;
        bgm.audio.currentTime = length ? music / 1000 % length : music / 1000;
        this.playMedia(bgm);
      }
      this.sfxGain.gain.value = 1;
    }
    this.movies.syncPlayback();
  }

  async suspend() {
    this.suspended = true;
    this.mediaEpoch = (this.mediaEpoch || 0) + 1;
    for (const sound of this.sounds.values()) if (sound.audio) { sound.playSerial = (sound.playSerial || 0) + 1; sound.audio.pause(); }
    this.movies.syncPlayback();
    if (this.context.state !== 'closed') await this.context.suspend();
  }

  async resume() {
    this.suspended = false;
    this.movies.syncPlayback();
    const epoch = this.mediaEpoch = (this.mediaEpoch || 0) + 1;
    if (this.context.state === 'closed') return;
    await this.context.resume();
    if (epoch !== this.mediaEpoch || this.suspended) return;
    for (const sound of this.sounds.values()) if (sound.audio && sound.playing) this.playMedia(sound);
  }

  resetGame() {
    for (const s of this.sounds.values()) {
      this.stopSound(s);
      s.media?.disconnect();
      s.gain.disconnect();
      if (s.audio) { s.audio.removeAttribute('src'); s.audio.load(); }
    }
    this.sounds.clear();
    this.missingMusic?.clear();
    this.movies.clear();
    this.core?._thkkd_clear_graphs?.();
    this.renderer.clear();
    this.fonts = new Map([
      [0, defaultFont()],
      [0xffffffff, { size: 12, weight: 400, edge: 1, antialias: true, italic: false }],
    ]);
    this.defaultSize = 16;
    if (this.fpsLabel) this.fpsLabel.hidden = true;
  }

  async destroy() {
    this.resetGame();
    removeEventListener('resize', this.fitFPS);
    if (this.fpsLabel) this.fpsLabel.hidden = true;
    this.movies.worker?.terminate();
    await this.context.close();
    this.textRenderer.destroy();
    this.renderer.destroy();
    for (const url of this.urls) URL.revokeObjectURL(url);
    this.urls = [];
  }
}
