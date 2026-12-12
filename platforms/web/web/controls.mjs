export function controls(input, display, actions) {
  const $ = id => document.getElementById(id);
  const dialog = document.querySelector('dialog');
  const status = dialog.querySelector('[role=status]');
  const bar = dialog.querySelector('progress');
  const key = 'thkkd-controls';
  const options = {
    touchEnabled: matchMedia('(any-pointer: coarse)').matches,
    touchSensitivity: 100, touchMovementMode: 'touch', alwaysHitbox: false,
    doubleTapBombEnabled: false, limitPresentationTo60: false, ...JSON.parse(localStorage.getItem(key) || '{}')
  };
  let ready = false, worker, editing = false;
  const pad = $('pad');
  const chooseLabel = $('choose').querySelector('span');
  const dragging = new Map();
  const refresh = () => {
    pad.hidden = !ready;
    $('movement').hidden = !$('touch').checked;
    dialog.querySelector('output').value = $('gain').value + '%';
  };
  $('smooth').checked = !options.limitPresentationTo60;
  $('hitbox').checked = options.alwaysHitbox;
  $('touch').checked = options.touchEnabled;
  $('doubleTapBomb').checked = options.doubleTapBombEnabled;
  $('mode').value = options.touchMovementMode;
  $('gain').value = options.touchSensitivity;
  dialog.oninput = refresh;
  function show() {
    $('settings').hidden = $('close').hidden = !ready;
    dialog.classList.toggle('in-game', ready);
    $('heading').textContent = ready ? '游戏设置' : '東方海恵堂';
    chooseLabel.textContent = ready ? '重新导入资源' : '导入游戏资源';
    status.textContent = '';
    refresh();
    if (ready) actions.pause();
    dialog.showModal();
  }
  function close(edit = false) {
    if (worker || !ready) return;
    Object.assign(options, { touchEnabled: $('touch').checked, touchSensitivity: +$('gain').value,
      touchMovementMode: $('mode').value, doubleTapBombEnabled: $('doubleTapBomb').checked,
      alwaysHitbox: $('hitbox').checked, limitPresentationTo60: !$('smooth').checked });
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
  $('choose').onclick = () => $('archives').click();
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
    $('choose').hidden = false;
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
  canvas.onpointercancel = () => input.clearTouch();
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
        if (code === 'KeyZ' && (!input.isGameplay() || input.replaying)) input.pulse(code);
        else if (code === 'KeyX' || code === 'Escape') input.pulse(code, 3);
        else input.key(code, true, e.pointerId);
      }
    };
    button.onpointermove = e => {
      const drag = dragging.get(e.pointerId);
      if (drag) display.move(i, e.clientX + drag.dx, e.clientY + drag.dy);
    };
    button.onlostpointercapture = e => {
      dragging.delete(e.pointerId);
      button.classList.remove('active');
      if (code) input.key(code, false, e.pointerId);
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
    options, get open() { return dialog.open || editing; },
    importOnly: show,
    ready() { ready = true; display.enable(options.touchEnabled); refresh(); }
  };
}
