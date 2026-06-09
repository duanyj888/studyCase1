#include "recognitionservice.h"

#include "recognition/recognizerfactory.h"

RecognitionService::RecognitionService(AppConfig &config)
    : m_config(config)
{
}

RecognitionResult RecognitionService::recognize(const ImageData &imageData)
{
    if (!imageData.isValid()) {
        return RecognitionResult::failure(QStringLiteral("图片数据无效，识别服务无法继续。"),
                                          QStringLiteral("RecognitionService"));
    }

    // 工厂根据当前配置创建具体识别器。服务层只依赖 IRecognizer 统一接口。
    const std::unique_ptr<IRecognizer> recognizer = RecognizerFactory::create(m_config);
    if (!recognizer) {
        return RecognitionResult::failure(QStringLiteral("无法创建识别器，请检查识别模式配置。"),
                                          QStringLiteral("RecognitionService"));
    }

    return recognizer->recognize(imageData);
}
