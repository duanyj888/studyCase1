#include "appconfig.h"

AppConfig::AppConfig()
    : m_recognitionMode(RecognitionMode::HttpService),
      m_localModelPath(QStringLiteral("models/dish_classifier.onnx")),
      m_httpEndpoint(QStringLiteral("http://127.0.0.1:8000/recognize"))
{
    // 默认使用 HTTP 服务模式，便于演示“客户端上传图片到识别服务”的典型流程。
}

RecognitionMode AppConfig::recognitionMode() const
{
    return m_recognitionMode;
}

void AppConfig::setRecognitionMode(RecognitionMode mode)
{
    m_recognitionMode = mode;
}

QString AppConfig::localModelPath() const
{
    return m_localModelPath;
}

void AppConfig::setLocalModelPath(const QString &path)
{
    m_localModelPath = path;
}

QString AppConfig::httpEndpoint() const
{
    return m_httpEndpoint;
}

void AppConfig::setHttpEndpoint(const QString &endpoint)
{
    m_httpEndpoint = endpoint;
}

QString AppConfig::recognitionModeName() const
{
    switch (m_recognitionMode) {
    case RecognitionMode::LocalModel:
        return QStringLiteral("本地模型模式");
    case RecognitionMode::HttpService:
        return QStringLiteral("HTTP 服务模式");
    }

    return QStringLiteral("未知模式");
}
