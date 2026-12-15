const $ = id => document.getElementById(id);

export function controls(input, display, actions) {
  const pad = $('pad'), canvas = document.querySelector('canvas');
  const install = $('install'), status = install.querySelector('[role=status]');
  const bar = install.querySelector('progress');
  const dragging = new Map();
  let ready = false, editing = false, transferring = false, worker;
  let enabled = false, replay = false;
  const refresh = () => {
    pad.hidden = !ready || !install.hidden || !(editing || enabled);
    $('fast').hidden = !editing && !replay;
    $('fire').hidden = $('bomb').hidden = $('focus').hidden = !editing && replay;
    $('done').hidden = $('reset').hidden = !editing;
    pad.classList.toggle('editing', editing);
    display.enable(enabled || editing);
  };
  let priorPad = 0;
  input.onBindingsChanged = labels => {
    ['fire','bomb','focus','pause','fast'].forEach((id, i) => {
      const key = $(id).querySelector('small');
      key.textContent = labels[i];
      key.style.fontSize = labels[i].length > 6 ? '.52em' : '';
    });
  };
  input.onButtonsChanged = (fire, slow) => {
    $('fire').classList.toggle('engaged', fire);
    $('focus').classList.toggle('engaged', slow);
  };
  function finish(message = '', path = '') {
    for (const id of ['replay', 'archives', 'saves']) $(id).value = '';
    worker?.terminate();
    worker = null;
    transferring = false;
    bar.hidden = $('cancel').hidden = true;
    if (ready) {
      install.hidden = true;
      actions.complete(message, path);
    } else {
      status.textContent = message;
      $('choose').hidden = false;
    }
    refresh();
  }
  function pick(id) {
    const field = $(id);
    if (ready) actions.pause();
    priorPad = input.menuPad();
    transferring = true;
    field.value = '';
    field.click();
  }
  $('choose').onclick = () => pick('archives');
  $('cancel').onclick = () => finish();
  for (const id of ['replay', 'archives', 'saves']) $(id).oncancel = () => finish();
  function importAssets(files) {
    if (!files.length) return finish();
    transferring = true;
    install.hidden = false;
    $('choose').hidden = true;
    $('cancel').hidden = bar.hidden = false;
    bar.value = 0;
    status.textContent = '正在读取资源';
    refresh();
    worker = new Worker('./import-worker.mjs', { type: 'module' });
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
    worker.postMessage([...files]);
  }
  $('archives').onchange = e => importAssets(e.target.files);
  async function importReplay(file) {
    if (!file) return finish();
    try { finish('', await actions.data.replay(file)); }
    catch (error) { finish(error.message); }
  }
  $('replay').onchange = e => importReplay(e.target.files[0]);
  addEventListener('dragover', event => {
    if (event.dataTransfer.types.includes('Files')) event.preventDefault();
  });
  addEventListener('drop', event => {
    event.preventDefault();
    const files = event.dataTransfer.files;
    if (transferring || editing || !files.length) return;
    if (!ready && !install.hidden && $('again').hidden) {
      importAssets(files);
    } else if (files.length === 1 && actions.canImport() && /\.rpy$/i.test(files[0].name)) {
      transferring = true;
      actions.pause();
      void importReplay(files[0]);
    }
  });
  $('saves').onchange = async e => {
    const files = [...e.target.files];
    if (!files.length) return finish();
    try { await actions.data.restore(files); }
    catch (error) { finish(error.message); }
  };
  function endEdit(save) {
    if (!editing) return;
    if (save) display.save();
    else display.undo();
    dragging.clear();
    editing = false;
    finish();
  }
  $('done').onclick = () => endEdit(true);
  $('reset').onclick = () => display.reset();
  function navigate(action) {
    if (editing) endEdit(action > 0);
    else if (transferring) {
      if (!$('cancel').hidden) finish();
    } else if (action > 0) {
      if (!$('again').hidden) location.reload();
      else pick('archives');
    }
  }
  function poll() {
    const current = input.menuPad();
    if (current && !priorPad) navigate(current);
    priorPad = current;
  }
  function showInstall() {
    ready = false;
    install.hidden = false;
    priorPad = input.menuPad();
    requestAnimationFrame(function waitForPad() {
      if (ready || install.hidden) return;
      poll();
      requestAnimationFrame(waitForPad);
    });
  }
  addEventListener('keydown', e => {
    if (e.repeat || (!editing && install.hidden)) return;
    const action = input.menuKey(e);
    if (!action) return;
    e.preventDefault();
    e.stopImmediatePropagation();
    navigate(action);
  }, { capture: true });
  function pointer(e, type) {
    if (!ready || !install.hidden || editing || transferring || (!enabled && input.inBattle)) return;
    if (type === 'down' && e.button !== 0) return;
    if (type === 'down') canvas.setPointerCapture(e.pointerId);
    else if (!canvas.hasPointerCapture(e.pointerId)) return;
    const { left, top, width, height } = canvas.getBoundingClientRect();
    input.touch(type, e.pointerId, (e.clientX - left) * 640 / width, (e.clientY - top) * 480 / height);
  }
  for (const type of ['down', 'move', 'up']) canvas.addEventListener('pointer' + type, e => pointer(e, type));
  canvas.onlostpointercapture = event => input.cancelPointer(event.pointerId);
  [...pad.children].slice(0, 5).forEach((button, i) => {
    button.onpointerdown = e => {
      if (!ready || transferring || e.button !== 0) return;
      button.setPointerCapture(e.pointerId);
      button.classList.add('active');
      if (editing) {
        const rect = button.getBoundingClientRect();
        dragging.set(e.pointerId, { dx: rect.left + rect.width/2 - e.clientX, dy: rect.top + rect.height/2 - e.clientY });
      } else input.press(e.pointerId, i);
    };
    button.onpointermove = e => {
      const drag = dragging.get(e.pointerId);
      if (drag) display.move(i, e.clientX + drag.dx, e.clientY + drag.dy);
    };
    button.onlostpointercapture = e => {
      dragging.delete(e.pointerId);
      button.classList.remove('active');
      input.cancelPointer(e.pointerId);
    };
    button.oncontextmenu = event => event.preventDefault();
  });
  addEventListener('blur', () => {
    dragging.clear();
    for (const element of pad.children) element.classList.remove('active');
  });
  return {
    exited() {
      showInstall();
      pad.hidden = true;
      $('choose').hidden = true;
      install.querySelector('p').hidden = true;
      $('again').hidden = false;
      $('again').onclick = () => location.reload();
    },
    poll,
    get open() { return transferring || editing || !install.hidden; },
    importOnly(message = '') {
      input.readBindings();
      showInstall();
      status.textContent = message;
    },
    configure(touch) { enabled = touch; refresh(); },
    scene() {
      const fast = input.replaying && input.inBattle;
      if (replay !== fast) { replay = fast; refresh(); }
    },
    ready() { ready = true; refresh(); },
    command(id, path) {
      if (id === 1) pick('archives');
      if (id === 2) pick('replay');
      if (id === 3) pick('saves');
      if (id === 4 || id === 5) {
        try {
          if (id === 5) actions.data.exportReplay(path);
          const skipped = id === 4 ? actions.data.export() : 0;
          finish(skipped ? '已跳过 ' + skipped + ' 份无效录像' : '导出完成');
        } catch (error) { finish(error.message); }
      }
      if (id === 6) {
        actions.pause();
        priorPad = input.menuPad();
        editing = true;
        display.beginEdit();
        refresh();
      }
    }
  };
}
