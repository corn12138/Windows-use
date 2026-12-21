# Windows-use

Windows x64 桌面客户端，将 Windows 电脑作为 Mac 的扩展屏，也可在 Windows 端手动开启前台应用调试。

**[下载安装包](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use-Setup-x64.exe)**　·　[便携版](https://github.com/corn12138/Windows-use/releases/latest/download/Windows-use.exe)　·　[发布记录和校验值](https://github.com/corn12138/Windows-use/releases/latest)

## 首次使用

本仓库只发布 Windows 客户端。使用扩展或调试功能需要另行取得兼容的 Windows-use Mac 服务端，运行在同一可信局域网。仅安装此客户端无法独立投屏。

1. 在具备标准媒体组件的 Windows 11 x64 电脑上运行安装包。安装范围为当前用户。安装包和客户端尚未进行代码签名。
2. 在 Mac 启动已安装客户端的配对服务。Windows 点击「配对 Mac」，把显示的六位数字输入自己的 Mac。确认两端提示后保存配对。
3. 选择「全屏扩展」或「应用调试」。两种模式需要分别开启。按 Esc 退出扩展。使用调试前请收起无关窗口，可随时在 Windows 点击「停止调试」。

家庭模式支持最高 3840 × 2160 动态视频和最高 3840 × 2400 无损静帧。实际效果取决于屏幕比例、解码能力和网络条件。使用手机热点时请切换到省流模式。

## 更新与卸载

点击客户端的「获取更新」前往最新发布页。下载新版安装包，退出客户端后运行即可覆盖安装并保留本机配对。Mac 会话到期或换网后可能需要重新配对。可在 Windows 已安装的应用列表中卸载。

安装包不含配对信息。配对数据由当前 Windows 用户的系统凭据保护。应用调试可读取前台控件和窗口标题并执行操作，截图需要另外勾选。请只在经授权的设备和应用上开启。请勿在公开反馈中附带配对码、配对文件、窗口内容或未经处理的日志。
