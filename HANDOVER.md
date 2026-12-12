# 交接文档：sniplite-trans

> 这份文件是给接手这个项目的 AI / 开发者看的。
> 读完它就能了解：这是什么、为什么这么改、现在什么状态、有哪些坑。
> 文末附改动清单、提交记录和文件清单。

---

## 一、项目是什么

**sniplite-trans** 是一个 Windows 截图工具的修改版（fork），基于
[MrTangLuyao/sniplite](https://github.com/MrTangLuyao/sniplite)，MIT 许可。

上游的特点：核心用 x86-64 汇编（GNU as 语法）编写，没有 C 运行时，MinGW 链接
`-nostdlib`，整个程序约 465 KB，冷启动几乎无感。**这些特点必须保留**——不是为了
炫技，是因为截图工具要随叫随到。

当前版本 **sniplite-trans 1.7.6**（上游基线是 1.7.5）。

本分支做的核心事情：**让截图能原地翻译**。

---

## 二、为什么改（最重要的部分）

我是每天要截几十次图的重度用户。真正的痛点不是功能少，是**打断**：

```
截一张外语的图 → 存到桌面 → 打开浏览器 → 打开翻译网站 → 上传
→ 等 → 选中文字 → 复制 → 回到原来的窗口
```

九步。而想要的只是"把这张图上的英文变成中文"。

用过的工具：

- **Snipaste**：很好用，但闭源付费，而且同样没有"识别 → 翻译"这条链路
- **Windows 自带截图**：没有贴图，没有标注
- **sniplite**：体积小、纯汇编、零依赖、绿色单文件，正是我要的那类工具，唯独缺翻译

所以这个分支的全部目标只有一句：

> **截图之后，原地把外语变成中文，不离开这个窗口。**

其余改动都围绕这一句，或把硌手的地方磨平。

---

## 三、改了什么，以及理由

### 1. 移植翻译功能（核心）

移植自上游 **PR #53**（作者 **lanmachong**），适配到 1.7.5 的代码结构。

- 工具栏一个 `Ⓐ` 按钮 + 右键菜单项
- 只在选区范围内动作：本机 OCR → 调接口 → **把译文写回原位**，用背景色盖住原文
- 只在按下翻译时发送**识别出的文字**，截图本身不出本机
- API Key 用 Windows DPAPI 加密存进 ini

> 上游 1.7.5 已静态链接 WinHTTP，移植的主要工作是改掉 PR 里那套动态加载
> `winhttp.dll` 的旧写法。

### 2. 整体删除录屏

实测同一段屏幕：

| | 码率 | 分辨率 |
|---|---|---|
| sniplite 录屏 | ≈2.2 Mbps | 1281×805 |
| Windows 自带（Game Bar） | ≈16.8 Mbps | 2558×1598 |

差 7 倍还带硬件编码。这功能我永远不会用，但它占着：一个工具栏按钮、两个菜单项、
三个托盘项、一个热键、一整页首选项、11 个配置项、132 KB 源码。

**删除规模：18 个文件，+33 / −4225 行。**
`wgc.c` / `hdr.c` 保留——截图本身要用它们做 HDR 和 Windows Graphics Capture。

### 3. 精简工具栏（17 → 16 项）

去掉：放大镜（从没用过）、录屏/录 GIF、复制文字（和识别文字重复）、`✕` 按钮
（和 `✓` 重叠；`✓`=复制并退出，Esc 和右键菜单已覆盖"不复制直接退出"）。

### 4. 重画图标

| 图标 | 原来 | 现在 |
|---|---|---|
| 长截图 | 托盘+下箭头（撞脸下载按钮） | 双向箭头 + 三条横线 |
| 画笔 | 一根细斜线 | 笔身 + 笔尖 + 笔帽 |
| 翻译 | `A→` | 环绕 A 的双向箭头 |

### 5. 新增首选项「翻译接口」页

原来改 API Key 要手改 ini、还得自己算 DPAPI 密文，等于不可用。

现在三个字段：接口地址（填服务根即可，自动补 `/v1/chat/completions`）、模型、
API Key（密码框，输入显示圆点，**从不回显已存值**，保存后立即清空）。
落盘只有 DPAPI 密文。

### 6. 未配置时引导

没配好就点翻译 → 弹框问"要不要去首选项填写" → 点是**直接跳到那一页**。

### 7. 首次运行默认开机自启

判断依据是 **ini 是否存在**：没有 ini = 全新副本，创建启动快捷方式；已有 ini 就不碰
（用户自己关掉的不会被偷偷打开）。

另外启动时读回启动快捷方式，如果它指向的不是当前这份程序（文件夹被移动过），
自动重写。

### 8. 关闭自动更新（重要，别改回去）

上游的更新检查查的是 `github.com/MrTangLuyao/sniplite/releases/latest`，下载的是
`sniplite_win_setup_amd64.exe`（官方安装包），并覆盖安装到当前目录。

**在 fork 上这是陷阱**：上游一发新版，用户点"更新"，这个修改版就被官方版覆盖，
翻译功能随之消失。

> 不能简单改 `UPDATE_REPO`，因为 OCR 模块下载复用它，而那个模块本来就该从上游取。
> 所以做法是单独关掉更新器。

### 9. 修了一个隐藏很久的 UI bug

所有首选项输入框的文字都贴着左边框。根因：**`WM_SETFONT` 会重置编辑框的内部边距**，
而原代码在设字体之前设边距，所以从上线起就没生效过。边距改到设字体之后。

### 10. 聚光灯（只砍了 UI）

从工具栏、右键菜单、内置快捷键移除。绘制引擎里的代码保留——`spot_top` 和共享暗层
牵扯十几处汇编比较，单独清理风险不划算，而且现在没有任何入口能创建它。

### 11. 旋转热区覆盖整个选区

编辑阶段没选工具时，热区判定对选区内**任何一点**都返回真，想拖动选区结果把图转了。
收窄到四角，并且按当前选区实时判定（移动/缩放之后热区不会留在旧位置）。

### 12. 紧行距下译文互相覆盖

回绘是逐行"先铺底、再写字"，两行框重叠时后一行的铺底会盖掉前一行已写好的译文。
改成三遍：收集 → 统一铺底 → 统一写字。

---

## 四、当前状态

| | |
|---|---|
| 分支 | `port175`，24 个提交，基于上游 1.7.5 的那次提交之上 |
| 版本 | sniplite-trans 1.7.6 |
| 编译 | w64devkit 2.12.0（GCC 16.2.0 / binutils 2.47），**只用 MinGW-w64，不支持 MSVC**（核心是 GNU as 语法） |
| 构建 | `build.bat` → `build\sniplite-trans.exe` |
| 发布 | `pack-release.ps1` 生成 ZIP 和可双击运行的 `Setup.exe`。打包需要 NSIS，离线版文件名带 `with-OCR`，发行件均不含 INI |

### 代码地图

| 文件 | 职责 |
|---|---|
| `src/main.c` | 后台进程、CLI、IPC、自动启动 |
| `src/settings.c` | 首选项窗口（含翻译接口页） |
| `src/preferences_*.inc` | 首选项的布局、样式、页面 |
| `src/ov_*.S` | 覆盖层/编辑器，x86-64 汇编（绘制、输入、画布） |
| `src/ai.c` | 翻译：请求构造、DPAPI 加解密、HTTP |
| `src/ov_tr.c` | 把译文画回原位 |
| `src/ocr_ui.c` | OCR/翻译的 UI 与助手进程 |
| `src/ocr_get.c` | OCR 模块下载（**资源名必须指向上游**） |
| `src/shot.S` / `wgc.c` / `hdr.c` | 抓屏（GDI / WGC / HDR） |
| `src/draw.S` + `src/draw_icons.inc` | 图标绘制与图标数据 |
| `src/lang_text.h` | 8 种语言的界面文案 |
| `src/common.h` | 版本号、产品名、仓库链接常量 |

### 常用命令

```bat
:: 编译（需要 w64devkit 在 PATH）
build.bat

:: 打包发布件
powershell -ExecutionPolicy Bypass -File pack-release.ps1

:: 版本
sniplite-trans.exe --version

:: 直接打开某一页首选项
sniplite-trans.exe --settings update
sniplite-trans.exe --settings ai
```

---

## 五、接手必须知道的坑

> 全部是实际踩出来的，不是推测。

1. **图标表只支持描边折线，没有填充。**
   `draw_icons.inc` 每条是 `.byte 类型,点数,0,0` + 若干 float 坐标（0..20 网格）。
   类型 1 = 折线，全部按描边画；**描边宽度固定 1.6/20，改不了**。
   所以实心图标必须降维成中心线笔画，且每条最多 11 个点。
   试过 type 2 想当填充用，结果是**完全不渲染**。

2. **工具栏长度是编译期断言。**
   `bar_order[]` 在 `main.c`，长度必须等于 `ov_layout.inc` 的 `TB_ITEMS`，否则编译失败。

3. **ini 是分段的。**
   段名现在是 `[sniplite-trans]`，由 `lang_text.h` 的 `INI_1..3` 和 `ini.c` 里的
   字面量拼出来。改产品名时这几处必须同步，否则配置读不出来。

4. **DPAPI 加密是用户级的。**
   加密后的 Key 在同一用户下换目录仍能解密，所以搬文件夹不会丢 Key。

5. **PowerShell 脚本必须存成 UTF-8 带 BOM。**
   否则 Windows PowerShell 按 ANSI 读，中文注释会破坏语法。

6. **汇编层的约定。**
   `CMD_*` 由 `bindings.def` 生成（`.equ` 在 `ov_input.S`），改绑定时两边都要一致；
   `HK_COUNT` 在 `asm.inc` 里手写，必须和枚举数量对上。

7. **图标/光标位图不要手改。**
   它们是从几何生成后写进去的，手改容易出现断行、断轮廓。

---

## 六、还没做的事

1. **「关于」页的 GitHub 链接**
   `src/common.h` 的 `SNIPLITE_URL_HOST` / `SNIPLITE_URL_REPO` 目前仍指向上游，
   「关于」页指向 `Henry-stu/sniplite-trans`，修改仓库地址后需重新编译。
   （没有和 `UPDATE_REPO` 复用，是因为后者必须指向上游供 OCR 下载。）

2. **旋转热区过大**
   没选任何工具时，选区内部**整块**都是旋转热区，在选区里拖动会把图转起来。
   倾向方案：只有按住 Alt 拖动才旋转。涉及 `ov_rot.c` 的 `ov_rot_hit()`。

3. **译文覆盖框的边界**
   覆盖用的是 OCR 给的行框，字符的下伸部分（g/y/p 的尾巴）可能露在框外留残影。
   试过按行高外扩 20%，但没验证，而且行距紧时会误擦相邻行，已撤回。
   要做得更稳，可能需要根据相邻行位置动态算安全边界。

4. **多显示器 / 不同 DPI 的组合没系统测过。**

---

## 七、该怎么接手

1. **先复述理解**，并列出需要提供的文件或信息。不要急着改代码。
2. **给一份接手计划**：按什么顺序读代码、接下来优先做什么（可以反驳上面的优先级）。
3. 之后每次改动说明：改哪个文件、为什么、**怎么验证**。
   这个项目没有测试套件，验证靠实际运行，所以需要可复制的验证步骤。

### 约束

- 保留 MIT 许可和原作者署名（法律要求）
- 不引入新依赖，不用 C 重写核心
- **不要改回自动更新**（理由见上）
- **不要把 OCR 资源名改成自己的**（会断下载）

---

## 附录 A：完整改动说明（FORK.md）

# 为什么有这个分支

> 这是 [MrTangLuyao/sniplite](https://github.com/MrTangLuyao/sniplite) 的一个个人修改版。
> 上游是一个了不起的项目：核心用 x86-64 汇编写、没有 C 运行时、单文件几百 KB，
> 冷启动快到几乎感觉不到。这份文档说明我在它的基础上改了什么，以及为什么。

## 起点：一个重度用户的日常

我每天要截几十次图。真正让我换工具的不是功能多少，而是**打断**：

```
截一张外语的图  →  存到桌面  →  打开浏览器  →  打开翻译网站  →  上传/粘贴
                →  等  →  选中文字  →  复制  →  回到原来的窗口
```

九步。而我想要的只是"把这张图上的英文变成中文"。

Snipaste 用起来很顺手，但它是闭源付费的，而且同样没有"识别 → 翻译"这一条链路。
后来找到 sniplite：体积小、纯汇编、不装运行库、绿色单文件——正是我想要的那种工具。
它缺的只有那一条链路。

于是这个分支的**全部目标**只有一句：

> 截图之后，原地把外语变成中文，不离开这个窗口。

其余所有改动，都是为了这句话服务，或者是为了把硌手的地方磨平。

## 痛点与改动

### 1. 没有翻译 —— 核心痛点

**痛点**：见上，九步变一步的需求。

**改动**：移植了 [PR #53](https://github.com/MrTangLuyao/sniplite/pull/53)（作者 **lanmachong**）
的翻译实现，适配到 1.7.5 的代码结构上。

- 工具栏上一个 `Ⓐ` 按钮，右键菜单里也有「翻译图中的文字」
- 只在选区范围内动作：识别文字 → 调接口 → **把译文写回原来的位置**，用背景色盖住原文
- 只在按下翻译时发送**识别出的文字**，截图本身不出本机
- API Key 用 Windows DPAPI 加密后存进 `sniplite-trans.ini`

上游 1.7.5 已经把 WinHTTP 静态链接进来，所以移植的主要工作是改掉 PR 里那套动态加载
`winhttp.dll` 的旧写法，以及适配新的配置结构。

### 2. 录屏是鸡肋 —— 直接删掉

**痛点**：上游带录屏和录 GIF。我实测过同一段屏幕：

| | 码率 | 分辨率 | 帧率 |
|---|---|---|---|
| sniplite 录屏 | ≈ 2.2 Mbps | 1281×805 | 30 fps |
| Windows 自带（Xbox Game Bar） | ≈ 16.8 Mbps | 2558×1598 | 30 fps |

差 7 倍多。Windows 自带的还免费、还带硬件编码。也就是说这个功能**我永远不会用**，
但它占着：一个工具栏按钮、两个菜单项、三个托盘菜单项、一个热键、整整一页首选项、
11 个配置项、以及 132 KB 源码。

**改动**：整体删除。

```
18 个文件，+33 / −4225 行
src/rec.c      1467 行  → 删除
src/rec_av.c   2005 行  → 删除
src/rec.h        54 行  → 删除
sniplite-trans.exe   517,120 → 约 465 KB（−52 KB，−10%）
```

`wgc.c` / `hdr.c` 保留——截图本身要用它们做 HDR 和 Windows Graphics Capture。

### 3. 工具栏太挤

**痛点**：一排 17 个按钮，其中至少 4 个我从来不用。

**改动**：现在 16 项，按使用频率重排：

```
□  /  ✎  ▨  T  ①  |  ↶  ↷  |  ⬇  Ⓐ  ⛶T  📌  💾  ✓
```

| 去掉的 | 原因 |
|---|---|
| 放大镜 | 一次没用过；要放大直接看屏幕 |
| 录屏 / 录 GIF | 见上 |
| 复制文字 | 「识别文字」已经能拿到文字，多一个按钮纯属重复 |
| `✕` | 功能和 `✓` 重叠（`✓` = 复制并退出，`✕` = 不复制直接退出）。Esc 和右键菜单里的「退出」已经覆盖了这个需求 |

### 4. 图标语义不对

**痛点**：长截图的图标是「托盘 + 向下箭头」，和下载按钮一模一样；
画笔图标是一根几乎看不出形状的细斜线。

**改动**：

| 图标 | 原来 | 现在 |
|---|---|---|
| 长截图 | 托盘 + 下箭头（= 下载） | 双向箭头 + 三条横线（= 内容可滚动） |
| 画笔 | 细斜线 | 笔身 + 笔尖 + 笔帽的线稿 |
| 翻译 | `A→` | 环绕 A 的双向箭头 |

> 说明：图标表只支持**描边折线**（描边宽度固定为 1.6/20），没有填充路径。
> 所以所有图标都是线稿，而不是实心图形——这也和工具栏整体风格一致。

### 5. 改 API Key 得手改 ini

**痛点**：上游的翻译配置只在 ini 里，要配 key 得：

1. 找到 `sniplite-trans.ini`
2. 自己算出 Windows DPAPI 加密后的十六进制串
3. 手写进去

对普通用户等于不可用。

**改动**：新增首选项页「翻译接口」，三个字段直接填：

- **接口地址**：默认 `https://api.deepseek.com`，程序自动补 `/v1/chat/completions`
- **模型**：默认 `deepseek-flash`
- **API Key**：密码框，输入显示圆点，**保存后立即清空，下次打开也不回显**
- 写入文件时只存 DPAPI 密文，文件里永远没有明文

### 6. 新用户不知道要配 key

**痛点**：装好就点翻译，得到一个"还没配置"的报错，然后不知道去哪配。

**改动**：没配置时点翻译，弹出：

> 还没有配置翻译接口。
> 到「首选项 › 翻译接口」填写接口地址和 API Key，现在去吗？

点「是」**直接跳到那一页**，不用自己找。

### 7. 新下载的副本不会开机自启

**痛点**：截图工具必须随手可用，需要它一直在。但新下载的副本默认不随系统启动，
得自己去首选项里勾。

**改动**：首次运行（此时还没有 `sniplite-trans.ini`）自动把快捷方式放进启动文件夹。
已经存在 ini 的副本不动——用户自己关掉的不会被偷偷打开。

### 8. 输入框的文字贴着左上角

**痛点**：所有首选项页面的输入框，文字紧贴左边框、贴着上沿。

**改动**：修好了，而且找到了原因——

> `WM_SETFONT` 会把编辑框的内部边距**重置**。原代码是在设字体**之前**设的边距，
> 所以从上线起这些边距就没生效过。

边距改到设字体之后设（10dip），字段在行内上下各内缩 3dip，文字就居中了。
这是**全程序所有输入框**的问题，不只翻译页。

### 9. 聚光灯

**痛点**：用不上，占一个菜单项和工具栏位置。

**改动**：从工具栏、右键菜单、内置快捷键里移除（`TB_ITEMS` 17 → 16）。
绘制引擎里的代码暂时保留——`spot_top` 和共享暗层牵扯十几处汇编比较，
单独清理风险不划算，而且现在**没有任何入口能创建聚光灯**。

### 10. 旋转热区覆盖整个选区

**痛点**：编辑阶段没选任何工具时，`ov_rot_hit()` 对选区内的**任何一点**都返回真。
框选后想拖动选区，结果整张图转起来了。

**改动**：去掉那个提前返回，只保留原有的四角判定；并且未旋转时先按当前选区同步一次，
移动或缩放选区之后热区跟着走，不会留在旧位置。

没有改成"按住 Alt 才旋转"，因为 Alt 在旋转过程中已经用于解除角度吸附，再叠一个含义会打架。

### 11. 紧行距下译文互相覆盖

**痛点**：回绘是逐行"先铺底、再写字"，遇到两行框重叠（紧行距、中英混排），
后一行的铺底会落在前一行**已经写好的译文**上，看起来像被啃掉一截。

**改动**：改成三遍——先把所有行收集起来（框、采样到的背景色、文本），
再统一铺底，最后统一写字。任何铺底都不可能落在任何译文之后。
采样也提到铺底之前，否则后一行的采样点可能落在已经被填过的区域上。

> 之前试过"把覆盖框外扩 20%"来补残留，方向是反的：外扩只会让重叠更大，
> 反而多盖掉相邻行的原文。

## 现在的样子

**首选项**（9 页）：常规 / 截图 / 贴图 / 取色器 / 文字识别 / 翻译接口 / 快捷键 / 更新 / 关于

**版本**：本修改版自己编 **1.7.6**（上游基线是 1.7.5），免得发布包和官方同名同版本。
程序内的版本号、「关于」页、`--version` 都来自同一个常量。

**体积**：`sniplite-trans.exe` 从 517,120 字节降到**约 465 KB**（−10%）

**翻译链路**：

```
截图 → 拖选区域 → 点 Ⓐ（或右键菜单）
     → 本机 OCR 识别文字
     → 只把文字发给接口
     → 译文写回原位
```

截图不出本机。key 加密保存。

## 怎么用

| 操作 | 键 |
|---|---|
| 截图 | `F1` |
| 复制并退出 | `Enter` 或 `✓` 按钮 |
| **双击选区 = 复制并退出** | 鼠标双击 |
| 取消 | `Esc` |
| 翻译选区文字 | 工具栏 `Ⓐ` 或右键菜单 |

首次使用翻译前，去 **首选项 → 翻译接口** 填地址、模型、Key，点「应用」。

## 安装与目录

```
sniplite-trans\
├─ sniplite-trans.exe   主程序（单文件，不依赖运行库）
├─ sniplite-trans.ini   首次运行时生成：配置 + 加密后的 API Key
├─ ocr\             OCR 模块（约 23 MB，第一次用识别/翻译时按需下载）
├─ LICENSE          MIT 许可（分发时必须随附）
└─ FORK.md          这份说明
```

几条约定，都是为了不给你添麻烦：

- **文件夹名就是软件名。** 发布包（`pack-release.ps1` 打的 zip）自带这一层，
  解压到桌面、`D:\Tools` 或任何地方，都只会多出一个 `sniplite-trans` 文件夹，
  不会把文件散落一地，也不会覆盖同目录下已有的东西。
- **不要把 exe 单独拷走。** 程序用**自己所在的目录**找 `sniplite-trans.ini` 和 `ocr\`，
  单独挪走会变成一份没有配置的新副本。
- **升级不丢配置。** 包里不放 `sniplite-trans.ini`，把新包的文件覆盖进旧文件夹即可，
  配置和 API Key 都不受影响。
- **移动整个文件夹是安全的。** 启动时如果发现启动文件夹里的快捷方式还指着旧路径，
  会自动改指到当前位置。
- **同一时间只跑一份。** 多个副本会争同一个 IPC 通道。
- **卸载**：删掉整个文件夹，再删掉
  `%APPDATA%\Microsoft\Windows\Start Menu\Programs\Startup\sniplite-trans.lnk`。

## 编译

只用 MinGW-w64，不支持 MSVC（核心是 GNU as 语法的汇编）：

```bat
:: w64devkit 2.12.0 (GCC 16.2.0, binutils 2.47)
build.bat
```

产出 `build\sniplite-trans.exe`。本分支只构建主程序目标，`portable` 和 `installer`
两个打包目标已关闭（`portable` 缺 `update.c` 提供的 `http_post`）。

## 致谢

- **[MrTangLuyao](https://github.com/MrTangLuyao)** —— sniplite 的作者。
  用汇编写一个完整的截图工具，还能保持几百 KB 和零依赖，这件事本身就值得敬佩。
- **[lanmachong](https://github.com/MrTangLuyao/sniplite/pull/53)** —— 翻译功能的原始实现（PR #53）。
  本分支的翻译代码是从这个 PR 移植并适配的。

## 许可

MIT，与原项目一致。原作者的版权声明完整保留在 [LICENSE](LICENSE)。
这是一个**修改版**，不是官方版本；上游的问题请不要报给原作者。


---

## 附录 B：提交记录

```
d495ae1 fix: the wide strings the rename only renamed in comments
3269b4a fix: cover every line before writing any of them
70a0e64 fix: the rotate zone is the corners, not the whole selection
3a17346 docs: the version the handover was missing, and the trap that emptied it
e8877e3 docs: one file to hand the project over with
57c0b37 rename: sniplite-trans everywhere the name is the program's
39f243a feat: 1.7.6, a name of its own, and a link that is not upstream's
054c639 fix: keep the updater away from an installed copy
601524b fix: a redrawn rotate cursor, in the orientation it had
7a36ca6 feat: the app owns its folder, and the folder follows the app
29598bc docs: FORK.md, the why behind every change
776ee75 fix(prefs): the edit fields' margins were being thrown away, and sit them centred
4bb0faa style(prefs): give the Translate page a shape, and the pen glyph some air
0d82893 feat: guide a fresh copy to the Translate page, and start with Windows
79780c1 feat(prefs): a Translate page, so the key no longer needs hand-editing
3980c07 style: the scroll-capture glyph 8% smaller
e3b6411 feat: the supplied pen and scroll-capture glyphs
46bd1bb feat: new pen and long-screenshot glyphs, spotlight off the bar
6a64c61 chore: drop the text entries only the recorder used
9961a95 feat: remove screen recording entirely
c5ea149 feat(toolbar): drop the copy-text and the close buttons from the bar
8a3f447 feat(toolbar): put Translate on the bar, drop Magnifier and Record from it
4a93992 feat(translate): port PR53 translation onto 1.7.5 via the capture menu
250ad9c feat(translate): draw the translation over the picture
```

---

## 附录 C：仓库文件清单

```
.github/ISSUE_TEMPLATE/bug_report.yml
.github/ISSUE_TEMPLATE/config.yml
.github/ISSUE_TEMPLATE/feature_request.yml
.gitignore
FORK.md
HANDOVER.md
LICENSE
README.md
build-uninstaller.ps1
build.bat
docs/README.de.md
docs/README.es.md
docs/README.fr.md
docs/README.ja.md
docs/README.ko.md
docs/README.zh-CN.md
docs/README.zh-TW.md
pack-publish.ps1
pack-release.ps1
pack.bat
pics/demo-edit.png
pics/demo-long.png
pics/demo-ocr.png
pics/demo-pin.png
pics/demo-select.png
pics/icon.png
pics/ui/de.png
pics/ui/en.png
pics/ui/es.png
pics/ui/fr.png
pics/ui/ja.png
pics/ui/ko.png
pics/ui/zh-CN.png
pics/ui/zh-TW.png
pics/zh/demo-edit.png
pics/zh/demo-long.png
pics/zh/demo-ocr.png
pics/zh/demo-pin.png
pics/zh/demo-select.png
res/cli.manifest
res/ocr-notice.txt
res/pipette.cur
res/resource.h
res/setup.rc
res/sniplite-trans.ico
res/sniplite-trans.manifest
res/sniplite-trans.rc
res/uninstall.nsi
src/ai.c
src/ai.h
src/annotation_size.inc
src/asm.inc
src/bindings.def
src/cli.c
src/common.h
src/config.c
src/config.h
src/console.c
src/crt.c
src/draw.S
src/draw.h
src/draw_icons.inc
src/hdr.c
src/hdr.h
src/image.S
src/image.h
src/image_edit.c
src/image_edit.h
src/image_file.c
src/ini.c
src/ini.h
src/install.h
src/ipc.c
src/lang.c
src/lang.h
src/lang.inc
src/lang_text.h
src/main.c
src/mosaic.inc
src/ocr.c
src/ocr.h
src/ocr_get.c
src/ocr_table.c
src/ocr_ui.c
src/ort.h
src/ov_base.S
src/ov_edit.S
src/ov_input.S
src/ov_layout.inc
src/ov_paint.S
src/ov_rot.c
src/ov_rot.h
src/ov_show.S
src/ov_style.c
src/ov_style.h
src/ov_tr.c
src/overlay.h
src/pin.c
src/pin.h
src/pref_text.inc
src/preferences_pages.inc
src/preferences_style.inc
src/present.S
src/process.c
src/ripple.c
src/ripple.h
src/scroll.c
src/settings.c
src/settings.h
src/setup.c
src/shot.S
src/shot.h
src/snap.c
src/snap.h
src/start.S
src/tools/pack_languages.c
src/uninstall.c
src/update.c
src/update.h
src/util.c
src/wgc.c
```
