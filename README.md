<div align="center">

<img src="pics/icon.png" width="80" alt="sniplite-trans">

# sniplite-trans

**按 F1 框选外文，点一下翻译，译文就出现在截图原处。**

[![版本 1.7.6](https://img.shields.io/badge/release-1.7.6-1677e5?style=flat-square)](https://github.com/Henry-stu/sniplite-trans/releases/tag/sniplite-trans-v1.7.6)
[![Windows 10 / 11 x64](https://img.shields.io/badge/Windows-10%20%2F%2011%20x64-475569?style=flat-square)](#下载与安装)
[![MIT](https://img.shields.io/badge/license-MIT-16836a?style=flat-square)](LICENSE)

**[下载含 OCR 的安装包][ocr-setup]** · [便携版与其他版本](#下载与安装) · [首次翻译](#首次翻译) · [常见问题](#常见问题)

<img src="pics/demo-translate.png" width="815" alt="截图选区内的三行中文译文。工具栏中，双箭头环绕字母 A 的翻译按钮位于文字识别按钮左侧。">

</div>

读英文报错时，最有用的往往是知道**哪句话对应哪个按钮**。sniplite-trans 在本机识别选区里的文字，把译文放回截图中对应的位置。你可以把结果贴在桌面上，一边看译文，一边操作原来的窗口。

## 下载与安装

第一次用截图翻译，推荐 **含 OCR 的安装包**。它自带离线文字识别模块，翻译还需要你自己的 API Key。只想截图、标注和贴图，可以选标准版。

| 版本 | 双击安装 | 解压即用 |
| :--- | :--- | :--- |
| **含 OCR** · 可直接识别文字 | [Setup.exe · 9.9 MB][ocr-setup] | [ZIP · 11.9 MB][ocr-zip] |
| **标准版** · 可稍后下载 OCR | [Setup.exe · 347 KB][setup] | [ZIP · 294 KB][zip] |

安装版默认放在 `D:\sniplite-trans`。如果 D 盘不可用或无法写入，安装程序会选择 `%LOCALAPPDATA%\Programs\sniplite-trans`。便携版请先解压整个文件夹，再运行其中的 `sniplite-trans.exe`。

当前安装包尚未签名，Windows 可能提示「未知发布者」。可在 [发布页](https://github.com/Henry-stu/sniplite-trans/releases) 查看版本说明，或下载 [SHA256SUMS.txt][hashes] 核对文件。

## 首次翻译

1. 右键单击系统托盘里的 sniplite-trans 图标，打开 **首选项 → 文字识别**。如果显示「未安装」，点 **下载并安装**。
2. 打开 **翻译接口**，填入自己的 API Key，点 **应用**。默认接口为 `https://api.deepseek.com`，模型为 `deepseek-flash`。
3. 按 <kbd>F1</kbd> 框选一段外文，点工具栏上**双箭头环绕 A** 的按钮，也可以右键选择 **翻译图中的文字**。

译文会写回截图。想把结果发给别人，按 `Ctrl + S` 保存图片。只需要文字时，在文字面板按 `Ctrl + Enter` 复制完整译文。

> **哪些数据会离开电脑？** OCR 在本机运行。点击翻译时，程序把识别出的文字发给你配置的服务，截图留在本机。API Key 由 Windows DPAPI 加密后存入 `sniplite-trans.ini`。

## 日常用法与快捷键

| 想做什么 | 默认操作 |
| :--- | :--- |
| 截图并标注 | `F1` 框选，用画笔、矩形、文字或序号标出重点，用马赛克遮住敏感内容 |
| 把参考图贴在桌面 | 框选后按 `Ctrl + T`，或按 `F3` 贴出剪贴板里的图片 |
| 临时隐藏所有贴图 | `Shift + F3` 隐藏，再按一次显示 |
| 截取超出一屏的网页 | `F1` 框选滚动区域，按 `Ctrl + L` 开始长截图 |
| 提取图片里的文字 | `F4` 框选识别，已有选区时按 `Ctrl + O` |
| 直接复制识别结果 | `Shift + F4` 框选后将文字放入剪贴板 |

快捷键可在 **首选项 → 快捷键** 中调整。

## 常见问题

<details>
<summary><strong>翻译按钮在哪里？之前下载过 OCR，为什么又显示未安装？</strong></summary>

按 `F1` 拖出选区后，翻译按钮位于文字识别按钮左侧。它需要当前运行的程序能找到 OCR 模块。

如果电脑上有多份安装版或便携版，先到 **首选项 → 常规 → 配置文件存储位置** 查看当前使用的路径。退出托盘程序，启动原来装有 `ocr` 文件夹的那份程序。若当前目录确实缺少模块，可以在 **文字识别** 页面重新下载。

</details>

<details>
<summary><strong>如何保留设置和 OCR 模块？</strong></summary>

升级前从托盘退出程序，再将新版安装到原目录。便携版更新时，保留原有的 `sniplite-trans.ini` 和 `ocr` 文件夹。换电脑或 Windows 账户后，可能需要重新填写 API Key。

新配置默认启用开机启动。要调整这一项，请打开 **首选项 → 常规 → 开机启动**。

</details>

<details>
<summary><strong>能换翻译服务或目标语言吗？</strong></summary>

在 **首选项 → 翻译接口** 中填写兼容 Chat Completions 的服务地址、模型名和对应的 API Key。地址可以填服务根地址，也可以填完整的 `/v1/chat/completions` 地址。密钥栏留空会沿用已保存的密钥。

翻译目标语言跟随软件界面语言。需要简体中文译文时，在 **首选项 → 常规 → 语言** 中选择简体中文。

</details>

## 项目来源与开发

sniplite-trans 基于 [MrTangLuyao/sniplite](https://github.com/MrTangLuyao/sniplite)，核心使用 x86-64 汇编和 C 编写。截图翻译移植自 [lanmachong 的 PR #53](https://github.com/MrTangLuyao/sniplite/pull/53)。本分支重新设计了首选项，调整了截图工具栏，移除了录屏和上游自动更新。详细取舍见 [修改说明](FORK.md)。

<details>
<summary><strong>从源码编译与打包</strong></summary>

在 Windows 上安装 MinGW-w64 工具链（例如 w64devkit），将 GCC 和 Binutils 加入 PATH。在仓库根目录运行 `build.bat`，生成的程序位于 `build\sniplite-trans.exe`。

安装 NSIS 并确保 `makensis` 在 PATH 中后，可在 PowerShell 中运行 `.\pack-release.ps1`。要生成含 OCR 的版本，先将 [OCR 模块](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2) 解压到 `build\ocr\`，再运行 `.\pack-release.ps1 -WithOcr`。

</details>

[反馈问题](https://github.com/Henry-stu/sniplite-trans/issues) · [MIT 许可证](LICENSE) · [PaddleOCR 与 ONNX Runtime 第三方声明](res/ocr-notice.txt)

[ocr-setup]: https://github.com/Henry-stu/sniplite-trans/releases/download/sniplite-trans-v1.7.6/sniplite-trans-1.7.6-with-OCR-Setup.exe
[ocr-zip]: https://github.com/Henry-stu/sniplite-trans/releases/download/sniplite-trans-v1.7.6/sniplite-trans-1.7.6-with-OCR.zip
[setup]: https://github.com/Henry-stu/sniplite-trans/releases/download/sniplite-trans-v1.7.6/sniplite-trans-1.7.6-Setup.exe
[zip]: https://github.com/Henry-stu/sniplite-trans/releases/download/sniplite-trans-v1.7.6/sniplite-trans-1.7.6.zip
[hashes]: https://github.com/Henry-stu/sniplite-trans/releases/download/sniplite-trans-v1.7.6/SHA256SUMS.txt
