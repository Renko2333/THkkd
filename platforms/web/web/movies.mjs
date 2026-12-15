const black = { width: 1, height: 1, data: new Uint8Array([0, 0, 0, 255]) };

export class Movies {
  constructor(host) {
    this.host = host;
    this.active = new Map();
    this.dirty = new Set();
  }

  prepare() {
    if (this.worker) return;
    this.worker = new Worker('./video-worker.mjs', { type: 'module' });
    this.worker.onerror = e => this.fail(e.message);
    this.worker.onmessage = ({ data }) => {
      const movie = this.active.get(data.id);
      if (!movie) return;
      if (data.error) {
        movie.playing = false;
        this.fail(data.error);
      } else if (data.ended) {
        if (data.seekId === movie.seekId) movie.playing = false;
      } else if (data.seekId === movie.seekId) {
        movie.frame = data;
        this.dirty.add(movie);
      } else this.release(data);
    };
  }

  fail(error) {
    this.host.emit('error', { error });
    document.querySelector('#error').textContent = error;
  }

  open(id, asset) {
    const movie = { id, asset, seekId: 0, playing: false, loop: false };
    this.active.set(id, movie);
    this.host.core._thkkd_set_graph_meta(id, 0, 0, 0, 0, 0, 1, 1, 0, 1);
    if (!this.host.seeking) this.load(movie);
  }

  load(movie) {
    const { id, asset } = movie;
    movie.graph = this.host.renderer.texture(black);
    if (asset.file.endsWith('.wmv')) {
      this.worker.postMessage({ type: 'open', id, blob: asset.blob });
    } else {
      const video = movie.video = document.createElement('video');
      video.muted = true;
      video.playsInline = true;
      video.onended = () => { movie.playing = false; };
      video.onerror = () => this.fail('背景视频解码失败');
      video.onloadeddata = video.onseeked = () => this.dirty.add(movie);
      if (video.requestVideoFrameCallback) {
        const mark = () => {
          this.dirty.add(movie);
          movie.ticket = video.requestVideoFrameCallback(mark);
        };
        movie.ticket = video.requestVideoFrameCallback(mark);
      } else video.ontimeupdate = video.onloadeddata;
      video.src = asset.url;
      video.load();
    }
  }

  release({ id, pixels }) {
    this.worker.postMessage({ type: 'release', id, pixels }, [pixels.buffer]);
  }

  seek(id, ms) {
    const movie = this.active.get(id);
    if (!movie) return;
    if (!movie.graph) this.load(movie);
    if (movie.video) movie.video.currentTime = ms / 1000;
    else {
      this.worker.postMessage({ type: 'seek', id, ms, seekId: ++movie.seekId });
      if (movie.frame) {
        this.dirty.delete(movie);
        this.release(movie.frame);
        movie.frame = null;
      }
    }
  }

  update(movie) {
    const play = movie.playing && !this.host.suspended && !this.host.seeking;
    if (!movie.graph) {
      if (!play) return;
      this.load(movie);
    }
    if (movie.video) {
      movie.video.loop = movie.loop;
      if (play) this.host.playMedia(movie);
      else {
        movie.playSerial = (movie.playSerial || 0) + 1;
        movie.video.pause();
      }
    } else {
      this.worker.postMessage({ type: play ? 'play' : 'pause', id: movie.id, loop: movie.loop });
    }
  }

  setPlaying(id, playing, loop = false) {
    const movie = this.active.get(id);
    if (!movie) return;
    movie.playing = playing;
    movie.loop = loop;
    this.update(movie);
  }

  syncPlayback() {
    for (const movie of this.active.values()) if (movie.playing) this.update(movie);
  }

  upload() {
    if (!this.dirty.size) return;
    const gl = this.host.renderer.gl;
    for (const movie of this.dirty) {
      const { id, graph, video, frame } = movie;
      if (video && video.readyState < 2) continue;
      const width = video ? video.videoWidth : frame.width;
      const height = video ? video.videoHeight : frame.height;
      gl.bindTexture(gl.TEXTURE_2D, graph.texture);
      if (width !== graph.width || height !== graph.height) {
        graph.width = width;
        graph.height = height;
        gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, width, height, 0, gl.RGBA, gl.UNSIGNED_BYTE, null);
        this.host.core._thkkd_set_graph_meta(id, graph.texId, width, height, 0, 0, 1, 1, 0, 1);
      }
      if (video) gl.texSubImage2D(gl.TEXTURE_2D, 0, 0, 0, gl.RGBA, gl.UNSIGNED_BYTE, video);
      else {
        gl.texSubImage2D(gl.TEXTURE_2D, 0, 0, 0, width, height, gl.RGBA, gl.UNSIGNED_BYTE, frame.pixels);
        this.release(frame);
        movie.frame = null;
      }
    }
    this.dirty.clear();
  }

  restore() {
    for (const movie of this.active.values()) {
      if (!movie.graph) continue;
      movie.graph = this.host.renderer.texture(black, movie.graph.texId);
      if (movie.video) this.dirty.add(movie);
      else if (!movie.frame) this.worker.postMessage({ type: 'refresh', id: movie.id });
    }
    this.upload();
  }

  close(id) {
    const movie = this.active.get(id);
    if (!movie) return;
    this.dirty.delete(movie);
    this.active.delete(id);
    if (!movie.graph) return;
    const video = movie.video;
    if (video) {
      movie.playing = false;
      if (movie.ticket != null) video.cancelVideoFrameCallback(movie.ticket);
      video.onloadeddata = video.onended = video.ontimeupdate = video.onerror = video.onseeked = null;
      video.pause();
      video.removeAttribute('src');
      video.load();
    } else this.worker.postMessage({ type: 'close', id });
    this.host.renderer.releaseTexture(movie.graph);
  }

  clear() {
    for (const id of this.active.keys()) this.close(id);
  }
}
