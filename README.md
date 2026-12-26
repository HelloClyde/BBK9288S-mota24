# 魔塔

步步高 **9288S** 原生下载游戏。160×240 竖屏上完整显示 11×11 格地图，每格 14×14 像素。保留经典 24 层的商店、任务、怪物手册、楼层传送和两种结局。支持按键、触摸和六槽存档。

![启动界面](docs/screenshots/title.png) ![第一层](docs/screenshots/floor1.png) ![战斗](docs/screenshots/battle.png) ![仙子对白](docs/screenshots/dialogue.png)

*9288S 完整固件模拟器截图，原尺寸显示。*

## 下载与游玩

从 [Releases](https://github.com/HelloClyde/BBK9288S-mota24/releases) 下载预发布版 ZIP，解压得到 `魔塔.exe`。也可以单独下载 `mota.exe`，两个文件内容相同。程序内置地图、字模和图像，无需安装 SDK。

这是给 9288S 使用的 D300 程序，Windows 无法直接运行。请先备份存档，再使用设备配套的下载工具完成应用注册，入口为 **娱乐 → 魔塔**。真机安装流程尚未实测。测试固件不会自动注册复制到 `系统\程序` 的文件。

| 操作 | 方法 |
| --- | --- |
| 移动 | 按下方向键立即走一格，按住 200 毫秒后每 125 毫秒走一格。也可轻触相邻格 |
| 确认、翻页 | 按确定键，或点选菜单项、对白 |
| 取消、跳过片头 | 按返回键 |
| 查看手册、打开菜单、传送 | 轻触地图下方对应按钮。地图上按确定也可打开菜单 |
| 存档后退出 | 在冒险菜单中选“保存并退出”，选定存档槽并确认 |

转向时直接按新方向即可。开门、缺钥匙或拾取道具的提示仍显示时，可以继续走动。

存档位于 `A:\系统\数据\游戏\魔塔\`，文件为 `SLOT1.SAV` 至 `SLOT6.SAV`。覆盖时保留 `.BAK` 备份。读取进度时还可导入旧档 `A:\MOTA24.SAV` 或 `A:\MOTA24.BAK`。

## 从源码构建

使用 Windows x64、Git、Python 3.11 或 3.12 及已登录的 GitHub CLI。运行以下 PowerShell 命令，生成 `dist/魔塔.exe`。

```powershell
git clone --recurse-submodules https://github.com/HelloClyde/BBK9288S-mota24.git
Set-Location BBK9288S-mota24
python sdk/tools/bootstrap.py
python build.py
```

已有检出可用 `git submodule update --init sdk` 初始化 [9288S SDK](https://github.com/HelloClyde/BBK9288S-sdk)。固定版本见 [upstream.json](upstream.json)。SDK 依照 `sdk/dependencies.lock.json` 下载并校验依赖。若已有对应的 GNU33 ABI 工具链，可跳过下载，执行 `python build.py --toolchain <工具链目录>`。常规构建使用已生成的头文件，无需系统宋体。

运行主机测试需要 MinGW-w64 的 `gcc` 在 PATH 中，并安装 Pillow。打包产物在 `dist/release/`。

```powershell
python -m pip install Pillow==12.3.0
python tools/test.py
python tools/package.py
```

已完成主机回归和完整固件模拟器验证。9288S 实机录像展示了游戏启动、开门上楼、战斗和存档界面，尚未验证完整通关。详见[验证记录](docs/VERIFICATION.md)、[素材与生成说明](SOURCES.md)和[图块一览](docs/screenshots/materials.png)。

## 来源与致谢

原作由胖老鼠工作室制作。感谢大化术士发布的 [Mota Mod 版本](https://motamod.com/games/24)提供关卡和数值对照，感谢步步高电子词典游戏群（QQ 830340878）。

本项目是非官方移植。自编应用代码及构建、测试脚本采用 [Apache-2.0](LICENSE)。原作地图、对白、衍生图像、字模及其他第三方内容各有权利归属，详见 [NOTICE](NOTICE) 和 [SOURCES.md](SOURCES.md)。
