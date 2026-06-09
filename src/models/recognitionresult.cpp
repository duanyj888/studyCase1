#include "recognitionresult.h"

RecognitionResult RecognitionResult::success(const QString &dishName,
                                             double confidence,
                                             const QList<DishCandidate> &candidates,
                                             const QString &backendName)
{
    RecognitionResult result;
    result.isSuccess = true;
    result.dishName = dishName;
    result.confidence = confidence;
    result.candidates = candidates;
    result.backendName = backendName;
    return result;
}

RecognitionResult RecognitionResult::failure(const QString &errorMessage,
                                             const QString &backendName)
{
    RecognitionResult result;
    result.isSuccess = false;
    result.errorMessage = errorMessage;
    result.backendName = backendName;
    return result;
}
