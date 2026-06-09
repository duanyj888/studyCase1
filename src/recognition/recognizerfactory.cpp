#include "recognizerfactory.h"

#include "recognition/httprecognizer.h"
#include "recognition/localmodelrecognizer.h"

std::unique_ptr<IRecognizer> RecognizerFactory::create(const AppConfig &config)
{
    switch (config.recognitionMode()) {
    case RecognitionMode::LocalModel:
        return std::make_unique<LocalModelRecognizer>(config.localModelPath());
    case RecognitionMode::HttpService:
        return std::make_unique<HttpRecognizer>(config.httpEndpoint());
    }

    return nullptr;
}
