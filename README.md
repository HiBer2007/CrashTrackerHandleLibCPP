# CrashTrackerHandleLibCPP — 崩溃捕获静态库 (C++)

> 通用 Windows 崩溃捕获库（仅依赖 `dbghelp.lib`，无 Qt；C++17）。
> 发布协议：**LGPL-2.1**（见 `LICENSE`）。独立仓库，供任意 C++ 项目
> add_subdirectory / 链接复用；配套的崩溃**分析工具**在独立仓库
> [CrashTracker](https://github.com/HiBer2007/CrashTracker)（GUI/CLI EXE，
> 非 C++ 项目可单独复用 `CrashTracker.exe`）。

## 功能

- 挂载 SEH 未处理异常过滤器（`SetUnhandledExceptionFilter`）+ 可选 CRT 报告钩子
  （`_CrtSetReportHookW2`，Debug 下捕获 `HEAP_CORRUPTION` 等堆故障）；
- 崩溃瞬间输出 **minidump（.dmp）+ 调用栈（.trace）+ 元数据（.meta）**
  到 `<宿主exe目录>/crash-report/<时间戳>/`（另写 `crash_signal.txt`）；
- 落盘后自动拉起同目录 `CrashTracker.exe` 分析工具（GUI 弹窗或 `--cli` 转发到宿主控制台）；
- CRT 钩子路径在堆损坏前提下仍工作：钩子内禁止一切堆分配，只用栈缓冲 + Win32 API。

## 集成（CMake）

```cmake
add_subdirectory(CrashTrackerHandleLibCPP)   # 或 add_subdirectory(路径 CrashTrackerHandleLibCPP_build)
target_link_libraries(MyApp PRIVATE CrashTrackerHandleLib)
```

源码侧：

```cpp
#include <crash_reporter.h>

int main() {
    HiBerCTM::InstallCrashHandler();        // 必做: SEH 钩子 (dumpDir="" 时 = exe 目录)
    HiBerCTM::InstallCrtReportHook();       // 可选: Debug 构建捕获 HEAP_CORRUPTION
    HiBerCTM::SetCrashAppName("MyApp");     // 报告中的应用名
    HiBerCTM::SetCrashHelpText("How to report...");  // 自定义排查指南 (可选)
    HiBerCTM::AddCrashTypeInfo("MY_ERR", "...");     // 自定义崩溃类型描述 (可选)
    // ...
}
```

## API 一览（namespace `HiBerCTM`）

| 函数 | 说明 |
|------|------|
| `InstallCrashHandler(dumpDir = "")` | 安装 SEH 未处理异常过滤器；`""` → 宿主 exe 目录 `crash-report/<时间戳>/` |
| `InstallCrtReportHook()` | 安装 CRT 报告钩子（仅 `_DEBUG` 生效），捕获 HEAP_CORRUPTION / `_CrtIsValidHeapPointer` 断言 |
| `SetCrashAppName(name)` | 报告中的应用名称 |
| `SetCrashHelpText(text)` | 报告中的"What to do"排查指南 |
| `AddCrashTypeInfo(name, desc)` | 为指定崩溃类型附加人类可读描述 |
| `SetCrashCliMode(enabled)` | `true` 时崩溃启动 `CrashTracker --cli`（宿主经匿名管道读报告回原终端） |

## 示例

`examples/` 目录含最小集成示例（`example [crash] [heap]`：正常退出 / 触发空指针 /
触发堆损坏）。独立构建：

```powershell
cmake -B build -S examples
cmake --build build --config Release
```

## 部署要求

- 产物还需 `CrashTracker.exe` 与宿主同目录（崩溃后自动拉起）；
  从 [CrashTracker](https://github.com/HiBer2007/CrashTracker) 仓库构建或 Releases 获取。
- 报告目录结构：`crash-report/<date_time>/crash_<ts>.dmp|.trace|.meta` + `crash_signal.txt`。

## 文档

- `usage.md` — 使用文档（快速开始 / 公共 API / 典型用法 / 注意事项）

## 许可证

LGPL-2.1（GNU Lesser General Public License v2.1），见 `LICENSE`。