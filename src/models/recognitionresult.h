#ifndef RECOGNITIONRESULT_H
#define RECOGNITIONRESULT_H

#include <QList>
#include <QString>

// 单个候选菜品：用于展示 Top-K 识别结果。
struct DishCandidate
{
    QString name;
    double confidence = 0.0;
};

// 识别结果：统一承载成功结果和失败信息，避免 UI 依赖具体后端实现。
struct RecognitionResult
{
    bool isSuccess = false;
    QString dishName;
    double confidence = 0.0;
    QList<DishCandidate> candidates;
    QString errorMessage;
    QString backendName;

    static RecognitionResult success(const QString &dishName,
                                     double confidence,
                                     const QList<DishCandidate> &candidates,
                                     const QString &backendName);

    static RecognitionResult failure(const QString &errorMessage,
                                     const QString &backendName);
};

#endif // RECOGNITIONRESULT_H
