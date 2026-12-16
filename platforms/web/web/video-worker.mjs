import createVideo from './video.mjs';

const ready = createVideo();
const movies = new Map();

class Movie {
  constructor(api, id, { archive, offset, size, loop }) {
    this.loop = loop;
    this.id = id;
    this.api = api;
    this.dir = '/movie-' + id;
    api.FS.mkdir(this.dir);
    api.FS.mount(api.WORKERFS, { blobs: [{ name: 'input.dxa', data: archive }] }, this.dir);
    this.handle = api.ccall('video_open', 'number', ['string', 'number', 'number'], [this.dir + '/input.dxa', offset, size]);
    if (!this.handle) {
      this.close();
      throw Error('无法打开背景视频');
    }
    this.width = api._video_width(this.handle);
    this.height = api._video_height(this.handle);
    this.buffer = new Uint8Array(this.width * this.height * 4);
    this.playing = false;
    this.seekId = 0;
    this.preview = true;
    this.schedule();
  }

  close() {
    clearTimeout(this.timer);
    if (this.handle) this.api._video_close(this.handle);
    this.api.FS.unmount(this.dir);
    this.api.FS.rmdir(this.dir);
  }

  play() {
    this.playing = true;
    this.origin = performance.now() - this.last;
    this.schedule();
  }

  pause() {
    this.playing = false;
    clearTimeout(this.timer);
    this.timer = null;
  }

  seek(ms, seekId) {
    clearTimeout(this.timer);
    this.timer = null;
    this.seekId = seekId;
    this.pending = null;
    this.preview = true;
    if (!this.api._video_seek(this.handle, ms, this.loop)) throw Error('背景视频定位失败');
    this.schedule();
  }

  schedule() {
    if (this.timer || (!this.preview && !this.playing)) return;
    if (this.pending == null) {
      this.pending = this.api._video_next(this.handle);
      if (this.pending < 0) {
        if (this.preview) throw Error('背景视频解码失败');
        if (this.loop) return this.seek(0, this.seekId);
        this.playing = false;
        postMessage({ id: this.id, ended: true, seekId: this.seekId });
        return;
      }
    }
    if (!this.buffer) return;
    const delay = this.preview ? 0 : this.origin + this.pending - performance.now();
    if (delay > 1) this.timer = setTimeout(() => this.send(), delay);
    else this.send();
  }

  transfer() {
    const pixels = this.buffer;
    pixels.set(this.api.HEAPU8.subarray(this.address, this.address + pixels.byteLength));
    postMessage({ id: this.id, width: this.width, height: this.height, pixels, seekId: this.seekId }, [pixels.buffer]);
    this.buffer = null;
  }

  send() {
    this.timer = null;
    this.address = this.api._video_pixels(this.handle);
    this.transfer();
    this.last = this.pending;
    if (this.preview) this.origin = performance.now() - this.last;
    this.preview = false;
    this.pending = null;
    this.schedule();
  }
}

self.onmessage = async ({ data }) => {
  const { id, type } = data;
  try {
    const api = await ready;
    if (type === 'open') {
      movies.set(id, new Movie(api, id, data));
      return;
    }
    const movie = movies.get(id);
    if (!movie) return;
    switch (type) {
      case 'play': movie.play(); break;
      case 'pause': movie.pause(); break;
      case 'seek': movie.seek(data.ms, data.seekId); break;
      case 'refresh': if (movie.buffer && movie.address) movie.transfer(); break;
      case 'release': movie.buffer = data.pixels; movie.schedule(); break;
      case 'close': movie.close(); movies.delete(id); break;
    }
  } catch (error) {
    movies.get(id)?.close();
    movies.delete(id);
    postMessage({ id, error: error.message });
  }
};
