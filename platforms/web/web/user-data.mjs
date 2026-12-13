function download(name, bytes) {
  const link = document.createElement('a');
  link.href = URL.createObjectURL(new Blob([bytes], { type: 'application/octet-stream' }));
  link.download = name;
  link.click();
  setTimeout(() => URL.revokeObjectURL(link.href), 30000);
}

export function userData(core, saveRoot, sync, play) {
  const fs = core.FS;
  const work = '/transfer';
  fs.mkdirTree(work);

  function call(name, source) {
    const error = core.ccall('thkkd_' + name, 'string', source ? ['string'] : [], source ? [source] : []);
    if (error) throw Error(error);
  }

  async function stage(files, task) {
    const paths = [];
    try {
      for (const file of files) {
        const path = work + '/' + file.name;
        if (/[/\\]/.test(file.name) || paths.includes(path)) throw Error('文件名无效或重复');
        const bytes = new Uint8Array(await file.arrayBuffer());
        fs.writeFile(path, bytes, { canOwn: true });
        paths.push(path);
      }
      return await task(paths);
    } finally {
      for (const path of paths) fs.unlink(path);
    }
  }

  return {
    list() {
      return core.ccall('thkkd_list_replays', 'string', [], []).split('\n').filter(Boolean);
    },
    async replay(file) {
      if (file.size < 63 || file.size > 24 * 1024 * 1024) throw Error('录像文件大小无效');
      await stage([file], async ([path]) => {
        call('import_replay', path);
        await sync();
        play();
      });
    },
    play,
    exportReplay(path) {
      download(path.split('/').pop(), fs.readFile(saveRoot + '/' + path));
    },
    async remove(path) {
      fs.unlink(saveRoot + '/' + path);
      await sync();
    },
    async restore(files) {
      if (files.reduce((n, f) => n + f.size, 0) > 512 * 1024 * 1024) throw Error('存档文件过大');
      await sync();
      await stage(files, async () => {
        call('import_saves');
        await sync();
        location.reload();
      });
    },
    export() {
      const path = work + '/THkkd-saves.zip';
      call('export_saves');
      try { download('THkkd-saves.zip', fs.readFile(path)); }
      finally { fs.unlink(path); }
      return core._thkkd_skipped_replays();
    }
  };
}
