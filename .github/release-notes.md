## 开始游戏

需要导入资源时，请同时选择原版的 `dat.dxa` 和 `bgm.dxa`，或选择包含这两个文件的 ZIP。资源只在本机读取和缓存。

| 文件 | 使用方法 |
| --- | --- |
| Windows x64 ZIP | 解压到可写目录，运行 `THkkd.exe`，更新时保留旁边的 `data/` |
| Linux x86_64 tar.gz | 解压后运行 `THkkd/THkkd`，需要 glibc 2.36 或更新版本 |
| Android arm64 APK | 在支持 OpenGL ES 3.0 的 Android 7.0 及以上 arm64 设备上安装 |
| Web ZIP | Windows 用户完整解压后双击 `启动游戏.cmd`。部署到静态服务器时，上传 `web/` 目录中的内容 |

Windows 和 Linux 原生版需要 OpenGL 3.3，首次运行可拖入资源。Linux 的文件选择器使用 XDG Desktop Portal 或 Zenity。Windows 启动时可选择分辨率和显示模式。首次运行时若 `data/` 不存在或为空，会自动复制旧版 `%APPDATA%\THkkd` 下的资源和存档，原件保留。桌面端按 F11 或 Alt+Enter 切换全屏。

Web 版需要支持 WebGL 2 的浏览器。Windows 本地启动器只监听 `127.0.0.1:38760`，关闭窗口即可停止服务。浏览器按站点保存资源和存档，清除网站数据也会清除本地存档。

## 操作

默认用方向键和 Z 操作菜单，X 或 Esc 返回。改键保存后，菜单与战斗共用新键位。暂停时按暂停键或确认「解除暂停」继续游戏。Training 提供分段练习，Replay 支持导入原版八向录像、选择关卡和按住快进键（默认 Ctrl）满速推进。在 Option 中可调整画面、声音、键位、触控和存档。
