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
## Note
**Day2:**
```
1.移动构造:转移资源所有权。移动构造时，新对象接管源对象内部保存的指针，同时把源对象置为安全的空状态.
2.深拷贝:解决浅拷贝的问题，当拷贝构造的时候重新申请一块空间把要复制内容拷贝一份，但是要求的空间会更高。
3.浅拷贝：问题在于出现重复释放，两个值的内存都在同一块内存空间，释放操作时，删除了其中一块的值，当前该空间已经为空，下一次时，内存已经被释放，但b仍然保存着原来的地址，形成悬空指针；再次释放同一个地址是错误的
```

