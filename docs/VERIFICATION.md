# 9288S《魔塔》验证记录

## v0.1.0-alpha.1

本次验证的 `魔塔.exe` 为 170,492 字节，SHA-256 为 `952f5f5a37e5ae882369e69b9ff45e7ac12942f22ce375623cd6464c87f62424`。独立工程的产物与下述模拟器实测文件逐字节一致。

使用 [upstream.json](../upstream.json) 中的 SDK 和锁定的 GNU33 ABI 工具链。SDK 验证入口 `0x02700000`、1 MiB 装载范围、D300 包头、娱乐分类、魔数、图标格式和程序区原始字节。应用构建另核对 GBK 标题“魔塔”、528 字节 LICON 和 SHA-256。详细报告输出到 `build/native/build-report.json`。

## 主机测试

在 Windows 上运行 `python tools/test.py`。五组测试分别涵盖以下范围。

- 开局、钥匙、道具、任务、全部楼梯、420 对楼层传送、隐藏条件与两种结局。
- 六槽存档、旧档导入、取消与覆盖、写入故障、坏档回退和保存退出。
- 123 组战斗结算、跳过动画、输入锁定与奖励只发放一次。
- 人物初见与复访、六种商店、装备兑换、首领对白、结局与返回标题。
- 方向连发、触摸、状态栏、调色板、10 万组算术、27 个地图区域和 14 个页面渲染。导出预览在 `build/screenshots/overview.png`。

## 完整固件模拟器

使用 `bbk9288s-qemu-v9288s-0.3.0-windows-x64` 与 9288S 固件 `KNL 0100200608021118`。在独立 NAND 副本的现有应用槽启动，原始 NAND 未修改。

1. 检查[娱乐菜单](screenshots/launcher.png)和[标题](screenshots/title.png)。启动前与退出后的 32×32 图标均与程序内图标逐像素一致。
2. 读取旧测试存档第一槽，核对[第一层](screenshots/floor1.png)的门、钥匙、药水、宝石及动画，保存并返回标题。
3. 从[片头](screenshots/opening.png)开始新游戏，走过[序章](screenshots/game.png)、19 页仙子对白、上楼、触摸下楼和首场[战斗](screenshots/battle.png)。操作覆盖方向短按、确定、返回和触摸。
4. 通过[冒险菜单](screenshots/menu.png)选择[第二槽](screenshots/save-slots.png)，保存并[返回娱乐菜单](screenshots/returned.png)。LCD MODE0 从游戏中的 `0x12` 恢复为 `0x00`。

游戏截图直接从 160×240、4 bpp 显存解码，系统菜单由模拟器截取。第一层使用 0、85、170、255 四档亮度。

## 验证边界与发版

尚未实测真机安装、真机长按和完整通关。方向连发由主机测试覆盖。没有单独验证触摸合成 ESC 的机型差异。测试固件无法通过直接复制 EXE 自动注册应用，模拟器内借用菜单槽的操作仅限隔离测试。

Actions 执行主机回归、原生构建和打包。完整固件模拟器测试在本地进行，CI 不带固件。发布标签须与 `VERSION` 一致，程序哈希须匹配 `docs/verified.sha256`。修改游戏后，先在模拟器复测，再更新记录、校验值、版本号及发行说明。

在对应版本的源码中完成构建后，可运行 `python tools/package.py --verify <下载目录>`，核对独立 EXE、ZIP 内全部文件和校验清单。
