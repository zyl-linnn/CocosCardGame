# Cocos2d-x 3.17 项目环境搭建说明文档

## 概述
因为 Cocos2d-x 3.17 默认自带的 Python 命令行工具 (`cocos.py`) 强烈依赖老旧的 Python 2 语法和字符编码，在纯 Python 3 环境下会频繁报错（如 UnicodeDecodeError, ConfigParser module not found 等）。
为了快速推进开发并避免在系统上安装废弃的 Python 2.x 污染环境，我们可以直接使用底层模板库拉取工程，利用 CMake 和 VS Code 完成编译和开发。

## 依赖环境
* Python 3.x (用于后续一些辅助脚本，并非生成必须)
* CMake 3.x 或更高版本 (用于构建项目依赖网)
* Visual Studio (例如 2019，用于提供 MSVC C++ 编译器和 Windows SDK)
* VS Code (配有 C/C++ 与 CMake Tools 扩展)

## 纯手工通过模板创建 Cocos 游戏工程的步骤

### 1. 建立工程基本结构
利用 PowerShell 复制 Cocos 引擎自带的 C++ 默认模板到我们的工作区，并创建联接。

```powershell
# 创建项目文件夹
New-Item -ItemType Directory -Force CocosGames\QuickStart

# 把引擎包里面的 cpp 模板内容拷贝过来
Copy-Item -Recurse -Force cocos2d-x-3.17\templates\cpp-template-default\* CocosGames\QuickStart\

# 重命名 Visual Studio 相关的工程文件 (将默认的 HelloCpp 替换为你喜欢的工程名)
Rename-Item CocosGames\QuickStart\proj.win32\HelloCpp.vcxproj QuickStart.vcxproj
Rename-Item CocosGames\QuickStart\proj.win32\HelloCpp.vcxproj.filters QuickStart.vcxproj.filters
Rename-Item CocosGames\QuickStart\proj.win32\HelloCpp.vcxproj.user QuickStart.vcxproj.user
Rename-Item CocosGames\QuickStart\proj.win32\HelloCpp.sln QuickStart.sln

# 核心：将真实的引擎源代码映射进来。不要直接拷贝会太大，用系统级软链接即可。
cmd /c "mklink /J CocosGames\QuickStart\cocos2d cocos2d-x-3.17"
```

### 2. 替换工程内的模板变量
遍历项目中包含旧名字 `HelloCpp` 的配置文件与源代码，并替换成新的项目名 `QuickStart`。

```powershell
Get-ChildItem -File -Recurse CocosGames\QuickStart | Where-Object { $_.Extension -in '.cpp', '.h', '.sln', '.vcxproj', '.filters', '.user' } | ForEach-Object { 
    $c = Get-Content $_.FullName -Raw
    if ($c -match 'HelloCpp') { 
        $c = $c -replace 'HelloCpp', 'QuickStart'
        Set-Content $_.FullName $c 
    } 
}
```

### 3. 在 VS Code 中进行编译与调试
* **方法 1：利用 VS Code CMake Tools 插件(推荐)**  
  通过 VS Code 命令面板 `Ctrl+Shift+P` 执行 `CMake: Select a Kit` 选择 Visual Studio 对应版本的编译器。随后点击底部的 `Build` (生成) 及 `Run` (运行) 按钮。
* **方法 2：利用命令行**
  ```powershell
  cd CocosGames\QuickStart
  cmake -B build
  cmake --build build --config Debug
  ```

### 4. 业务代码入口
项目开发入口文件位于：
* `Classes/AppDelegate.cpp` - 负责引擎入口配置（如分辨率适配、初始化场景）。
* `Classes/HelloWorldScene.cpp` - 第一个展示的场景，我们在该初始化 `init()` 方法中构建了 4x4 的点触方块用于测试。
