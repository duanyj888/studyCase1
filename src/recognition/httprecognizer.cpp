#include "httprecognizer.h"

HttpRecognizer::HttpRecognizer(const QString &endpoint)
    : m_endpoint(endpoint)
{
    // TODO: 后续可在这里初始化网络超时、请求头、认证 token 等 HTTP 配置。
}

RecognitionResult HttpRecognizer::recognize(const ImageData &imageData)
{
    if (!imageData.isValid()) {
        return RecognitionResult::failure(QStringLiteral("输入图片无效，无法上传到 HTTP 识别服务。"),
                                          backendName());
    }

    // TODO: 后续实现 HTTP 识别流程：
    // 1. 使用 QNetworkAccessManager 构造 multipart/form-data 请求。
    // 2. 将 ImageData::path() 指向的图片文件作为请求体上传。
    // 3. 等待服务返回 JSON，例如 dishName、confidence、candidates。
    // 4. 解析响应并转换为 RecognitionResult。
    // 5. 处理网络超时、服务错误码、JSON 格式错误等失败场景。
    Q_UNUSED(m_endpoint);
    Q_UNUSED(m_networkManager);
    Q_UNUSED(imageData);

    return RecognitionResult::failure(QStringLiteral("HTTP 服务识别尚未实现，当前仅完成框架调用链。"),
                                      backendName());
}

QString HttpRecognizer::backendName() const
{
    return QStringLiteral("HttpRecognizer");
}
