#ifndef RECOGNIZERFACTORY_H
#define RECOGNIZERFACTORY_H

#include "config/appconfig.h"
#include "recognition/irecognizer.h"

#include <memory>

// 识别器工厂：根据 AppConfig 创建具体后端，隔离对象创建逻辑。
class RecognizerFactory
{
public:
    static std::unique_ptr<IRecognizer> create(const AppConfig &config);
};

#endif // RECOGNIZERFACTORY_H
