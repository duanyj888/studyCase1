#include "appcontroller.h"

#include "models/imagedata.h"

AppController::AppController()
    : m_config(),
      m_recognitionService(m_config)
{
}

RecognitionResult AppController::recognizeImage(const QString &imagePath)
{
    // 控制器是 UI 到业务层的边界：这里把路径输入转换为 ImageData。
    ImageData imageData(imagePath);
    if (!imageData.load()) {
        return RecognitionResult::failure(imageData.lastError(), QStringLiteral("AppController"));
    }

    return m_recognitionService.recognize(imageData);
}

AppConfig &AppController::config()
{
    return m_config;
}

const AppConfig &AppController::config() const
{
    return m_config;
}

void AppController::setRecognitionMode(RecognitionMode mode)
{
    m_config.setRecognitionMode(mode);
}
