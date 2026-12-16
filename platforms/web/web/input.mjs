const keyFallbackNames = {
  Escape: 'Escape', Enter: 'Enter', Space: 'Space', Shift: 'ShiftLeft', Control: 'ControlLeft',
  ArrowUp: 'ArrowUp', ArrowDown: 'ArrowDown', ArrowLeft: 'ArrowLeft', ArrowRight: 'ArrowRight',
  Tab: 'Tab', Backspace: 'Backspace',
};

function resolveKeyCode(event) {
  if (event?.code && event.code !== 'Unidentified') return event.code;
  const key = String(event?.key || '');
  if (Object.hasOwn(keyFallbackNames, key)) return keyFallbackNames[key];
  if (/^[a-z]$/i.test(key)) return 'Key' + key.toUpperCase();
  if (/^[0-9]$/.test(key)) return 'Digit' + key;
  return '';
}

const scans = {
  Escape: 1, Digit1: 2, Digit2: 3, Digit3: 4, Digit4: 5, Digit5: 6, Digit6: 7, Digit7: 8, Digit8: 9, Digit9: 10, Digit0: 11, Minus: 12, Equal: 13, Backspace: 14, Tab: 15,
  KeyQ: 16, KeyW: 17, KeyE: 18, KeyR: 19, KeyT: 20, KeyY: 21, KeyU: 22, KeyI: 23, KeyO: 24, KeyP: 25, Enter: 28, NumpadEnter: 28, ControlLeft: 29, ControlRight: 29,
  KeyA: 30, KeyS: 31, KeyD: 32, KeyF: 33, KeyG: 34, KeyH: 35, KeyJ: 36, KeyK: 37, KeyL: 38, ShiftLeft: 42, ShiftRight: 42,
  KeyZ: 44, KeyX: 45, KeyC: 46, KeyV: 47, KeyB: 48, KeyN: 49, KeyM: 50, Space: 57, ArrowUp: 200, ArrowLeft: 203, ArrowRight: 205, ArrowDown: 208,
};

function gamepads() {
  let bits = 0;
  if (!navigator.getGamepads || !document.hasFocus()) return bits;
  for (const pad of navigator.getGamepads()) {
    if (!pad?.connected) continue;
    const { buttons, axes } = pad;
    if (buttons[0]?.pressed) bits |= 1;
    if (buttons[1]?.pressed) bits |= 2;
    if (buttons[4]?.pressed || buttons[6]?.value > .5) bits |= 4;
    if (buttons[9]?.pressed) bits |= 8;
    if (buttons[12]?.pressed || axes[1] < -.35) bits |= 16;
    if (buttons[13]?.pressed || axes[1] > .35) bits |= 32;
    if (buttons[14]?.pressed || axes[0] < -.35) bits |= 64;
    if (buttons[15]?.pressed || axes[0] > .35) bits |= 128;
    if (buttons[5]?.pressed) bits |= 256;
    if (buttons[3]?.pressed) bits |= 512;
    if (buttons[2]?.pressed) bits |= 1024;
    if (buttons[7]?.value > .5) bits |= 2048;
    if (buttons[8]?.pressed) bits |= 4096;
    if (buttons[10]?.pressed) bits |= 8192;
    if (buttons[11]?.pressed) bits |= 16384;
  }
  return bits;
}

export class Input {
  held = new Set();
  scene = 0;
  active = 0;

  bindWasm(core) {
    this.core = core;
    this.inputPtr = core._thkkd_input_ptr();
    for (const code of this.held) core.HEAPU8[this.inputPtr + scans[code]] = 1;
  }

  updateScene() { this.scene = this.core._thkkd_input_scene(); }
  isGameplay() { return !!(this.scene & 1); }
  get inBattle() { return !!(this.scene & 3); }
  get replaying() { return !!(this.scene & 4); }

  key(event, down) {
    const code = resolveKeyCode(event);
    if (!Object.hasOwn(scans, code)) return false;
    if (down) this.held.add(code);
    else this.held.delete(code);
    if (this.core) {
      const scan = scans[code];
      if (!down) {
        for (const other of this.held) if (scans[other] === scan) return true;
      }
      this.core.HEAPU8[this.inputPtr + scan] = Number(down);
    }
    return true;
  }

  clear() {
    this.held.clear();
    this.core?._thkkd_input_reset();
  }

  readBindings() {
    const c = this.core;
    const k = c._thkkd_bindings(0) >>> 2;
    const p = c._thkkd_bindings(1) >>> 2;
    const keys = c.HEAPU32.slice(k + 4, k + 9);
    [this.confirmKey, this.backKey, this.slowKey, this.pauseKey] = keys;
    this.confirmPad = 1 << c.HEAPU32[p + 4];
    this.backPad = (1 << c.HEAPU32[p + 5]) | (1 << c.HEAPU32[p + 7]);
    this.onBindingsChanged(Array.from(keys, scan => c.UTF8ToString(c._thkkd_key_label(scan))));
  }

  menuKey(event) {
    const key = scans[resolveKeyCode(event)];
    if (!key) return 0;
    if (key === this.confirmKey) return 1;
    return key === this.backKey || key === this.pauseKey ? -1 : 0;
  }

  menuPad() {
    const pad = gamepads();
    if (pad & this.backPad) return -1;
    return pad & this.confirmPad ? 1 : 0;
  }

  configure(options) {
    this.options = options;
    this.readBindings();
    this.core._thkkd_configure_touch(options.touchEnabled, options.mode, options.holdFire, options.slowToggle,
      options.doubleTapBombEnabled, options.touchSensitivity);
  }

  press(id, button) { this.core._thkkd_touch_press(id, button); }
  cancelPointer(id) { this.core._thkkd_touch_release(id, 0, 0, 0, 1); }

  touch(type, id, x, y) {
    const now = performance.now();
    if (type === 'down') this.core._thkkd_touch_down(id, x, y, now);
    else if (type === 'move') this.core._thkkd_touch_move(id, x, y, now, this.core.HEAPU8[this.inputPtr + this.slowKey]);
    else this.core._thkkd_touch_release(id, x, y, now, 0);
  }

  syncToWasm() {
    const active = this.core._thkkd_sample_input(gamepads(), performance.now());
    if (active !== this.active) {
      this.active = active;
      this.onButtonsChanged(!!(active & 1), !!(active & 8));
    }
  }
}
