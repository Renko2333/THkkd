import settings from './settings.mjs';

const $ = id => document.getElementById(id);
const modes = ['touch', 'touch-unlimited', 'joystick-free'];

function buildMenu() {
  for (const group of settings) {
    const section = document.createElement('div');
    section.className = 'group';
    const heading = document.createElement('h2');
    heading.textContent = group.title;
    section.append(heading);
    let parent = section;
    for (const item of group.items) {
      if (!('default' in item)) {
        const button = document.createElement('button');
        button.id = item.id;
        button.textContent = item.label;
        parent.append(button);
        continue;
      }
      const label = document.createElement('label');
      const control = document.createElement(item.choices ? 'select' : 'input');
      control.id = item.id;
      label.append(item.label, control);
      if (item.choices) {
        item.choices.forEach((name, i) => control.add(new Option(name, modes[i])));
        control.selectedIndex = item.default;
      } else if (item.id === 'gain') {
        Object.assign(control, { type: 'range', min: item.min, max: item.max, value: item.default });
        label.append(document.createElement('output'));
      } else {
        control.type = 'checkbox';
        control.setAttribute('role', 'switch');
        control.checked = item.default;
      }
      parent.append(label);
      if (item.id === 'touch') {
        parent = document.createElement('div');
        parent.id = 'movement';
        section.append(parent);
      }
    }
    $('settings').append(section);
  }
}

