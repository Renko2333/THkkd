import createImporter from './importer.mjs';
import { installed } from './assets.mjs';

self.onmessage = async ({ data: files }) => {
  try {
    const zip = files.length === 1 && /\.zip$/i.test(files[0].name);
    const inputs = zip ? [{ name: 'game.zip', data: files[0] }] :
      ['dat.dxa', 'bgm.dxa'].map(name => ({ name, data: files.find(f => f.name.toLowerCase() === name) }));
    if (inputs.length !== files.length || inputs.some(i => !i.data)) throw Error('请同时选择 dat.dxa 和 bgm.dxa，或选择一个 ZIP 文件。');
    if (inputs.some(({data}) => data.size > 1073741824)) throw Error('资源文件过大');
    const entries = [];
    const importer = await createImporter({
      progress: (done, total) => postMessage({ message: '正在读取资源', value: done / total * 0.98 }),
      emitFile(source, data, header) {
        const type = source.endsWith('.mp3') ? 'audio/mpeg' : source.endsWith('.wav') ? 'audio/wav' : 'application/octet-stream';
        const file = header ? source + '.thimg' : source;
        entries.push({ source, file, intrinsicAlpha: !!header?.[12], blob: new Blob(header ? [header, data] : [data], { type }) });
      }
    });
    importer.FS.mkdir('/in');
    importer.FS.mount(importer.WORKERFS, { blobs: inputs }, '/in');
    const error = importer._import_assets(+zip);
    if (error) throw Error(importer.UTF8ToString(error));
    importer.FS.unmount('/in');
    postMessage({ message: '正在保存资源', value: 1, committing: true });
    await Promise.all(entries.map(({blob}) => blob.slice(0, 1).arrayBuffer()));
    await installed(entries);
    postMessage({ complete: true });
  } catch (error) {
    postMessage({ error: error?.name === 'QuotaExceededError' ? '浏览器存储空间不足' : error.message || String(error) });
  }
};
