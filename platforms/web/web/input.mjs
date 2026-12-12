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

function createNativeKeyboard({ accept = () => true, send }) {
  const held = new Map();
  return {
    event(event, down, source = 'native') {
      const code = resolveKeyCode(event);
      if (!code || !accept(code)) return false;
      let owners = held.get(code);
      if (down) {
        if (!owners) held.set(code, owners = new Set());
        owners.add(source);
      } else if (owners) {
        owners.delete(source);
        if (!owners.size) held.delete(code);
      }
      send(code, held.has(code));
      return true;
    },
    clear() {
      const active = [...held.keys()];
      held.clear();
      for (const code of active) send(code, false);
    },
  };
}

const scans = {
  Escape: 1, Digit1: 2, Digit2: 3, Digit3: 4, Digit4: 5, Digit5: 6, Digit6: 7, Digit7: 8, Digit8: 9, Digit9: 10, Digit0: 11, Minus: 12, Equal: 13, Backspace: 14, Tab: 15,
  KeyQ: 16, KeyW: 17, KeyE: 18, KeyR: 19, KeyT: 20, KeyY: 21, KeyU: 22, KeyI: 23, KeyO: 24, KeyP: 25, Enter: 28, ControlLeft: 29, ControlRight: 29,
  KeyA: 30, KeyS: 31, KeyD: 32, KeyF: 33, KeyG: 34, KeyH: 35, KeyJ: 36, KeyK: 37, KeyL: 38, ShiftLeft: 42, ShiftRight: 42,
  KeyZ: 44, KeyX: 45, KeyC: 46, KeyV: 47, KeyB: 48, KeyN: 49, KeyM: 50, Space: 57, ArrowUp: 200, ArrowLeft: 203, ArrowRight: 205, ArrowDown: 208,
};
const defaultBindings = [1, 2, 3, 0, 5, 4, 11, 13, 6];
const fieldScale = { x: 640, y: 480 };
const tapDistance = (x, y, s) => Math.hypot(x * s.x, y * s.y);
const clamp = (value, min, max) => Math.min(max, Math.max(min, value));
const clampTarget = target => ({ x: clamp(target.x, 8, 376), y: clamp(target.y, 16, 432) });

class TouchButton {
  pointers = new Set();
  toggled = false;

  configure(toggle) {
    if (this.toggle !== toggle) this.toggled = false;
    this.toggle = toggle;
    this.pointers.clear();
  }

  press(id) {
    if (this.toggle && !this.pointers.size) this.toggled = !this.toggled;
    this.pointers.add(id);
  }

  get active() {
    return this.toggle ? this.toggled : this.pointers.size > 0;
  }
}

export class Input {
  constructor(ready = () => true) {
    this.owners = new Map();
    this.pulses = new Map();
    this.options = {};
    this.controls = {};
    this.fire = new TouchButton();
    this.slow = new TouchButton();
    this.pointers = new Map();
    this.ready = ready;
    this.target = null;
    this.player = null;
    this.core = null;
    this.inputPtr = 0;
    this.keyboard = createNativeKeyboard({
      accept: code => Object.hasOwn(scans, code),
      send: (code, down) => this.key(code, down, 'keyboard'),
    });
  }

  bindWasm(core) {
    this.core = core;
    this.inputPtr = core._thkkd_input_ptr();
  }

  readPlayerFromWasm() {
    if (!this.core || !this.inputPtr) return this.player;
    const fBase = this.inputPtr >>> 3;
    const x = this.core.HEAPF64[fBase + 38]; // offset 304 / 8 = 38
    const y = this.core.HEAPF64[fBase + 39]; // offset 312 / 8 = 39
    if (x !== 0 || y !== 0 || this.player) this.player = { x, y };
    const fast = this.core.HEAPF64[fBase + 43]; // offset 344 / 8 = 43
    const slow = this.core.HEAPF64[fBase + 44]; // offset 352 / 8 = 44
    if (fast > 0 && slow > 0) this.playerSpeeds = { fast, slow };
    if (this.core.HEAPU8[this.inputPtr + 263]) {
      this.reanchorTouch = true;
      this.core.HEAPU8[this.inputPtr + 263] = 0;
    }
    return this.player;
  }

  key(code, down, source) {
    let set = this.owners.get(code);
    if (down) {
      if (!set) this.owners.set(code, set = new Set());
      set.add(source);
    } else if (set) {
      set.delete(source);
      if (!set.size) this.owners.delete(code);
    }
    const scan = scans[code];
    if (scan !== undefined && this.core && this.inputPtr && !this.replaying) {
      this.core.HEAPU8[this.inputPtr + scan] = this.owners.has(code) ? 1 : 0;
    }
  }

