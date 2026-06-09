#ifndef HTTPRECOGNIZER_H
#define HTTPRECOGNIZER_H

#include "recognition/irecognizer.h"

#include <QNetworkAccessManager>
#include <QString>

// HTTP 服务识别器：预留远端识别服务调用流程，不在框架阶段发起真实请求。
class HttpRecognizer : public IRecognizer
{
public:
    explicit HttpRecognizer(const QString &endpoint);

    RecognitionResult recognize(const ImageData &imageData) override;
    QString backendName() const override;

private:
    QString m_endpoint;
    QNetworkAccessManager m_networkManager;
};

#endif // HTTPRECOGNIZER_H
