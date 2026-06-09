#ifndef IRECOGNIZER_H
#define IRECOGNIZER_H

#include "models/imagedata.h"
#include "models/recognitionresult.h"

#include <QString>

// 识别器统一接口：UI 和服务层只依赖该接口，不依赖具体算法或网络实现。
class IRecognizer
{
public:
    virtual ~IRecognizer() = default;

    // 执行识别。具体后端负责把 ImageData 转换为模型输入或 HTTP 请求。
    virtual RecognitionResult recognize(const ImageData &imageData) = 0;

    // 返回后端名称，便于日志、调试和 UI 展示。
    virtual QString backendName() const = 0;
};

#endif // IRECOGNIZER_H