  pulse(code, ticks = 2) {
    this.pulses.set(code, code === 'KeyZ' && !this.isGameplay?.() ? -ticks : ticks);
  }

  cancelPointer(id) {
    if (!this.pointers.has(id)) return;
    if (this.pointers.keys().next().value === id) {
      this.controls.joystickX = this.controls.joystickY = 0;
      this.target = null;
    }
    this.lastTap = null;
    this.pointers.delete(id);
  }

  clearTouch() {
    for (const [code, set] of this.owners)
      for (const source of [...set])
        if (source === 'touch' || source === 'joystick') this.key(code, false, source);
    this.pulses.clear();
    this.pointers.clear();
    this.fire.pointers.clear();
    this.slow.pointers.clear();
    this.controls = {
      ...this.controls,
      fireEnabled: false,
      focusEnabled: false,
      joystickX: 0,
      joystickY: 0,
    };
    this.target = null;
    this.lastTap = null;
    this.motionBlocked = false;
    this.reanchorTouch = false;
  }

  clear() {
    this.keyboard.clear();
    this.owners.clear();
    this.clearTouch();
    this.padBits = 0;
    this.confirmRelease = false;
    this.confirmHeld = false;
    this.dialogueAdvance = false;
    this.dialogueRouting = false;
  }

  resetRecording() {
    this.restartDown = false;
    this.player = null;
    this.target = null;
    this.motionBlocked = false;
    this.reanchorTouch = false;
    this.core?._thkkd_reset_motion?.();
  }

  configure(options) {
    this.options = options;
    this.fire.configure(options.touchEnabled && !options.holdFire);
    this.slow.configure(options.touchEnabled && options.slowToggle);
    this.clearTouch();
  }

  button(code, id, down) {
    if (!down) {
      if (code === 'KeyZ') this.fire.pointers.delete(id);
      if (code === 'ShiftLeft') this.slow.pointers.delete(id);
    } else if (code === 'KeyZ') {
      if (this.isGameplay() && !this.replaying) this.fire.press(id);
      else this.pulse(code);
    } else if (code === 'ShiftLeft') {
      if (!this.replaying) this.slow.press(id);
    } else {
      this.pulse(code, 3);
    }
  }

  isSlowActive() {
    return !!(this.controls.focusEnabled || this.slow.active || this.pointers.size >= 2
      || this.owners.has('ShiftLeft')
      || this.owners.has('ShiftRight')
      || (this.padBits & (1 << 2)));
  }

  movesPlayer() {
    return !this.replaying && (this.isGameplay?.() === true || this.isDialogue?.() === true);
  }

  syncTouchOwners() {
    const enabled = this.options.touchEnabled === true && !this.replaying;
    const digital = enabled && this.options.touchMovementMode !== 'joystick-free';
    const fire = enabled && (this.fire.active || !!this.controls.fireEnabled) && this.isGameplay?.() === true;
    const slow = enabled && (this.slow.active || !!this.controls.focusEnabled || this.pointers.size >= 2);
    this.key('KeyZ', fire, 'touch');
    this.key('ShiftLeft', slow, 'touch');
    if (fire !== this.showFire || slow !== this.showSlow) {
      this.showFire = fire;
      this.showSlow = slow;
      this.onButtonsChanged?.(fire, slow);
    }
    if (!this.controls.joystickX && !this.controls.joystickY && !this.joystickActive) return;
    this.joystickActive = digital && !!(this.controls.joystickX || this.controls.joystickY);
    this.key('ArrowLeft', digital && this.controls.joystickX < -.22, 'joystick');
    this.key('ArrowRight', digital && this.controls.joystickX > .22, 'joystick');
    this.key('ArrowUp', digital && this.controls.joystickY < -.22, 'joystick');
    this.key('ArrowDown', digital && this.controls.joystickY > .22, 'joystick');
  }

