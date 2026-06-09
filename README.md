# C++ Qt 菜品识别软件框架

这是一个基于 **Qt Widgets + qmake + C++17** 的菜品识别软件框架。当前阶段只提供工程结构、模块接口、调用链和中文注释，不实现真实图像识别算法、模型推理或 HTTP 服务请求。

## 目录结构

```text
DishRecognizer.pro              qmake 工程文件
src/main.cpp                    程序入口
src/ui/MainWindow               Qt Widgets 主界面
src/app/AppController           UI 与业务服务之间的控制层
src/app/RecognitionService      统一识别服务入口
src/config/AppConfig            应用配置和识别模式
src/models/ImageData            图片输入数据封装
src/models/RecognitionResult    识别结果封装
src/recognition/IRecognizer     识别器统一接口
src/recognition/LocalModel...   本地模型后端占位实现
src/recognition/Http...         HTTP 服务后端占位实现
src/recognition/Factory         识别器工厂
```

## 运行机制

程序启动后，`main.cpp` 创建 `QApplication` 和 `MainWindow`。用户在主窗口中选择菜品图片后，界面只负责图片预览和按钮事件，不直接接触任何识别算法。

点击“开始识别”时，调用链如下：

```text
MainWindow
  -> AppController
    -> RecognitionService
      -> RecognizerFactory
        -> IRecognizer
          -> LocalModelRecognizer 或 HttpRecognizer
      <- RecognitionResult
  <- RecognitionResult
MainWindow 显示结果
```

## 具体例子

例如用户选择 `hotpot.jpg`，并把识别模式切换为“HTTP 服务模式”。`MainWindow` 会把图片路径传给 `AppController`，`AppController` 加载图片并封装为 `ImageData`，再调用 `RecognitionService`。服务层通过 `RecognizerFactory` 根据 `AppConfig` 创建 `HttpRecognizer`，最后调用统一接口 `IRecognizer::recognize()`。

当前框架不会真正上传图片；`HttpRecognizer` 中只保留 TODO 注释，说明后续应使用 `QNetworkAccessManager` 构造请求、上传图片、解析 JSON 响应，并把菜品名称、置信度和候选结果填入 `RecognitionResult`。

## 构建方式

在安装 Qt 和 qmake 的环境中执行：

```powershell
qmake DishRecognizer.pro
nmake
```

如果使用 MinGW 套件，第二步通常是：

```powershell
mingw32-make
```

## 后续扩展点

- 在 `LocalModelRecognizer` 中接入 OpenCV、ONNX Runtime 或 TensorRT。
- 在 `HttpRecognizer` 中实现图片上传、响应解析和错误处理。
- 在 `AppConfig` 中加入配置文件读取、保存和运行时切换。
- 为 `RecognitionService` 增加异步识别、进度提示和取消任务。
- 为各模块补充单元测试和模拟识别器。
