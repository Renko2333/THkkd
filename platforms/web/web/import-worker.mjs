import createImporter from './importer.mjs';
import { installed } from './assets.mjs';

async function convertVideos(videos) {
  if (!videos.length) return;
  const { default: createFFmpeg } = await import('./ffmpeg-core.js');
  const ff = await createFFmpeg();
  for (const [i, entry] of videos.entries()) {
    postMessage({ message: '正在处理背景视频', value: 0.5 + i / videos.length * 0.5 });
    ff.setProgress(({ progress }) => {
      if (progress >= 0 && progress <= 1) postMessage({ message: '正在处理背景视频 ' + (i + 1) + ' / ' + videos.length, value: 0.5 + (i + progress) / videos.length * 0.5 });
    });
    ff.FS.writeFile('in.wmv', new Uint8Array(await entry.blob.arrayBuffer()));
    if (ff.exec('-i', 'in.wmv', '-an', '-c:v', 'libvpx', '-deadline', 'realtime', '-cpu-used', '8',
      '-crf', '10', '-b:v', '2M', '-vsync', 'vfr', 'out.webm') !== 0) throw Error('背景视频转换失败');
    entry.blob = new Blob([ff.FS.readFile('out.webm')], { type: 'video/webm' });
    entry.file += '.webm';
    ff.FS.unlink('in.wmv');
    ff.FS.unlink('out.webm');
    ff.reset();
  }
}

self.onmessage = async ({ data: files }) => {
  try {
    const zip = files.length === 1 && /\.zip$/i.test(files[0].name);
    const inputs = zip ? [{ name: 'game.zip', data: files[0] }] :
      ['dat.dxa', 'bgm.dxa'].map(name => ({ name, data: files.find(f => f.name.toLowerCase() === name) }));
    if (inputs.length !== files.length || inputs.some(i => !i.data)) throw Error('请同时选择 dat.dxa 和 bgm.dxa，或选择一个 ZIP 文件。');
    const entries = [];
    const importer = await createImporter({
      progress: (done, total) => postMessage({ message: '正在读取资源', value: done / total * 0.5 }),
      emitFile(source, data) {
        const image = /\.(bmp|jpg|png)$/i.test(source);
        const type = source.endsWith('.mp3') ? 'audio/mpeg' : source.endsWith('.wav') ? 'audio/wav' : 'application/octet-stream';
        const file = image ? source + '.thimg' : source;
        entries.push({ source, file, intrinsicAlpha: image && !!data[12], blob: new Blob([data], { type }) });
      }
    });
    importer.FS.mkdir('/in');
    for (const { name, data } of inputs) {
      if (data.size > 1073741824) throw Error('资源文件过大');
      importer.FS.writeFile('/in/' + name, new Uint8Array(await data.arrayBuffer()), { canOwn: true });
    }
    const error = importer._import_assets(+zip);
    if (error) throw Error(importer.UTF8ToString(error));
    for (const { name } of inputs) importer.FS.unlink('/in/' + name);
    await convertVideos(entries.filter(e => e.source.endsWith('.wmv')));
    postMessage({ message: '正在保存资源', value: 1, committing: true });
    await installed(entries);
    postMessage({ complete: true });
  } catch (error) {
    postMessage({ error: error?.name === 'QuotaExceededError' ? '浏览器存储空间不足' : error.message || String(error) });
  }
};
