const black = { width: 1, height: 1, data: new Uint8Array([0, 0, 0, 255]) };

export class Movies {
  constructor(host) {
    this.host = host;
    this.active = new Map();
    this.slots = [];
    this.handles = [];
    this.serial = 0;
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

  open(slot, asset, loop) {
    const handle = this.handles[slot] ??= this.host.next++;
    const id = ++this.serial;
    const movie = { id, slot, handle, asset, seekId: 0, playing: false, loop };
    this.slots[slot] = movie;
    this.active.set(id, movie);
    if (!this.host.seeking) this.load(movie);
    return handle;
  }

  load(movie) {
    const { id, asset } = movie;
    movie.graph = this.host.renderer.texture(black);
    this.worker.postMessage({ type: 'open', id, loop: movie.loop, ...asset });
  }

  release({ id, pixels }) {
    this.worker.postMessage({ type: 'release', id, pixels }, [pixels.buffer]);
  }

  seek(slot, ms) {
    const movie = this.slots[slot];
    if (!movie.graph) this.load(movie);
    this.worker.postMessage({ type: 'seek', id: movie.id, ms, seekId: ++movie.seekId });
    if (movie.frame) {
      this.dirty.delete(movie);
      this.release(movie.frame);
      movie.frame = null;
    }
  }

  update(movie) {
    const play = movie.playing && !this.host.suspended && !this.host.seeking;
    if (!movie.graph) {
      if (!play) return;
      this.load(movie);
    }
    this.worker.postMessage({ type: play ? 'play' : 'pause', id: movie.id });
  }

  setPlaying(slot, playing) {
    const movie = this.slots[slot];
    movie.playing = playing;
    this.update(movie);
  }

  syncPlayback() {
    for (const movie of this.active.values()) if (movie.playing) this.update(movie);
  }

  upload() {
    if (!this.dirty.size) return;
    const gl = this.host.renderer.gl;
    for (const movie of this.dirty) {
      const { handle, graph, frame } = movie;
      const { width, height } = frame;
      gl.bindTexture(gl.TEXTURE_2D, graph.texture);
      if (width !== graph.width || height !== graph.height) {
        graph.width = width;
        graph.height = height;
        gl.texImage2D(gl.TEXTURE_2D, 0, gl.RGBA, width, height, 0, gl.RGBA, gl.UNSIGNED_BYTE, null);
        this.host.core._thkkd_set_graph_meta(handle, graph.texId, width, height, 0, 0, 1, 1, 0, 1);
      }
      gl.texSubImage2D(gl.TEXTURE_2D, 0, 0, 0, width, height, gl.RGBA, gl.UNSIGNED_BYTE, frame.pixels);
      this.release(frame);
      movie.frame = null;
    }
    this.dirty.clear();
  }

  restore() {
    for (const movie of this.active.values()) {
      if (!movie.graph) continue;
      movie.graph = this.host.renderer.texture(black, movie.graph.texId);
      if (!movie.frame) this.worker.postMessage({ type: 'refresh', id: movie.id });
    }
    this.upload();
  }

  close(slot) {
    const movie = this.slots[slot];
    this.slots[slot] = null;
    this.dirty.delete(movie);
    this.active.delete(movie.id);
    if (!movie.graph) return;
    this.worker.postMessage({ type: 'close', id: movie.id });
    this.host.renderer.releaseTexture(movie.graph);
    this.host.core._thkkd_remove_graph_meta(movie.handle);
  }

  clear() {
    for (const movie of this.active.values()) this.close(movie.slot);
    this.slots.length = this.handles.length = 0;
  }
}
