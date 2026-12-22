# Windows-use

Windows 笔记本可以作为 Mac 的扩展屏，也可以主动共享应用、后台终端与受控文件沙箱给 Mac 调试。从 0.9.0 起取消扩展屏的画面流量额度与单次时长限制，并通过**「通用 Agent Skills 标准层 + 全局 CLI + 多协议 MCP（`stdio` & `Streamable HTTP`）」三层统一架构**打通市面上所有 AI Coding Agent 与多智能体框架（包括 ZCode、DeepSeek Harness、Qoder、Claude Desktop / Code、Codex、Antigravity、Cursor、Windsurf、VS Code / Copilot、Zed、LangGraph 等）。

| 设备 | 下载 | 要求 |
| --- | --- | --- |
| Mac（Apple 芯片） | [下载 Apple Silicon 专版](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use-Mac-Apple-Silicon.zip) | macOS 14 或更高，M1 / M2 / M3 / M4 等 Apple 芯片 (`arm64`) |
| Mac（Intel 芯片） | [下载 Intel 专版](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use-Mac-Intel.zip) | macOS 14 或更高，Intel 处理器 (`x86_64`) |
| Windows | [下载 x64 安装包](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use-Setup-x64.exe) · [便携版](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use.exe) | Windows 11 x64，需标准媒体组件 |

