#ifndef APPCONTROLLER_H
#define APPCONTROLLER_H

#include "app/recognitionservice.h"
#include "config/appconfig.h"
#include "models/recognitionresult.h"

#include <QString>

// 应用控制器：连接 UI 层和业务服务层，集中处理界面触发的业务动作。
class AppController
{
public:
    AppController();

    // UI 传入图片路径后，控制器负责构造 ImageData 并调用 RecognitionService。
    RecognitionResult recognizeImage(const QString &imagePath);

    AppConfig &config();
    const AppConfig &config() const;

    void setRecognitionMode(RecognitionMode mode);

private:
    AppConfig m_config;
    RecognitionService m_recognitionService;
};

#endif // APPCONTROLLER_H
