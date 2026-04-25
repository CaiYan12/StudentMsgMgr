# StudentMsgMgr

学生信息管理桌面应用，基于 Qt 6 + MSVC 2022 (C++17) 开发。

## 功能

- 学生信息的增删改查（学号、姓名、性别、年龄、专业、班级）
- CSV 文件导入/导出（BOM 编码，Excel 兼容）
- QTableWidget 表格展示

## 环境要求

- Qt 6.10.0 (msvc2022_64)
- MSVC 2022 (v143)
- Windows 10/11 x64

## 构建

```bat
build.bat          # Release
build_debug.bat    # Debug
```

或使用 VSCode：`Ctrl+Shift+B` 构建，`F5` 调试运行。

## 运行

构建产物位于 `release/StudentMsgMgr.exe`，首次构建后需部署 Qt 依赖：

```bat
C:\Qt\6.10.0\msvc2022_64\bin\windeployqt.exe release\StudentMsgMgr.exe --release
```

## 项目结构

```
StudentMsgMgr/
├── main.cpp              # 入口
├── student.h/cpp         # 学生数据模型
├── studentmanager.h/cpp  # 数据管理（CRUD + 文件读写）
├── mainwindow.h/cpp/ui   # 主窗口界面
├── StudentMsgMgr.pro     # Qt 工程文件
├── build.bat             # Release 构建脚本
├── build_debug.bat       # Debug 构建脚本
└── .vscode/              # VSCode 配置
```

## 版本

- **v0.1.0** — 基础 CRUD + CSV 文件读写

## 许可

MIT