export function controls(input, display, actions) {
  buildMenu();
  const dialog = document.querySelector('dialog');
  const status = dialog.querySelector('[role=status]');
  const bar = dialog.querySelector('progress');
  const key = 'thkkd-controls';
  const saved = JSON.parse(localStorage.getItem(key) || '{}');
  const fields = {
    hitbox: 'alwaysHitbox', music: 'musicEnabled', touch: 'touchEnabled', holdFire: 'holdFire',
    slowToggle: 'slowToggle', doubleTapBomb: 'doubleTapBombEnabled'
  };
  $('touch').checked &&= matchMedia('(any-pointer: coarse)').matches;
  for (const [id, name] of Object.entries(fields)) $(id).checked = saved[name] ?? $(id).checked;
  if (saved.limitPresentationTo60 !== undefined) $('smooth').checked = !saved.limitPresentationTo60;
  if (modes.includes(saved.touchMovementMode)) $('mode').value = saved.touchMovementMode;
  if (saved.touchSensitivity !== undefined) $('gain').value = saved.touchSensitivity;
  function readOptions() {
    const values = { touchSensitivity: +$('gain').value, touchMovementMode: $('mode').value,
      limitPresentationTo60: !$('smooth').checked };
    for (const [id, name] of Object.entries(fields)) values[name] = $(id).checked;
    return values;
  }
  let options = readOptions();
  let ready = false, worker, editing = false;
  const pad = $('pad');
  input.onButtonsChanged = (fire, slow) => {
    $('fire').classList.toggle('engaged', fire);
    $('focus').classList.toggle('engaged', slow);
  };
  const dragging = new Map();
  const refresh = () => {
    pad.hidden = !ready;
    $('movement').hidden = !$('touch').checked;
    dialog.querySelector('output').value = $('gain').value + '%';
  };
  dialog.oninput = refresh;
  function show() {
    $('settings').hidden = $('close').hidden = !ready;
    dialog.classList.toggle('in-game', ready);
    $('heading').textContent = ready ? '游戏设置' : '東方海恵堂';
    $('choose').hidden = ready;
    status.textContent = '';
    refresh();
    if (ready) actions.pause();
    dialog.showModal();
  }
  function close(edit = false) {
    if (worker || !ready) return;
    options = readOptions();
    localStorage.setItem(key, JSON.stringify(options));
    dialog.close();
    editing = edit;
    pad.classList.toggle('editing', editing);
    $('reset').hidden = $('done').hidden = !editing;
    display.enable(options.touchEnabled);
    if (!editing) actions.resume(options);
    refresh();
  }
  $('close').onclick = () => close();
  $('edit').onclick = () => close(true);
  $('done').onclick = () => {
    dragging.clear();
    display.save();
    close();
  };
  $('reset').onclick = () => display.reset();
  dialog.oncancel = event => { event.preventDefault(); close(); };
  $('menu').onclick = () => { if (!editing) show(); };
  $('reimport').onclick = $('choose').onclick = () => $('archives').click();
  $('play').onclick = () => $('replay').click();
  $('restart').onclick = () => {
    if (!input.onRestart()) status.textContent = '请先在关卡中暂停。';
    else close();
  };
  $('replay').onchange = async event => {
    const file = event.target.files[0];
    event.target.value = '';
    if (!file) return;
    try { await actions.replay(file); close(); }
    catch (error) { status.textContent = error.message; }
  };
  function finish(message) {
    worker?.terminate();
    worker = null;
    $('choose').hidden = ready;
    dialog.classList.remove('busy');
    $('settings').hidden = $('close').hidden = !ready;
    $('cancel').hidden = bar.hidden = true;
    status.textContent = message;
  }
  $('cancel').onclick = () => finish('');
  $('archives').onchange = event => {
    const files = [...event.target.files];
    event.target.value = '';
    if (!files.length) return;
    dialog.classList.add('busy');
    worker = new Worker('./import-worker.mjs', { type: 'module' });
    $('settings').hidden = $('close').hidden = $('choose').hidden = true;
    $('cancel').hidden = bar.hidden = false;
    bar.value = 0;
    status.textContent = '正在读取资源';
    worker.onerror = e => finish(e.message || '无法启动资源导入');
    worker.onmessage = async ({ data }) => {
      if (data.error) return finish(data.error);
      if (data.complete) {
        try { await actions.sync(); location.reload(); }
        catch (error) { finish(error.message); }
        return;
      }
      if (data.committing) $('cancel').hidden = true;
      bar.value = data.value;
      status.textContent = data.message + '  ·  ' + Math.round(data.value * 100) + '%';
    };
    worker.postMessage(files);
  };
  const canvas = document.querySelector('canvas');
  function pointer(e, type) {
    if (!options.touchEnabled || !ready || dialog.open || editing) return;
    if (type === 'down') canvas.setPointerCapture(e.pointerId);
    else if (!canvas.hasPointerCapture(e.pointerId)) return;
    const { left, top, width, height } = canvas.getBoundingClientRect();
    input.command({ command: 'direct-touch', id: e.pointerId, type, x: (e.clientX - left) / width, y: (e.clientY - top) / height });
  }
  for (const type of ['down', 'move', 'up']) canvas.addEventListener('pointer' + type, e => pointer(e, type));
  canvas.onlostpointercapture = event => input.cancelPointer(event.pointerId);
  [...pad.children].slice(0, 5).forEach((button, i) => {
    const code = button.dataset.key;
    button.onpointerdown = e => {
      if (!ready || dialog.open || e.button !== 0) return;
      button.setPointerCapture(e.pointerId);
      button.classList.add('active');
      if (editing) {
        const rect = button.getBoundingClientRect();
        dragging.set(e.pointerId, { dx: rect.left + rect.width / 2 - e.clientX, dy: rect.top + rect.height / 2 - e.clientY });
      } else if (code) {
        input.button(code, e.pointerId, true);
      }
    };
    button.onpointermove = e => {
      const drag = dragging.get(e.pointerId);
      if (drag) display.move(i, e.clientX + drag.dx, e.clientY + drag.dy);
    };
    button.onlostpointercapture = e => {
      dragging.delete(e.pointerId);
      button.classList.remove('active');
      if (code) input.button(code, e.pointerId, false);
    };
    button.oncontextmenu = event => event.preventDefault();
  });
  addEventListener('blur', () => {
    dragging.clear();
    for (const element of pad.children) element.classList.remove('active');
  });
  return {
    exited() {
      ready = false;
      dialog.classList.remove('in-game');
      pad.hidden = true;
      $('install').hidden = true;
      $('again').hidden = false;
      $('again').onclick = () => location.reload();
      $('heading').textContent = '東方海恵堂';
      $('close').hidden = $('settings').hidden = true;
      dialog.showModal();
    },
    get options() { return options; }, get open() { return dialog.open || editing; },
    importOnly: show,
    ready() { ready = true; display.enable(options.touchEnabled); refresh(); }
  };
}
