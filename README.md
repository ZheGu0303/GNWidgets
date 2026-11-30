# GNWidgets

基于 Qt 6 的自定义控件/启动器界面工程。

## 环境要求

| 依赖 | 版本 |
|---|---|
| Windows | 10 / 11 x64 |
| Visual Studio | 2022 或 2026，勾选“使用 C++ 的桌面开发” |
| CMake | 3.21 或更高 |
| Qt | 6.10（`msvc2022_64` 套件） |

## 构建与编译命令

在项目根目录打开终端（PowerShell / cmd），按顺序执行：

**1）配置工程（生成 VS 工程，首次或改过 CMakeLists 后执行）**

```powershell
cmake -S . -B build
```

生成 `build\GNWidgets.slnx` / `build\GNWidgets.vcxproj`，可直接用 Visual Studio 打开。
无需 `-DCMAKE_PREFIX_PATH`，Qt 位置会被自动检测（见下文）。

**2）编译 Debug**

```powershell
cmake --build build --config Debug
```

**3）编译 Release**

```powershell
cmake --build build --config Release
```

这两条命令完成：moc/uic/rcc 预处理 → 编译 → 链接 → 调用 `windeployqt` 把 Qt DLL 和插件拷到 exe 同级目录。

**其它常用命令**

```powershell
cmake --build build --config Debug --target GNWidgets   # 只构建主程序
cmake --build build --config Debug --target clean       # 清理中间文件
cmake -S . -B build --fresh                             # 丢弃缓存重新配置
```

**运行**

```powershell
.\build\debug\GNWidgets.exe     # Debug 版
.\build\release\GNWidgets.exe   # Release 版
```

DLL 已部署到 exe 旁边，直接双击也能运行；在 Visual Studio 里打开 `build\GNWidgets.slnx` 后按 F5 可断点调试。

**Qt 装在非默认位置时**（任选一种）：

```powershell
# 方式一：配置时指定
cmake -S . -B build -DCMAKE_PREFIX_PATH=D:/SDK/Qt/6.10.1/msvc2022_64

# 方式二：设置环境变量后重新配置
$env:QTDIR = "D:/SDK/Qt/6.10.1/msvc2022_64"
cmake -S . -B build

# 方式三：安装到默认目录 C:\Qt\6.10.1\msvc2022_64
```

## Qt 路径的自动检测顺序

1. 命令行传入的 `-DCMAKE_PREFIX_PATH=...` 或 `-DQt6_DIR=...`
2. 环境变量 `QTDIR` / `QT_ROOT` / `QT_INSTALL_PREFIX`
3. 默认安装位置 `C:\Qt\6.*\msvc*_64`（取版本最高的一个）

全部找不到时，配置阶段会报错并提示上面三种解决方式。

## 产物结构

```
build\
  GNWidgets.slnx / GNWidgets.vcxproj     VS 工程
  CMakeFiles\ ...                        中间文件
  generated\                             moc_*.cpp、qrc_*.cpp 等自动生成文件
  debug\   GNWidgets.exe + Qt6*D.dll + platforms\ ...   可直接运行
  release\ GNWidgets.exe + Qt6*.dll  + platforms\ ...   可直接分发
```

Qt 的自动生成文件都放在 `build\generated`，在 Visual Studio 的解决方案资源管理器里统一显示在 **Generated Files** 过滤器下，不和源码混在一起。

`build\debug`、`build\release` 是自包含目录，拷到没装 Qt 的机器上也能运行（仍需 VC++ 运行库，或自行执行 `windeployqt --compiler-runtime`）。

## 常见问题

- **找不到 cmake**：安装 CMake 并勾选“Add CMake to the system PATH”。
- **找不到 Qt6 / 版本过低**：本工程要求 Qt ≥ 6.10，确认安装时选了 MSVC 2022 64-bit 套件。
- **换 Qt 版本后报错**：执行 `cmake -S . -B build --fresh` 或删掉 `build\` 后重新配置，让 CMake 重新查找。