[最新版本](https://github.com/corn12138/Windows-use/releases/latest) · [SHA-256 校验值](https://github.com/corn12138/Windows-use/releases/latest/download/SHA256SUMS.txt)

公开 Mac 应用包采用匿名临时签名（未附带个人开发者身份或公证）；更新后，macOS 可能要求重新确认屏幕录制权限。请从本仓库核对下载来源和校验值，遵循设备的安全策略。

## 连接两台电脑

1. Mac 解压 ZIP，将 Windows-use.app 放入应用程序目录并打开。选择网络模式，点击「开始配对」。应用内置单进程原生服务，无需安装 Go、Python 或其他开发工具。
2. Windows 运行安装包或便携版，点击「配对 Mac」。两台电脑应连接可互访的同一可信局域网或专用有线链路，允许本地网络访问。
3. 将 Windows 显示的六位数字输入 Mac，点击「确认配对」。Mac 显示已就绪后，在 Windows 确认。配对期间无需抄写地址或搬运配对文件。
4. 在 Windows 选择「全屏扩展」「应用调试」或「应用和终端」（支持全屏扩展与调试/终端同时并行开启）。保持 Mac 应用开启。网络变化、停止服务或退出应用后，重新配对。

若未发现 Mac，检查服务窗口是否显示「等待 Windows」，确认路由器允许两台设备互访。访客网络、无线隔离或过滤广播的热点可能影响配对。局域网发现用 UDP 47435，加密配对用 TCP 47435，屏幕及调试用 TCP 47431。无需将这些端口映射到公网。

## 全屏扩展（不限时长与画面流量）

Mac 端根据系统提示授予屏幕录制权限。Windows 按 Esc 退出全屏。扩展依赖 macOS 虚拟显示接口，系统版本、网络和硬件解码能力会影响兼容性。内置单进程零管道采集硬编、3 秒心跳保活、WIC 快速静帧解码与瞬断保屏自动重连。

- **所有模式均不设累计画面流量上限，也不设单次扩展时长限制**：
  - **家庭 / 有线 · 4K 模式**：16∶9 动态档最高 3840 × 2160 高码率，静止时自动补发无损画面。
  - **移动 / 热点 · 低码率模式**：采用省带宽动态码率与静止补清，方便在手机热点下长时间流畅扩展而不断流。

## 全生态多 Agent 统一接入（通用 Skill + CLI + MCP）

点击 Mac 应用右下角「接入多 Agent ▾」选择「一键安装通用 Skill + 接入本机全部已安装 Agent」（或运行 `desktop-qa agents sync`），一次性打通三层通用接入：

1. **通用 Agent Skills 开放标准（免配 MCP 通杀层）**：
   - 自动安装 `~/.agents/skills/windows-use/SKILL.md` 与全局 CLI 命令 `~/.local/bin/windows-use`（支持 `status`、`observe`、`act`、`screenshot`、`terminal`、`file` 全套子命令）。
   - 任何支持 `.agents/skills` 或具备终端调用能力的 Agent Harness（如 **ZCode、DeepSeek Harness、Claude Code、Codex、Antigravity、OpenClaw** 等），即使不单独配置 MCP，也能自动识别技能并直接调用同一多 Agent 协调内核。
2. **已知客户端 + 启发式通用 `mcp.json` 自动发现**：
   - 自动无损合并配置至本机检测到的 Antigravity、Codex、Claude Desktop、Claude Code、VS Code / Copilot、Qoder、Cursor、Windsurf、Kiro、Gemini CLI、Zed，并自动扫描 `~/.*` 与 `~/.config/*` 下遵循标准 `mcpServers` 结构的配置文件；对任意自定义路径还可执行 `windows-use agents add <配置文件路径>` 一键注入。
3. **双传输协议（`stdio` + `127.0.0.1:47436/mcp` Streamable HTTP）与多 Agent 租约锁**：
   - `stdio` 自适应 NDJSON、`Content-Length` 帧头、批量请求及无参数直连；本机回环 HTTP 端点带 Bearer 令牌鉴权与浏览器 `Origin` 跨站拦截。
   - 按 Agent 会话隔离 `requestId` 幂等空间，前台 `qa_act` 内置 3.5 秒协作租约锁防抢鼠标，只读观察与后台 `qa_terminal` / `qa_file` 支持跨 Agent 并行。

## 0.9.2 前台鼠标与键盘调试

两端更新后，在 Windows 开启「应用调试」或「应用和终端」。先用 `observe` 读取前台窗口，每一步只使用最新快照列出的动作。操作会移动真实鼠标或输入文字，请留意前台窗口。

- **浏览器**支持 `ctrl+l`、`ctrl+t`、`ctrl+r`、`ctrl+tab`、`ctrl+shift+tab` 和 `alt+left/right` 等快捷键。Chrome 页面控件过多时，若能独立核实地址栏，可用 `focus_address` 聚焦，再按 `ctrl+a`、输入文字并按回车。此时可用的按键以窗口返回的列表为准。
- **鼠标**需要 Windows 端允许截图。每次先截取当前窗口，再按预览图像素调用 `move` 悬停、`tap` 单击、`double_tap` 双击、`right_tap` 右击、`scroll` 滚动或 `drag` 拖动。拖动只在同一前台窗口内进行，参数为 `x1,y1,x2,y2`。截图超过 60 秒请重新获取。
- **操作验证**可用 `-expect-title "Google 搜索"` 或 MCP 的 `expect.titleContains` 检查同一窗口标题是否变化并包含指定文字。还可核对控件文本、值或状态。收到 `unknown` 或 `unverified` 时先重新观察，避免重复提交。

## 应用、后台终端与 Workspace 文件沙箱

仅在信任对端时选择「应用和终端」。此时 Windows 会打开可见的 PowerShell 状态窗口与红色停止提示条，Mac 侧多 Agent 可在本次会话中以普通用户权限后台静默执行命令（不抢夺当前前台测试窗口焦点、不作废 UI 快照），并在受控沙箱目录 `%LOCALAPPDATA%\Windows-use\Workspace` 内读写测试文件。只需要界面操作时请选择「应用调试」。

- `qa_terminal` / `windows-use terminal`：支持 `open`、`run`、`status` 和 `cancel`，限单行 4096 字符，最长 120 秒，输出各保留前 64 KiB，自动注入 `$env:WU_WORKSPACE`。
- `qa_file` / `windows-use file`：支持在 Workspace 沙箱目录内 `list`、`write`、`read` 和 `delete`（单文件上限 16 MiB，严格阻止路径越界与重解析点）。

点击「停止当前命令」可保留连接。关闭终端窗口、点击右上角红色「停止调试」或按 `Ctrl+Alt+F8` 会立即结束本次共享。锁屏或检测到断线时也会停止。停止不会撤销已完成的文件操作。

## 更新与隐私

**从 0.9.0 或更早版本升级**需要手动安装一次。退出旧版后，Mac 将对应架构的应用替换到原位置，Windows 安装版运行安装包，便携版替换原 EXE。Windows 安装包只为当前用户安装。

**从 0.9.1 起**，两端启动约 12 秒后检查一次 GitHub 上的签名清单，之后每 6 小时检查一次。没有新版时不弹窗。看到「有新版本」或点击「检查更新」，确认后才下载本机所需的完整更新包。校验通过后，程序原位替换并重启。Windows 安装版和便携版都更新原 EXE，保留配对文件。Mac 重启后需重新配对。程序不会自动开启共享、终端或截图权限。

请在配对、投屏和终端会话结束后更新。下载过程中开始共享时，本次安装会暂缓。网络失败或校验不通过时，当前版本继续可用。可在 Mac 应用菜单或右击 Windows 窗口标题栏关闭「自动检查更新」，也可从同一菜单打开 GitHub 发布页。

公开包不含预配对信息。Windows 使用当前用户的系统数据保护保存配对。请勿在公开反馈中附带配对码、配对文件、HTTP 鉴权令牌、窗口内容或原始日志。
