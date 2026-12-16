# Gainsat Station Control · 安装包

本目录存放 **Windows 安装程序**（CMake CPack + **Inno Setup 6** 现代向导，含 `windeployqt` 部署的 Qt 运行库）。做法与 GCSPlatform 的 GainsatMonitor 安装包相同。

## 生成

在 `01-源代码/AntControlAndModemNext` 下执行：

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\packaging\windows\make-package.ps1
```

需本机安装 [Inno Setup 6](https://jrsoftware.org/isinfo.php)（`winget install JRSoftware.InnoSetup`）。脚本会编译、测试，再打安装包。

## 产物

| 文件 | 说明 |
|------|------|
| `GainsatStationControl-0.1.0-Setup-win64.exe` | 简体中文安装向导；桌面快捷方式始终创建；默认安装目录 **`C:\Program Files\Gainsat Station Control`** |

主程序为安装目录下的 `bin\AntControlAndModemNext.exe`。开始菜单分组为 **Gainsat Station Control**，其中包含卸载项。

## 配置

安装目录不可写时，网络设置和卫星预设保存在 `%LOCALAPPDATA%\Gainsat Station Control\`。首次启动从安装目录或旧版 `%LOCALAPPDATA%\GainStar\AntControlAndModemNext\` 复制初始 `ThisConfig.ini` 与 `AntConfig.ini`。卸载时可以选择是否保留该配置目录。

## 卸载

- **开始菜单**：`Gainsat Station Control` → **卸载 Gainsat Station Control**
- **系统设置**：`设置` → `应用` → 已安装的应用 → **Gainsat Station Control** → 卸载
- 卸载程序位于安装目录下的 `unins000.exe`