  command(m) {
    switch (m.command) {
    case 'keyboard': this.keyboard.event(m, !!m.down, 'hosted'); return true;
    case 'keyboard-clear': this.keyboard.clear(); return true;
    case 'touch-cancel': this.clearTouch(); this.syncTouchOwners(); return true;
    case 'touch-controls': {
      if (!Number.isFinite(m.touchSensitivity) || m.touchSensitivity < 100 || m.touchSensitivity > 300) throw Error('触控灵敏度应为 100–300%');
      if (this.options.touchEnabled === true) {
        if (this.controls.bombSerial !== undefined && m.bombSerial !== this.controls.bombSerial) this.pulse('KeyX');
        if (this.controls.escapeSerial !== undefined && m.escapeSerial !== this.controls.escapeSerial) this.pulse('Escape');
      }
      this.controls = { ...m };
      this.syncTouchOwners();
      return true;
    }
    case 'direct-touch': {
      if (!['down', 'move', 'up'].includes(m.type) || !Number.isFinite(m.x) || !Number.isFinite(m.y) || !Number.isSafeInteger(m.id)) throw Error('触控坐标无效');
      if (this.options.touchEnabled !== true) return true;
      this.readPlayerFromWasm();
      const s = fieldScale;
      const old = this.pointers.get(m.id);
      if (m.type === 'down') {
        if (!this.pointers.size) this.menuBackSent = false;
        const now = performance.now();
        const gameplay = !this.replaying && this.isGameplay?.() === true;
        const doubleTap = gameplay && this.options.doubleTapBombEnabled && !this.pointers.size && this.lastTap
          && now - this.lastTap.time < 280 && tapDistance(m.x - this.lastTap.x, m.y - this.lastTap.y, s) < 38.4;
        if (doubleTap) this.pulse('KeyX', 3);
        this.pointers.set(m.id, { x: m.x, y: m.y, startX: m.x, startY: m.y, time: now, gesture: false,
          tapCandidate: gameplay && this.options.doubleTapBombEnabled && !doubleTap });
        if (this.pointers.size > 1) for (const pointer of this.pointers.values()) pointer.multi = true;
        if (this.pointers.size === 1 && this.player) this.target = clampTarget(this.player);
        this.lastTap = null;
      } else if (m.type === 'move' && old) {
        old.moved ||= tapDistance(m.x - old.startX, m.y - old.startY, s) > 8;
        const primary = this.pointers.keys().next().value === m.id;
        const moving = this.movesPlayer();
        if (primary && moving && this.options.touchMovementMode === 'joystick-free') {
          this.controls.joystickX = clamp((m.x - old.startX) * s.x / (s.y * .12), -1, 1);
          this.controls.joystickY = clamp((m.y - old.startY) / .12, -1, 1);
        } else if (primary && moving && this.player) {
          if (!this.target || this.reanchorTouch) this.target = clampTarget(this.player);
          this.reanchorTouch = false;
          const speeds = this.speeds?.() || this.playerSpeeds;
          const unlimited = this.options.touchMovementMode === 'touch-unlimited';
          const slowScale = !unlimited && this.isSlowActive() && speeds?.fast > 0 && speeds?.slow > 0 ? speeds.slow / speeds.fast : 1;
          const gain = ((this.controls.touchSensitivity || this.options.touchSensitivity || 100) / 100) * slowScale;
          this.target.x = clamp(this.target.x + (m.x - old.x) * s.x * gain, 8, 376);
          this.target.y = clamp(this.target.y + (m.y - old.y) * s.y * gain, 16, 432);
        } else if (!moving && !old.gesture && !old.multi) {
          const dx = (m.x - old.startX) * s.x, dy = (m.y - old.startY) * s.y;
          if (Math.hypot(dx, dy) > 36) {
            this.pulse(Math.abs(dx) > Math.abs(dy) ? dx > 0 ? 'ArrowRight' : 'ArrowLeft' : dy > 0 ? 'ArrowDown' : 'ArrowUp');
            old.gesture = true;
          }
        }
        old.x = m.x;
        old.y = m.y;
      } else if (m.type === 'up' && old) {
        if (!this.isGameplay?.() && !old.moved && !old.gesture && tapDistance(m.x - old.startX, m.y - old.startY, s) <= 8) {
          if (old.multi) { if (!this.movesPlayer() && !this.menuBackSent) { this.pulse('KeyX'); this.menuBackSent = true; } }
          else this.pulse('KeyZ');
        }
        if (this.options.touchMovementMode === 'joystick-free' && this.pointers.keys().next().value === m.id) {
          this.controls.joystickX = this.controls.joystickY = 0;
        }
        this.lastTap = old.tapCandidate && !old.multi && !this.replaying && this.isGameplay?.() && !old.moved && !old.gesture && performance.now() - old.time < 280 && tapDistance(m.x - old.startX, m.y - old.startY, s) <= 8
          ? { x: m.x, y: m.y, time: performance.now() } : null;
        this.pointers.delete(m.id);
        if (!this.pointers.size) this.target = null;
      }
      return true;
    }
    default: return false;
    }
  }

