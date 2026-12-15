export function installDisplay(canvas, onFit) {
  const stage = canvas.parentElement;
  const pad = document.querySelector('#pad');
  const buttons = [...pad.children];
  const store = 'thkkd-touch-layout';
  let core, touch = false, scale = 1, bounds, initial;

  function position(element, x, y, w, h) {
    element.style.left = x / scale + 'px';
    element.style.top = y / scale + 'px';
    element.style.width = w / scale + 'px';
    element.style.height = h / scale + 'px';
  }

  function fit() {
    scale = devicePixelRatio;
    bounds = stage.getBoundingClientRect();
    const w = Math.round(bounds.width * scale), h = Math.round(bounds.height * scale);
    if (w < 4 || h < 3) return;
    if (touch && core) {
      const start = core._thkkd_layout(w, h) >>> 2;
      const data = core.HEAPF32;
      for (let i = 0; i <= buttons.length; ++i) {
        const offset = start + i * 4;
        position(i ? buttons[i - 1] : canvas, data[offset], data[offset + 1], data[offset + 2], data[offset + 3]);
      }
    } else {
      const unit = Math.floor(Math.min(w / 4, h / 3));
      position(canvas, Math.round((w - unit * 4) / 2), Math.round((h - unit * 3) / 2), unit * 4, unit * 3);
    }
    onFit();
  }

  function positions() {
    const index = core._thkkd_positions() >>> 2;
    return core.HEAPF32.subarray(index, index + 10);
  }

  const observer = new ResizeObserver(fit);
  observer.observe(stage);
  fit();
  return {
    bind(module) {
      core = module;
      const saved = JSON.parse(localStorage.getItem(store) || 'null');
      if (Array.isArray(saved) && saved.length === 10 && saved.every(n => Number.isFinite(n) && n >= 0 && n <= 1)) positions().set(saved);
    },
    enable(enabled) {
      touch = enabled;
      pad.classList.toggle('desktop', !enabled);
      fit();
    },
    check() { if (scale !== devicePixelRatio) fit(); },
    move(i, cx, cy) {
      core._thkkd_layout_move(i, (cx - bounds.left) * scale, (cy - bounds.top) * scale);
      fit();
    },
    beginEdit() { initial = positions().slice(); },
    undo() { positions().set(initial); fit(); },
    reset() { core._thkkd_layout_reset(); fit(); },
    save() { localStorage.setItem(store, JSON.stringify(Array.from(positions()))); },
    dispose() { observer.disconnect(); }
  };
}
