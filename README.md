# Modern C++ Learning

面向 C++ 系统开发与 AI Infrastructure 的个人学习记录。从资源管理、泛型编程和 STL，到并发、协程、低拷贝处理、多态内存资源（PMR），再到文件 I/O、二进制数据持久化与高性能张量运算。

本仓库记录截至 Lesson 34 的课程练习和综合实战，共 77 份独立的 C++ 源文件。代码包含学习过程中编写的练习以及 AI 辅助学习的实现，旨在记录学习和实践，而非生产级推理引擎。

## Repository structure

- [`lessons/`](lessons/) — 63 份按原课程目录整理的练习代码。
- [`projects/`](projects/) — 14 份结合课程知识的综合实战与专题练习。

## Learning topics

- C++ 基础、值类别、移动语义、智能指针与资源生命周期
- 函数模板、类模板、模板特化、类型萃取、SFINAE 与 Concepts
- 完美转发、可变参数模板、STL 容器与内存管理
- 对齐分配、内存池、请求管理与任务调度
- 线程、互斥锁、条件变量、`future`、线程池与原子操作
- False sharing、无锁编程基础与 C++20 `jthread`
- 低拷贝批处理、协程、类型安全配置与 `std::pmr`
- 文件系统、二进制序列化与反序列化、流状态处理、批量 I/O 性能测试与推理 Trace 文件格式
- CPU 缓存局部性、AoS/SoA、分支优化、循环展开、SIMD（SSE/AVX）与算子融合

## Selected projects

| Project | Focus |
| --- | --- |
| [Inference Request Batch Manager](projects/InferenceRequestBatchManager/) | `vector`、移动语义、容量及扩容 |
| [Lesson 19 — STL Practice](projects/Lesson19_Final_Project/) | 学生索引、排名与请求缓存 |
| [Lesson 23 — Memory Pool](projects/Lesson23_MemoryPool/) | 内存池与资源管理 |
| [Lesson 24 — Request Manager](projects/Lesson24_RequestManager/) | 推理请求管理 |
| [Lesson 25 — Task Scheduler](projects/Lesson25_TaskScheduler/) | 并发任务调度 |
| [Lesson 26 — Generic Thread Pool](projects/Lesson26_2/) | 泛型任务、`future` 与异步结果 |
| [Lesson 27 — Token Counter](projects/Lesson27_5/) | 多线程 Token 计数 |
| [Lesson 28 — C++20 Thread Pool](projects/Lesson28_TreadPool/) | `jthread`、`stop_token` 与线程池 |
| [Lesson 29 — Low-Copy Batch Processor](projects/Lesson29_LowCopyInferenceBatchProcessor/) | 低拷贝推理请求批处理 |
| [Lesson 30 — Coroutines](projects/Lesson30_1/) | 协程、生成器与协作式调度 |
| [Lesson 31 — Inference Configuration](projects/Lesson31_2/) | `any`、`optional`、`variant` 与类型安全配置 |
| [Lesson 32 — PMR Inference Batch](projects/Lesson32_Final/) | Arena 分配、PMR 容器及批次重置 |
| [Lesson 33 — AI Inference Trace Reader & Writer](projects/Lesson33_AIInferenceTraceReader%26Writer/) | 二进制 Trace 格式、大小端编码、文件读写及数据校验 |
| [Lesson 34 — High-Performance Tensor Operations](projects/Lesson34_HighPerformanceTensorOperations/) | 张量封装、AVX 向量化、Add/ReLU 算子融合与性能测试 |

## Build and run

原始学习环境为 Windows + Visual Studio，主要使用 C++20。每份 `.cpp` 文件是独立示例，包含自己的 `main()`，请分别编译运行，不要将整个仓库的源文件一起链接。

例如，使用支持 C++20 的 GCC：

```bash
g++ -std=c++20 -pthread projects/Lesson32_Final/Main.cpp -o inference_batch
./inference_batch
```

在 Visual Studio 中，可以创建空的 C++ 控制台项目，添加所需示例的 `.cpp` 文件，并将 C++ 语言标准设置为 C++20。个别历史示例可能需要根据编译器、平台或语言标准调整。

Lesson 34 的 SIMD 示例需要支持 AVX 的 x86/x64 处理器和操作系统环境。使用 GCC/Clang 时可添加 `-mavx`，使用 MSVC 时可设置 `/arch:AVX`；性能测试建议使用 Release 优化构建。示例未实现不支持 AVX 时的自动回退。

## Status

这是持续更新的学习档案，保留课程中的原始实现与目录命名。历史练习尚未逐一进行跨平台编译和完整测试。
