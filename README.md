# Windows-use

Windows 笔记本可以作为 Mac 的扩展屏，也可以主动共享应用、后台终端与受控文件沙箱给 Mac 调试。0.8.0 提供全生态多 Agent MCP 中枢（同时支持 `stdio` 双帧格式与本机 `127.0.0.1` Streamable HTTP），不限于 Codex 与 Antigravity，可一键接入 Claude Desktop、Claude Code、Cursor、Windsurf、VS Code / Copilot、Zed、Gemini CLI 以及 LangGraph / AutoGen / OpenAI SDK / 容器化多智能体框架。

| 设备 | 下载 | 要求 |
| --- | --- | --- |
| Mac | [下载 Windows-use.app 压缩包](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use-Mac-universal.zip) | macOS 14 或更高，Apple 芯片或 Intel |
| Windows | [下载 x64 安装包](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use-Setup-x64.exe) · [便携版](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use.exe) | Windows 11 x64，需标准媒体组件 |

[最新版本](https://github.com/corn12138/Windows-use/releases/latest) · [SHA-256 校验值](https://github.com/corn12138/Windows-use/releases/latest/download/SHA256SUMS.txt)

公开 Mac 应用包采用匿名临时签名（未附带个人开发者身份或公证），因此跨版本直接覆盖临时签名包时 macOS 可能要求重新确认屏幕录制开关；若本机钥匙串中已有 Apple Development 免费开发证书，使用本机签名固定应用身份后，后续版本升级即可持续沿用已授予的屏幕录制权限。请从本仓库核对下载来源和校验值，遵循设备的安全策略。

## 连接两台电脑

1. Mac 解压 ZIP，将 Windows-use.app 放入应用程序目录并打开。选择网络模式，点击「开始配对」。应用内置单进程原生服务，无需安装 Go、Python 或其他开发工具。
2. Windows 运行安装包或便携版，点击「配对 Mac」。两台电脑应连接可互访的同一可信局域网或专用有线链路，允许本地网络访问。
3. 将 Windows 显示的六位数字输入 Mac，点击「确认配对」。Mac 显示已就绪后，在 Windows 确认。配对期间无需抄写地址或搬运配对文件。
4. 在 Windows 选择「全屏扩展」「应用调试」或「应用和终端」（支持全屏扩展与调试/终端同时并行开启）。保持 Mac 应用开启。网络变化、停止服务或退出应用后，重新配对。

若未发现 Mac，检查服务窗口是否显示「等待 Windows」，确认路由器允许两台设备互访。访客网络、无线隔离或过滤广播的热点可能影响配对。局域网发现用 UDP 47435，加密配对用 TCP 47435，屏幕及调试用 TCP 47431。无需将这些端口映射到公网。

## 全屏扩展

Mac 端根据系统提示授予屏幕录制权限。Windows 按 Esc 退出全屏。扩展依赖 macOS 虚拟显示接口，系统版本、网络和硬件解码能力会影响兼容性。内置单进程零管道采集硬编、3 秒心跳保活、WIC 快速静帧解码与瞬断保屏自动重连。

- 家庭或有线模式不设累计画面额度和固定扩展时长。16∶9 动态档最高 3840 × 2160，静止时可补发无损画面。显示效果受物理面板限制。
- 手机热点请选择省流模式，默认画面额度 12 MiB。下载软件和网络传输开销另计。

## 全生态多 Agent MCP 协同

Windows 主动开启调试后，点 Mac 应用右下角「接入多 Agent ▾」：

- **一键接入本机已安装客户端**：自动无损合并配置至本机检测到的 Antigravity、Codex、Claude Desktop、Claude Code、VS Code / Copilot、Cursor、Windsurf、Gemini CLI、Zed，重新配对 Windows 后无需修改任何配置文件。
- **全协议兼容（`stdio` + `Streamable HTTP`）**：
  - `stdio` 模式自动识别标准换行 JSON（NDJSON）与 `Content-Length` 帧头，支持无参数直接启动或 `mcp` 子命令，并按客户端握手的 MCP 协议版本（`2024-11-05` 至 `2025-11-25`）自适应输出结构。
  - 本机回环 **Streamable HTTP** 端点默认监听 `http://127.0.0.1:47436/mcp`（强制 Bearer 令牌鉴权并拦截浏览器跨站 `Origin`），供 LangGraph、AutoGen、CrewAI、OpenAI Agents SDK、容器及自定义多智能体编排框架直接连接。
- **多 Agent 并发安全与前台租约锁**：
  - 按 Agent 会话隔离 `requestId` 幂等命名空间，不同大模型同时发送相同请求编号互不冲突。
  - 前台界面写操作（`qa_act`）内置 3.5 秒协作租约锁，防止多个 Agent 同时抢鼠标或互废快照；只读观察（`qa_status`、`qa_observe`、`qa_screenshot`）及后台任务（`qa_terminal`、`qa_file`）允许跨 Agent 并行调用。

## 应用、后台终端与 Workspace 文件沙箱

仅在信任对端时选择「应用和终端」。此时 Windows 会打开可见的 PowerShell 状态窗口与红色停止提示条，Mac 侧多 Agent 可在本次会话中以普通用户权限后台静默执行命令（不抢夺当前前台测试窗口焦点、不作废 UI 快照），并在受控沙箱目录 `%LOCALAPPDATA%\Windows-use\Workspace` 内读写测试文件。只需要界面操作时请选择「应用调试」。

- `qa_terminal`：支持 `open`、`run`、`status` 和 `cancel`。每条命令在独立作业对象中执行，限单行 4096 字符，最长 120 秒，标准输出和错误输出各保留前 64 KiB，自动注入 `$env:WU_WORKSPACE` 指向沙箱目录。
- `qa_file`：支持在 Workspace 沙箱目录内 `list`、`write`、`read` 和 `delete`（单文件上限 16 MiB，严格阻止路径越界与重解析点）。

点击「停止当前命令」可保留连接。关闭终端窗口、点击右上角红色「停止调试」或按 `Ctrl+Alt+F8` 会立即结束本次共享。锁屏或检测到断线时也会停止。停止不会撤销已完成的文件操作。

## 更新与隐私

两端点击「获取更新」可打开最新发布页。关闭旧版后，Mac 替换应用，Windows 重新运行安装包即可保留本机配对。Windows 安装包只为当前用户安装，不添加开机启动项。可在系统应用列表中卸载。

公开包不含预配对信息。Windows 使用当前用户的系统数据保护保存配对。请勿在公开反馈中附带配对码、配对文件、HTTP 鉴权令牌、窗口内容或原始日志。
