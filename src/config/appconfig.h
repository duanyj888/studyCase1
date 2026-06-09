#ifndef APPCONFIG_H
#define APPCONFIG_H

#include <QString>

// 识别模式枚举：用于决定 RecognitionService 创建哪一种后端适配器。
enum class RecognitionMode
{
    LocalModel = 0,  // 本地模型模式：后续可接入 OpenCV、ONNX Runtime、TensorRT 等。
    HttpService = 1  // HTTP 服务模式：后续可把图片上传到远端识别服务。
};

// 应用配置类：集中保存识别模式、模型路径、服务地址等可配置项。
class AppConfig
{
public:
    AppConfig();

    RecognitionMode recognitionMode() const;
    void setRecognitionMode(RecognitionMode mode);

    QString localModelPath() const;
    void setLocalModelPath(const QString &path);

    QString httpEndpoint() const;
    void setHttpEndpoint(const QString &endpoint);

    QString recognitionModeName() const;

private:
    RecognitionMode m_recognitionMode;
    QString m_localModelPath;
    QString m_httpEndpoint;
};

#endif // APPCONFIG_H
