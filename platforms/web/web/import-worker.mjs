import createImporter from './importer.mjs';
import { installed } from './assets.mjs';

const names = ['dat.dxa', 'bgm.dxa'];

self.onmessage = async ({ data }) => {
  try {
    const loading = !!data.archives;
    const zip = !loading && data.length === 1 && /\.zip$/i.test(data[0].name);
    const chunks = [[], []];
    let extracting = zip, percent = -1;
    const importer = await createImporter({
      progress(done, total) {
        const value = zip ? (Number(!extracting) + done / total) / 2 : done / total;
        if (Math.floor(value * 100) === percent) return;
        percent = Math.floor(value * 100);
        postMessage({ message: extracting ? '正在提取原包' : '正在读取资源', value });
      },
      archive(index, bytes) {
        chunks[index].push(bytes.slice());
      }
    });
    importer.FS.mkdir('/in');
    function read(blobs, action) {
      importer.FS.mount(importer.WORKERFS, { blobs }, '/in');
      try {
        const error = action();
        if (error) throw Error(importer.UTF8ToString(error));
      } finally {
        importer.FS.unmount('/in');
      }
    }
    let archives;
    if (loading) {
      archives = data.archives;
    } else if (zip) {
      read([{ name: 'game.zip', data: data[0] }], importer._extract_packages);
      archives = chunks.map(parts => {
        const blob = new Blob(parts);
        parts.length = 0;
        return blob;
      });
      extracting = false;
    } else {
      archives = names.map(name => data.find(file => file.name.toLowerCase() === name));
      if (data.length !== 2 || archives.some(file => !file)) throw Error('请选择 dat.dxa 和 bgm.dxa，或选择一个 ZIP 文件。');
    }
    read(names.map((name, i) => ({ name, data: archives[i] })), () => importer._read_packages(+!loading, +!!data.imagesOnly));
    if (!loading) {
      postMessage({ message: '正在保存资源', value: 1, committing: true });
      await installed(archives);
    }
    postMessage({ complete: true });
  } catch (error) {
    postMessage({ error: error?.name === 'QuotaExceededError' ? '浏览器存储空间不足' : error.message || String(error) });
  }
};
