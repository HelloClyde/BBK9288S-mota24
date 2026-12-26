# 来源与素材生成

## 应用与 SDK

- 游戏以 [BBK9588-mota24 的 29df390](https://github.com/HelloClyde/BBK9588-mota24/tree/29df390c922e9aded9ec67f62ea15b52ed0f1314) 为基础，移植到原生 S1C33。9288S 版适配了竖屏、触摸、文件系统和 LCD 模式切换。
- [BBK9288S-sdk 的 b510148](https://github.com/HelloClyde/BBK9288S-sdk/tree/b5101489ac9524f5e75e3ca9115bf69a36861906) 以 Git 子模块固定。构建脚本在临时目录中放入游戏图标并调用原有打包器，保留上游工作树。完整提交号见 [upstream.json](upstream.json)。
- SDK 的运行库、原厂头文件、Apmk、LLVM 和 QEMU 等遵循各自条款。请参阅固定版本的 [LICENSE](https://github.com/HelloClyde/BBK9288S-sdk/blob/b5101489ac9524f5e75e3ca9115bf69a36861906/LICENSE) 及 [NOTICE.md](https://github.com/HelloClyde/BBK9288S-sdk/blob/b5101489ac9524f5e75e3ca9115bf69a36861906/NOTICE.md)。本项目的发布包不含这些开发工具。

## 游戏资料

原作为胖老鼠工作室《24 层魔塔》。地图、楼梯、道具、怪物数值及相关规则由 9588 工程沿用，曾对照大化术士发布的 [Mota Mod 版本](https://motamod.com/games/24)。所用版本标识为 `0bc66a1a-5f69-429b-9ba0-4a6cd2bfdcc5`。

对白依据项目提供的 Flash 原版 `Mota24.swf` Ver 1.12 核对，文件 SHA-256 为 `74d80efd3558c15e78a192543e1f02ee26ee0ba42bf8682aab597cd14dc122ff`。片头和尾声分别对应图形 849 和 862。仙子、老人和商人、小偷、公主、魔王分别对应 495–567、672–713、726–744、751–769、776–794。转录见 `src/story.h`，按屏宽重新分页，商店操作说明改为本机按键。仓库不附原 SWF、音频或 Flash 引擎。

## 点阵与字模

图块由 `tools/painted_*.py` 描述。单格 14×14，句点表示透明，`0 5 a f` 分别代表黑、深灰、浅灰和白。魔龙由 42×42 点阵切成九格。商店双翼与石像参考原版位图 142、145、637 和 639，勇士参考 415 和 469–489。当前图集不需要早期 9288 或 9588 的原始图包。

在仓库根目录运行下表命令可更新对应文件。生成脚本需要 Pillow，图标生成还需初始化 SDK。普通编译无须重做这些步骤。

| 命令 | 生成内容 |
| --- | --- |
| `python tools/generate_sprites.py` | 地图、怪物、勇士和遮罩，写入 `src/sprites_gray.h` |
| `python tools/generate_title.py` | 主菜单夜景和标题，写入 `src/title_scene.h` |
| `python tools/generate_icon.py` | 32×32 四灰阶系统图标 `assets/mota24.ico.bin` 和 PNG 预览 |
| `python tools/generate_font.py` | 从源码收集字符并将 12 像素字模写入 `src/font.h` |

当前字模为 Windows 宋体（SimSun）栅格化的 703 个字符。未附带字体文件。更换字体时将环境变量 `MOTA_FONT` 指向有权使用的字体文件，生成后请在 160×240 画面上核查缺字和排版。

## 许可范围

[Apache-2.0](LICENSE) 覆盖本项目有权许可的自编应用代码及构建、测试脚本。原作剧情与对白、地图和数值资料、衍生美术及字体字模仍归相应权利人。本项目未核实这些第三方内容的独立再分发授权。转用或再发行时须另行确认相关权限。
