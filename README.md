# Chjkl

**用右 ⌘ + H J K L 移动光标，手不用离开键盘主区。**

Chjkl 是一款 macOS 菜单栏工具，把 Vim 的方向键手感带到日常应用里。编辑文字、在 Finder 里浏览文件，或在终端里修改命令时，按住右 Command 就能用 H、J、K、L 代替方向键。

**[下载 Chjkl for macOS](https://github.com/movsb/chjkl/releases/latest)** · Apple Silicon · macOS 13 或更新版本

## 四个键，四个方向

| 按住右 ⌘，再按 | H | J | K | L |
| :--- | :---: | :---: | :---: | :---: |
| 方向 | ← 左 | ↓ 下 | ↑ 上 | → 右 |

- **长按连续移动。** 按住组合键，沿用系统的按键重复。
- **配合修饰键使用。** 保留 Shift、Option 和 Control。例如，在文本编辑器里按右 ⌘ + Shift + L，可向右选中文字。
- **照常使用 Command 快捷键。** 左 ⌘ 保持原有行为，右 ⌘ 仍可用于 H、J、K、L 以外的快捷键。
- **随时暂停。** 在菜单栏暂停或恢复映射，也可以启用「登录时启动」。

## 安装与使用

1. 在 [GitHub Releases](https://github.com/movsb/chjkl/releases) 的 Assets 中下载 `Chjkl-v版本号-macOS-arm64.zip`，解压后把 `Chjkl.app` 拖到「应用程序」并打开。
2. 点击菜单栏的 `⌘!` →「授权辅助功能…」，在「系统设置 → 隐私与安全性 → 辅助功能」中启用 Chjkl。如果列表里没有 Chjkl，点击「+」添加。
3. 回到菜单栏点击「重试监听」。看到 `⌘↔` 后，在文本编辑器里试试 **右 ⌘ + L**。

Chjkl 通过 macOS 的辅助功能权限监听并转换按键，无需安装键盘驱动。下载包使用临时签名且未经 Apple 公证。如果 macOS 拦截首次打开，可到「系统设置 → 隐私与安全性」查看是否提供「仍要打开」。

## 遇到问题

- **更新后按键没反应。** 在「辅助功能」中移除旧的 Chjkl 条目，重新添加「应用程序」里的 Chjkl，再点「重试监听」。
- **在密码框里无法使用。** macOS 的安全输入可能阻止 Chjkl 接收按键。如果离开密码框或唤醒后映射异常，退出并重新打开 Chjkl。
- **与其他改键工具冲突。** 如果 Karabiner 等工具也在处理右 ⌘ + H/J/K/L，请关闭其中对应的规则。

<details>
<summary>从源码构建与发布</summary>

```sh
./scripts/test.sh
./scripts/build.sh
open build/Chjkl.app
```

源码按平台分别放在 `MacOS/` 和 `Windows/`，对应的按键状态测试放在 `Tests/MacOS/` 和 `Tests/Windows/`。

本地构建使用当前机器架构。重编译后如需清除 Chjkl 的辅助功能授权记录，可先退出 App，再运行 `./scripts/reset-accessibility.sh`，然后在系统设置中重新授权。若有固定的签名证书，可通过 `CHJKL_SIGN_IDENTITY` 指定签名身份。

推送指向待发布提交的 `vx.y.z` 标签会触发 GitHub Actions。测试和构建通过后，工作流会创建 Release，并上传 Apple Silicon ZIP 和 `SHA256SUMS.txt`。

</details>

## Windows 版本（已通过 ARM64 编译和状态测试，待交互验证）

Windows 托盘版使用 **右 Alt + H/J/K/L** 移动光标，支持长按重复、Shift 选中、Ctrl 按词移动、暂停映射和登录时启动。左 Alt 和 Win 键保持原行为；单按右 Alt 会在松开时发送原始 Alt 按键，右 Alt + 其他键仍可作为 Alt 快捷键。一次右 Alt 按住期间，若已使用其他 Alt 快捷键，该次组合会继续保持 Alt 快捷键行为，松开右 Alt 后恢复方向键映射。

发布流程新增 Windows ARM64 和 x64 的独立 ZIP。工作流成功发布后，解压对应压缩包并运行 `Chjkl.exe`，使用原生 C++ / Win32 实现，静态链接 C++ 运行库。右键通知区域的图标可以暂停、设置登录启动或退出；移动程序后请重新设置登录启动。

### 在 UTM 中使用

1. 在 Windows 的「设置 → 系统 → 系统信息」查看系统类型，ARM 系统选 `win-arm64`，x64 系统选 `win-x64`。
2. 在 Windows 内运行 Chjkl。macOS 菜单栏的 Chjkl 先暂停，避免宿主机把组合键提前变成方向键。
3. 将键盘焦点放入 UTM 的 Windows 窗口，确认键盘输入已交给虚拟机。Mac 键盘通常使用右 Option；它必须被 UTM 传成 Windows 的**右 Alt**。若被宿主机截获，需要先调整虚拟机的键盘转发设置。
4. 打开记事本，切换到你平时使用的输入法，分别验证右 Alt + H/J/K/L、长按、Shift 选择，以及先松右 Alt 再松字母。再验证单按右 Alt、右 Alt + 非 HJKL 的快捷键、左 Alt、Win 快捷键和暂停功能。
5. 分别在输入法的中文输入、英文输入和候选框打开时检查效果。候选框对方向键的处理由输入法决定。

Windows 版使用系统低级键盘钩子和 SendInput，不安装驱动。普通权限运行时，对以管理员权限运行的应用可能无法注入方向键，参见 [Microsoft SendInput 文档](https://learn.microsoft.com/en-us/windows/win32/api/winuser/nf-winuser-sendinput)。已在 UTM 的 Windows 11 ARM64 内使用 Visual Studio 编译，并通过按键状态测试；右 Alt 的实际转发和输入法交互尚待验证。使用 AltGr 的键盘布局可能额外产生 Ctrl 事件，需要单独验证。

### 构建 Windows 版

安装 Visual Studio 2022 的「使用 C++ 的桌面开发」、ARM64 C++ 构建工具和 CMake 后，在 PowerShell 中运行：

```powershell
./scripts/build-windows.ps1 -Runtime win-arm64
# Intel/AMD Windows：-Runtime win-x64
```

输出在 `build/windows/win-arm64/` 或 `build/windows/win-x64/`。按键状态测试使用标准 C++20，也可在 macOS 上运行：`c++ -std=c++20 -I Windows Tests/Windows/main.cpp -o build/windows-remapper-tests && build/windows-remapper-tests`。分支推送和 Pull Request 会运行 Windows 构建检查。
