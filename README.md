# mini-infer

最小 C++ 推理服务：自写内存池 + 线程池 + 批处理调度 + 极简 HTTP + 性能基准。

## Environment
- WSL2 Ubuntu 22.04, g++ / CMake / Ninja / Git
- ONNX Runtime C++ API 1.32.0
- ONNX_RUNTIME_ROOT=$HOME/opt/onnxruntime

## Build
```bash
cmake -B build -G Ninja -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build
./build/mini_infer
```

## Plan (8 weeks)
- W1 内存池 · W2 线程池与构建 · W3 TCP/粘包 · W4 HTTP + 推理
- W5 批处理与压测 · W6 优化与开源 · W7–W8 论文复现与套磁

## Main references
csapp_lab (malloc / cache / proxy), 30dayMakeCppServer, abseil-cpp, folly, STL

## Benchmark
| Scenario | Baseline | Optimized | Note |
|---|---|---|---|
| (D6 fill) | | | |
```

