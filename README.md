# Windows-use

Windows 笔记本可以作为 Mac 的扩展屏，也可以主动共享应用给 Mac 调试。0.6.0 新增可选的 PowerShell 终端。

| 设备 | 下载 | 要求 |
| --- | --- | --- |
| Mac | [下载 Windows-use.app 压缩包](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use-Mac-universal.zip) | macOS 14 或更高，Apple 芯片或 Intel |
| Windows | [下载 x64 安装包](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use-Setup-x64.exe) · [便携版](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use.exe) | Windows 11 x64，需标准媒体组件 |

[最新版本](https://github.com/corn12138/Windows-use/releases/latest) · [SHA-256 校验值](https://github.com/corn12138/Windows-use/releases/latest/download/SHA256SUMS.txt)

Mac 应用采用本地临时签名，未获得 Apple Developer ID 签名或公证。Windows 客户端与安装包未做代码签名。系统可能提示未知发布者或阻止启动。请从本仓库核对下载来源和校验值，遵循设备的安全策略。

## 连接两台电脑

1. Mac 解压 ZIP，将 Windows-use.app 放入「应用程序」并打开。选择网络模式，点击「开始配对」。应用已包含本地服务，无需安装 Go、Python 或其他开发工具。
2. Windows 运行安装包或便携版，点击「配对 Mac」。两台电脑应连接可互访的同一可信局域网或专用有线链路，允许本地网络访问。
3. 将 Windows 显示的六位数字输入 Mac，点击「确认配对」。Mac 显示已就绪后，在 Windows 确认。配对期间无需抄写 IP 或下载配对文件。
4. 在 Windows 选择「全屏扩展」「应用调试」或「应用和终端」。保持 Mac 应用开启。网络变化、停止服务或退出应用后，重新配对。

若未发现 Mac，检查服务窗口是否显示「等待 Windows」，确认路由器允许两台设备互访。访客网络、无线隔离或过滤广播的热点可能影响配对。局域网发现用 UDP 47435，加密配对用 TCP 47435，屏幕及调试用 TCP 47431。无需将这些端口映射到公网。

## 全屏扩展

Mac 端根据系统提示授予屏幕录制权限。Windows 按 Esc 退出全屏。扩展依赖 macOS 虚拟显示接口，系统版本、网络和硬件解码能力会影响兼容性。

- 家庭或有线模式不设累计画面额度和固定扩展时长。16∶9 动态档最高 3840 × 2160，静止时可补发无损画面。显示效果受物理面板限制。
- 手机热点请选择省流模式，默认画面额度 12 MiB。下载软件和网络传输开销另计。

## 应用调试

Windows 主动开启后，受信任的 Mac 可查看窗口标题、读取前台控件、切换窗口、输入和点击。截图需要另行勾选。请先收起敏感内容，仅用于有权限的设备和应用。点客户端「停止调试」即可结束。

将 Mac 应用放在固定位置，点「复制 MCP 配置」，按所用 MCP 客户端的要求添加配置。复制的配置含本机路径，请勿公开分享。源码断点仍由对应 IDE 处理。

## 应用和终端

仅在信任对端时选择「应用和终端」。此时 Windows 会打开可见的 PowerShell 窗口，Mac 可在本次会话中以普通用户权限执行命令，包括读取、修改和删除文件。红色停止按钮会提示终端已授权。只需要界面操作时请选择「应用调试」。

Mac 0.6.0 提供 `qa_terminal` 工具，支持打开终端、运行命令、查询状态和停止当前命令。每条命令在独立进程中执行，限单行 1024 字符，最长 120 秒。标准输出和错误输出各保留前 16 KiB。查看结果时请同时核对退出码和截断标记。回执不明确时，只查询原任务状态，避免重复执行。

点击「停止当前命令」可保留连接。关闭终端窗口或点击「停止调试」会结束本次共享。锁屏或检测到断线时也会停止。停止不会撤销已完成的文件操作。

## 更新与隐私

两端点击「获取更新」可打开最新发布页。关闭旧版后，Mac 替换应用，Windows 重新运行安装包即可保留本机配对。Mac 0.5.1 配对服务与新版 Windows 客户端兼容。Windows 安装包只为当前用户安装，不添加开机启动项。可在系统应用列表中卸载。

公开包不含预配对信息。Windows 使用当前用户的系统数据保护保存配对。请勿在公开反馈中附带配对码、配对文件、窗口内容或原始日志。
