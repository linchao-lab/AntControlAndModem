# AntControlAndModem

增益星通天线与 Modem 上位机（Qt/C++）。

## 目录说明

| 目录 | 说明 |
|------|------|
| `01-源代码/AntControlAndModem` | Qt 工程源码（`AntControlAndModem.pro`） |
| `02-项目初始资料` | 项目初始文档与归档 |

## 构建要求

- Qt 5（Widgets、SerialPort、Network）
- C++11 编译器
- 使用 Qt Creator 或 `qmake` + `make` 打开 `01-源代码/AntControlAndModem/AntControlAndModem.pro` 进行编译

## 配置

运行目录下的 `ThisConfig.ini`、`AntConfig.ini` 等用于本地连接与天线参数配置，请按现场环境修改。