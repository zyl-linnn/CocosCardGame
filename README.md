# CocosCardGame —— Cocos2d-x 纸牌游戏

基于 Cocos2d-x 3.17 引擎开发的 C++ 纸牌游戏项目。（引擎有点老了）

## 项目结构

```
CocosGames/QuickStart/
├── Classes/                  # 游戏源码
│   ├── AppDelegate.cpp/h     # 入口、初始化
│   ├── CardSprite.cpp/h      # 卡牌触摸交互
│   ├── GameScene.cpp/h       # 主游戏
│   └── GameLogic.h           # 游戏逻辑
├── Resources/                # 游戏运行时资源
├── proj.win32/               # Visual Studio 工程文件
├── proj.android/             # Android 工程配置
├── proj.ios_mac/             # iOS/Mac 工程配置
├── proj.linux/               # Linux 工程配置
├── CMakeLists.txt            # CMake 构建脚本
└── cocos-project-template.json
├── res/                      # 设计素材
├── cocos_environment_setup.md   # 环境搭建备注文档
└── 纸牌游戏_程序设计交付文档.md  # 程序设计交付文档
```

## 环境要求

- **VC 2019**（MSVC C++ 编译器）
- **CMake 3.6+**
- **Cocos2d-x 3.17** 引擎（自己单独下载）

## 快速开始

### 1. 下载引擎

从 [Cocos2d-x 官网](https://www.cocos.com/en/cocos2dx) 下载 `cocos2d-x-3.17.zip`，解压到本项目同级目录即可：

```
ruanjian/
├── CocosCardGame/          # 本项目
└── cocos2d-x-3.17/         # 引擎（太大了不传，不搞绿色化了）
```

### 2. 创建引擎软链接

```powershell
cd CocosGames\QuickStart
cmd /c "mklink /J cocos2d ..\..\cocos2d-x-3.17"
```

### 3. CMake 配置 & 编译

```powershell
cmake -B build -G "Visual Studio 16 2019" -A Win32
cmake --build build --config Debug
```

### 4. 运行

```powershell
.\build\bin\TemplateCpp\Debug\TemplateCpp.exe
```

## 详细文档

参见 `cocos_environment_setup.md` 了解完整的环境搭建经历等内容。

## 开发日志

- 环境搭建：CMake + VS 2019 Win32 
- 方块网格触摸交互验证等
- 卡牌触摸点击等
- 游戏场景基础框架等

## GitHub 仓库
本仓库
https://github.com/zyl-linnn/CocosCardGame
各种方式联系本人进一步交流