  padState() {
    if (!this.padBits && !this.dialogueRouting && !this.confirmRelease) return 0;
    const bindings = this.bindings?.() || defaultBindings, indices = [4, 5, 6, 7, 2, 3, 0, 1, 8, 4];
    let bitmap = 0;
    indices.forEach((binding, index) => {
      const bit = bindings[binding];
      if (index === 9 && this.isGameplay?.()) return;
      if ((this.padBits & (1 << index)) && Number.isInteger(bit) && bit >= 0 && bit < 16) bitmap |= 1 << bit;
    });
    if (this.confirmRelease) bitmap &= ~(1 << bindings[4]);
    if (this.dialogueRouting) {
      bitmap &= ~(1 << bindings[8]);
      if (this.dialogueAdvance) bitmap |= 1 << bindings[8];
    }
    return bitmap;
  }

  sample(output) {

    if (this.options.touchEnabled) this.syncTouchOwners();
    for (const code of this.owners.keys()) if (scans[code] !== undefined) output[scans[code]] = 1;
    let bits = 0;
    const pads = navigator.getGamepads?.() || [];
    for (const pad of pads) if (pad?.connected && this.ready() && (typeof document === 'undefined' || document.hasFocus())) {
      const held = i => !!pad.buttons[i]?.pressed;
      [held(0), held(1), held(4) || held(6), held(9), held(12) || pad.axes[1] < -.35, held(13) || pad.axes[1] > .35, held(14) || pad.axes[0] < -.35, held(15) || pad.axes[0] > .35, held(5)]
        .forEach((yes, index) => { if (yes) bits |= 1 << index; });
    }
    if (!this.isGameplay?.() && (bits & (1 << 9)) && !(this.padBits & (1 << 9))) this.pulse('KeyZ');
    this.padBits = bits;
    if (bits & (1 << 10)) output[46] = 1;
    if (bits & (1 << 11)) output[19] = 1;
    if (!this.isGameplay?.() && output[28]) output[44] = 1;
    this.confirmRelease = false;
    for (const [code, ticks] of this.pulses) {
      if (ticks < 0) {
        output[scans[code]] = 0;
        if (code === 'KeyZ') this.confirmRelease = true;
        this.pulses.set(code, -ticks);
      } else {
        output[scans[code]] = 1;
        if (ticks <= 1) this.pulses.delete(code);
        else this.pulses.set(code, ticks - 1);
      }
    }
    if (this.pointers.size && !this.isGameplay?.()) {
      for (const pointer of this.pointers.values()) {
        if (!pointer.gesture && !pointer.moved && !pointer.multi && performance.now() - pointer.time > 350) output[29] = 1;
      }
    }
    const confirm = !!output[44] || !this.confirmRelease && !!(bits & ((1 << 0) | (1 << 9)));
    this.dialogueRouting = this.isDialogue?.() === true;
    if (this.dialogueRouting) {
      const skip = !!output[29] || !!(bits & (1 << 8));
      output[29] = 0;
      this.dialogueAdvance = confirm && !this.confirmHeld || skip && !this.dialogueAdvance;
    } else {
      this.dialogueAdvance = false;
    }
    this.confirmHeld = confirm;
    if (output[19] && !this.restartDown) this.onRestart?.();
    this.restartDown = !!output[19];
  }

  syncToWasm() {
    const core = this.core;
    if (!core) return;
    if (!this.inputPtr) this.inputPtr = core._thkkd_input_ptr();
    const ptr = this.inputPtr;
    const keySlice = core.HEAPU8.subarray(ptr, ptr + 256);
    keySlice.fill(0);
    this.sample(keySlice);

    const U8 = core.HEAPU8;
    const U32 = core.HEAPU32;
    U32[(ptr + 256) >>> 2] = this.padState();

    const touchOn = this.options.touchEnabled && !this.replaying;
    U8[ptr + 260] = touchOn ? 1 : 0;
    if (touchOn) {
      const mode = this.options.touchMovementMode === 'touch-unlimited' ? 1
        : this.options.touchMovementMode === 'joystick-free' ? 2 : 0;
      U8[ptr + 261] = mode;
      U8[ptr + 262] = mode !== 2 && this.pointers.size > 0 ? 1 : 0;
      U8[ptr + 263] = this.reanchorTouch ? 1 : 0;
      const F64 = core.HEAPF64;
      const fBase = ptr >>> 3;
      F64[fBase + 34] = this.target ? this.target.x : 0;
      F64[fBase + 35] = this.target ? this.target.y : 0;
      F64[fBase + 36] = Number(this.controls.joystickX) || 0;
      F64[fBase + 37] = Number(this.controls.joystickY) || 0;
    }
  }
}
