import { cpSync, copyFileSync, mkdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { dirname, resolve } from 'node:path';
import { spawnSync } from 'node:child_process';
import { fileURLToPath } from 'node:url';

const platformDir = dirname(fileURLToPath(import.meta.url));
const root = resolve(platformDir, '../..');
const ffmpeg = fileURLToPath(import.meta.resolve('@ffmpeg/core'));
const ffmpegWasm = fileURLToPath(import.meta.resolve('@ffmpeg/core/wasm'));
const build = resolve(root, 'build/web/platforms/web');
if (!process.env.EMSDK) throw Error('Set EMSDK to the Emscripten SDK root');
for (const args of [['--preset', 'web'], ['--build', '--preset', 'web', '--parallel', process.env.TH_BUILD_JOBS || '4']]) {
  const result = spawnSync('cmake', args, { cwd: root, env: { BINARYEN_CORES: '6', ...process.env }, stdio: 'inherit', windowsHide: true });
  if (result.error) throw result.error;
  if (result.status !== 0) process.exit(result.status ?? 1);
}
const thirdParty = resolve(root, 'third_party');
const output = resolve(root, 'build/runtime');
rmSync(output, { recursive: true, force: true });
cpSync(resolve(platformDir, 'web'), output, { recursive: true });
const settings = JSON.parse(readFileSync(resolve(root, 'src/runtime/settings.json'), 'utf8'));
writeFileSync(resolve(output, 'settings.mjs'), `export default ${JSON.stringify(settings)};\n`);
const version = readFileSync(resolve(root, 'version.properties'), 'utf8').match(/^version=(.+)$/m)[1];
const html = readFileSync(resolve(output, 'index.html'), 'utf8').replace('</head>', `<meta name="version" content="${version}"></head>`);
writeFileSync(resolve(output, 'index.html'), html);
for (const name of ['thkkd.mjs', 'thkkd.wasm', 'importer.mjs', 'importer.wasm']) {
  copyFileSync(resolve(build, name), resolve(output, name));
}
mkdirSync(resolve(output, 'fonts'), { recursive: true });
copyFileSync(resolve(thirdParty, 'unifont/unifont.woff2'), resolve(output, 'fonts/unifont.woff2'));
for (const name of ['OFL-Unifont.txt', 'GARbro-LICENSE.txt']) {
  copyFileSync(resolve(thirdParty, name), resolve(output, name));
}
copyFileSync(resolve(thirdParty, 'x87/X87-LICENSE.txt'), resolve(output, 'X87-LICENSE.txt'));

copyFileSync(ffmpeg, resolve(output, 'ffmpeg-core.js'));
copyFileSync(ffmpegWasm, resolve(output, 'ffmpeg-core.wasm'));
copyFileSync(resolve(thirdParty, 'FFmpeg-GPL-2.txt'), resolve(output, 'FFmpeg-GPL-2.txt'));
copyFileSync(resolve(thirdParty, 'single_headers/LICENSE'), resolve(output, 'miniz-LICENSE.txt'));
copyFileSync(resolve(root, 'LICENSE'), resolve(output, 'LICENSE.txt'));
