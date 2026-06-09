#include "localmodelrecognizer.h"

LocalModelRecognizer::LocalModelRecognizer(const QString &modelPath)
    : m_modelPath(modelPath)
{
    // TODO: 后续在这里加载本地模型，例如 ONNX、TensorRT engine 或自定义模型文件。
}

RecognitionResult LocalModelRecognizer::recognize(const ImageData &imageData)
{
    if (!imageData.isValid()) {
        return RecognitionResult::failure(QStringLiteral("输入图片无效，无法执行本地模型识别。"),
                                          backendName());
    }

    // TODO: 后续实现本地识别流程：
    // 1. 从 ImageData::image() 获取 QImage。
    // 2. 转换为模型需要的张量格式。
    // 3. 执行推理并获得分类概率。
    // 4. 将最高分菜品和候选列表转换为 RecognitionResult。
    Q_UNUSED(m_modelPath);
    Q_UNUSED(imageData);

    return RecognitionResult::failure(QStringLiteral("本地模型识别尚未实现，当前仅完成框架调用链。"),
                                      backendName());
}

QString LocalModelRecognizer::backendName() const
{
    return QStringLiteral("LocalModelRecognizer");
}
