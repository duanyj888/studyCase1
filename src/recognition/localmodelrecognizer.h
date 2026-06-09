#ifndef LOCALMODELRECOGNIZER_H
#define LOCALMODELRECOGNIZER_H

#include "recognition/irecognizer.h"

#include <QString>

// 本地模型识别器：预留本地推理流程，不在框架阶段实现具体算法。
class LocalModelRecognizer : public IRecognizer
{
public:
    explicit LocalModelRecognizer(const QString &modelPath);

    RecognitionResult recognize(const ImageData &imageData) override;
    QString backendName() const override;

private:
    QString m_modelPath;
};

#endif // LOCALMODELRECOGNIZER_H
