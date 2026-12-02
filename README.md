# Chjkl

**用 H J K L 移动光标，手不用离开键盘主区。支持 macOS 和 Windows。**

Chjkl 把 Vim 的方向键手感带到日常应用里：macOS 按住**右 Command（⌘）**，Windows 按住**右 Alt**，再用 H、J、K、L 代替方向键。程序常驻菜单栏或通知区域，可以随时暂停，也可以设置登录时启动。

**[下载 v2.0.0](https://github.com/movsb/chjkl/releases/tag/v2.0.0)** · [所有版本](https://github.com/movsb/chjkl/releases)

## 选择下载包

在 Release 的 Assets 中，按系统和架构选择：

| 平台 | 下载包 | 适用环境 |
| :--- | :--- | :--- |
| macOS | `Chjkl-v2.0.0-macOS-arm64.zip` | Apple Silicon，macOS 13 或更新版本 |
| Windows ARM64 | `Chjkl-v2.0.0-Windows-win-arm64.zip` | ARM64 Windows，包括 Apple Silicon 上的 UTM Windows 11 ARM64 |
| Windows x64 | `Chjkl-v2.0.0-Windows-win-x64.zip` | Intel / AMD 64 位 Windows |

## 四个键，四个方向

| 按住平台对应的组合键，再按 | H | J | K | L |
| :--- | :---: | :---: | :---: | :---: |
| 方向 | ← 左 | ↓ 下 | ↑ 上 | → 右 |

| 平台 | 按住的键 | 配合其他修饰键 |
| :--- | :--- | :--- |
| macOS | 右 Command（⌘） | 保留 Shift、Option 和 Control |
| Windows | 右 Alt | 保留 Shift 和 Ctrl |

- **长按连续移动。** 沿用系统的按键重复。
- **选中文字。** 例如，macOS 用右 ⌘ + Shift + L，Windows 用右 Alt + Shift + L 向右选择。
- **保留其他快捷键。** 左 ⌘、左 Alt 和 Windows 的 Win 键保持原行为；右侧组合键也可用于 H/J/K/L 以外的快捷键。
- **随时暂停。** 在菜单栏或通知区域暂停、恢复映射，或启用「登录时启动」。

## macOS 安装与使用

1. 解压 macOS 下载包，把 `Chjkl.app` 拖到「应用程序」并打开。
2. 点击菜单栏的 `⌘!` →「授权辅助功能…」，在「系统设置 → 隐私与安全性 → 辅助功能」中启用 Chjkl。如果列表里没有 Chjkl，点击「+」添加。
3. 回到菜单栏点击「重试监听」。看到 `⌘↔` 后，在文本编辑器里试试**右 ⌘ + L**。

Chjkl 通过辅助功能权限监听并转换按键，无需安装键盘驱动。下载包使用临时签名且未经 Apple 公证。如果 macOS 拦截首次打开，可到「系统设置 → 隐私与安全性」查看是否提供「仍要打开」。

## Windows 安装与使用

1. 在「设置 → 系统 → 系统信息」查看系统类型，下载 ARM64 或 x64 对应的压缩包。
2. 解压到固定目录，运行 `Chjkl.exe`。程序使用原生 C++ / Win32 实现，静态链接 C++ 运行库，无需安装 .NET。
3. 打开记事本，试试**右 Alt + H/J/K/L**。
4. 右键通知区域的 Chjkl 图标，可暂停映射、设置登录时启动或退出。若移动了程序，请重新设置登录启动。

单按右 Alt 会在松开时发送原始 Alt 按键。一次右 Alt 按住期间，若已使用 H/J/K/L 以外的 Alt 快捷键，该次组合会继续保持 Alt 快捷键行为；松开右 Alt 后恢复方向键映射。

### 在 UTM 中使用

在 Windows 内运行 Chjkl，并让键盘输入进入虚拟机。Mac 键盘通常使用**右 Option（⌥）**，它需要被 UTM 传成 Windows 的右 Alt。若输入仍由宿主机处理，请检查 UTM 的输入捕获和键盘转发设置。

Windows ARM64 版已在 UTM 的 Windows 11 内完成原生编译和按键状态测试，并成功启动。右 Alt 组合键与具体输入法的交互仍需实际确认；中文输入、英文输入和候选框打开时的方向键行为可能不同。

## 遇到问题

- **macOS 更新后按键没反应。** 在「辅助功能」中移除旧的 Chjkl 条目，重新添加「应用程序」里的 Chjkl，再点「重试监听」。
- **macOS 密码框里无法使用。** 安全输入可能阻止 Chjkl 接收按键。如果离开密码框或唤醒后映射异常，退出并重新打开 Chjkl。
- **Windows 管理员应用中无效。** 普通权限运行的程序可能无法向更高权限的应用注入方向键，参见 [Microsoft SendInput 文档](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-sendinput)。
- **Windows AltGr 布局行为不同。** 部分布局的右 Alt 会额外产生 Ctrl 事件，这类布局尚需单独验证。
- **与其他改键工具冲突。** 如果 Karabiner、PowerToys 等工具也在处理同一组按键，请关闭其中重复的规则。

## 从源码构建

源码按平台放在 `MacOS/` 和 `Windows/`，对应的按键状态测试放在 `Tests/MacOS/` 和 `Tests/Windows/`。代码使用 TAB 缩进。

### macOS

安装 Xcode Command Line Tools 后运行：

```sh
./scripts/test.sh
./scripts/build.sh
open build/Chjkl.app
```

本地构建使用当前机器架构。重编译后如需清除辅助功能授权记录，可先退出 App，再运行 `./scripts/reset-accessibility.sh`，然后在系统设置中重新授权。若有固定签名证书，可通过 `CHJKL_SIGN_IDENTITY` 指定签名身份；`CHJKL_VERSION` 可指定构建版本号。

### Windows

安装 Visual Studio 的「使用 C++ 的桌面开发」和 CMake；构建 ARM64 版时还需安装 ARM64 C++ 构建工具。在 PowerShell 中运行：

```powershell
# ARM64 Windows
./scripts/build-windows.ps1 -Runtime win-arm64

# Intel / AMD Windows
./scripts/build-windows.ps1 -Runtime win-x64
```

脚本会构建程序并运行 x64 按键状态测试。程序输出在 `build/windows/win-arm64/` 或 `build/windows/win-x64/`。分支推送和 Pull Request 会触发两种架构的 Windows 构建检查。

按键状态测试也可在支持 C++20 的 macOS 编译环境中运行：

```sh
mkdir -p build
c++ -std=c++20 -I Windows Tests/Windows/main.cpp -o build/windows-remapper-tests
build/windows-remapper-tests
```

## 发布

推送指向待发布提交的 `vx.y.z` 标签会触发 GitHub Actions。工作流测试并构建 macOS Apple Silicon、Windows ARM64 和 Windows x64 版本，随后创建 Release 并上传 ZIP。

macOS 压缩包的校验值位于 `SHA256SUMS.txt`；Windows 两种架构分别使用 `SHA256SUMS-win-arm64.txt` 和 `SHA256SUMS-win-x64.txt`。
