import { Renderer } from './renderer.mjs';
import { Movies } from './movies.mjs';
import { PresentationStats } from './presentation-stats.mjs';
import { TextRenderer, defaultFont, fontStyle } from './text.mjs';

const normalized = name => name.replaceAll('\\', '/').replace(/^\.\//, '').replace(/^assets\//, '').toLowerCase();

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
      const size = (handle !== 0 && this.fonts.has(handle)) ? style.size : (defaultSize || 16);
      return { style, size };
    });
  }

  async restoreGraphics() {
    const { canvas, smoothing, onPresent } = this.renderer;
    this.renderer = new Renderer(canvas);
    this.renderer.onPresent = onPresent;
    this.renderer.setSmoothing(smoothing);
    this.textRenderer = new TextRenderer();
    this.bindWasm(this.core);
    await this.loadArchives(this.archives, null, true);
    this.movies.restore();
  }

  async loadArchives(archives, progress, imagesOnly = false) {
    this.archives = archives;
    const worker = new Worker('./import-worker.mjs', { type: 'module' });
    const sounds = [];
    try {
      await new Promise((resolve, reject) => {
        worker.onerror = e => reject(Error(e.message || '资源读取失败'));
        worker.onmessage = ({ data }) => {
          try {
            if (data.error) reject(Error(data.error));
            else if (data.complete) resolve();
            else if (data.image) {
              const old = this.assets.get(data.image)?.graph;
              const graph = this.renderer.texture({ width: data.width, height: data.height, data: data.pixels }, old?.texId);
              graph.alpha = data.alpha;
              if (old) Object.assign(old, graph);
              else this.assets.set(data.image, { graph });
            } else if (data.sound) {
              const sound = this.context.decodeAudioData(data.buffer)
                .then(buffer => this.assets.set(data.sound, { buffer }));
              sound.catch(reject);
              sounds.push(sound);
            } else if (data.music) {
              const url = URL.createObjectURL(data.blob);
              this.urls.push(url);
              this.assets.set(data.music, { url });
            } else if (data.movie) {
              this.movies.prepare();
              this.assets.set(data.movie, { archive: archives[data.index], offset: data.offset, size: data.size });
            } else progress?.(data.value);
          } catch (error) {
            reject(error);
          }
        };
        worker.postMessage({ archives, imagesOnly });
      });
      await Promise.all(sounds);
    } finally {
      worker.terminate();
    }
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
    const serial = media.playSerial = (media.playSerial || 0) + 1, element = media.audio;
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

  loadGraph(path) {
    const asset = this.asset(path), handle = this.next++;
    if (asset.graph) {
      const graph = asset.graph;
      this.core._thkkd_set_graph_meta(handle, graph.texId, graph.width, graph.height, 0, 0, 1, 1, graph.alpha ? 1 : 0, 0);
    } else if (asset.archive) {
      this.movies.open(handle, asset);
    } else {
      throw Error('图像格式无效：' + path);
    }
    return handle;
  }

  loadSheet(path, count, columns, width, height, frames) {
    const { graph } = this.asset(path);
    for (let i = 0; i < count; i++) {
      const handle = this.next++;
      frames[i] = handle;
      const x = (i % columns) * width, y = Math.floor(i / columns) * height;
      this.core._thkkd_set_graph_meta(handle, graph.texId, width, height,
        x / graph.width, y / graph.height, width / graph.width, height / graph.height,
        graph.alpha ? 1 : 0, 0);
    }
  }

  releaseGraph(handle) {
    this.movies.close(handle);
    this.core._thkkd_remove_graph_meta(handle);
  }

  createFont(size, thickness, style) {
    const handle = this.next++;
    this.fonts.set(handle, fontStyle(size, thickness, style));
    return handle;
  }

  textWidth(handle, text) {
    const font = this.fonts.get(handle) || this.fonts.get(0);
    return this.textRenderer.width(text, font, font.size);
  }

  loadSound(path) {
    const name = normalized(path), bgm = name.startsWith('bgm/'), asset = this.assets.get(name);
    if (!asset) {
      if (!bgm) throw Error('缺少资源：' + path);
      if (this.music) {
        this.missingMusic ??= new Map();
        this.missingMusic.set(name, { state: 'error', error: '缺少音乐资源：' + path });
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
        sound.failure = { state: 'error', error: '音乐资源解码失败：' + path };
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

  releaseSound(handle) {
    const s = this.sounds.get(handle);
    if (s) {
      this.stopSound(s);
      s.media?.disconnect();
      if (s.gain && s.gain !== this.bgmGain && s.gain !== this.sfxGain) s.gain.disconnect();
      if (s.audio) { s.audio.removeAttribute('src'); s.audio.load(); }
      this.sounds.delete(handle);
    }
  }

  setVolume(handle, volume) {
    const sound = this.sounds.get(handle);
    if (sound) sound.gain.gain.value = Math.min(255, volume) / 255;
  }

  stopAudio(handle) {
    const sound = this.sounds.get(handle);
    if (sound) this.stopSound(sound);
  }
  soundPlaying(handle) {
    const sound = this.sounds.get(handle);
    return sound?.audio && this.music ? !sound.audio.paused && !sound.audio.ended : !!sound?.playing;
  }
  playAudio(handle, mode, restart) { this.playSound(this.sounds.get(handle), mode, restart); }
  seekMovie(handle, ms) { this.movies.seek(handle, ms); }
  playMovie(handle, mode) { this.movies.setPlaying(handle, true, !!(mode & 2)); }
  pauseMovie(handle) { this.movies.setPlaying(handle, false); }
  moviePlaying(handle) { return !!this.movies.active.get(handle)?.playing; }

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
