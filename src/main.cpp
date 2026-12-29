#include <onnxruntime_cxx_api.h>
#include <iostream>

int main() {
    Ort::Env env(ORT_LOGGING_LEVEL_WARNING, "mini-infer");

    std::cout << "mini-infer initialized" << std::endl;
    std::cout << "ONNX Runtime version: " << Ort::GetVersionString() << std::endl;

    return 0;
}
