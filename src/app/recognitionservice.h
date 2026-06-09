#ifndef RECOGNITIONSERVICE_H
#define RECOGNITIONSERVICE_H

#include "config/appconfig.h"
#include "models/imagedata.h"
#include "models/recognitionresult.h"

// 识别服务：业务层统一入口，负责根据配置选择后端并调用识别器。
class RecognitionService
{
public:
    explicit RecognitionService(AppConfig &config);

    // 对外暴露统一识别接口。调用者不需要知道当前是本地模型还是 HTTP 服务。
    RecognitionResult recognize(const ImageData &imageData);

private:
    AppConfig &m_config;
};

#endif // RECOGNITIONSERVICE_H
