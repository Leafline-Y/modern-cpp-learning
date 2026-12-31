#include <iostream>
#include <vector>
#include <span>
#include <cstddef>
#include <stdexcept>
#include <limits>
#include <immintrin.h>
#include <algorithm>
#include <chrono>
#include <numeric>

class Tensor
{
private:
    std::size_t m_Rows;
    std::size_t m_Cols;

    std::vector<float> m_Data;

    static std::size_t CheckedSize(
        std::size_t rows,
        std::size_t cols)
    {
        if (rows == 0 || cols == 0)
        {
            throw std::invalid_argument(
                "Invalid tensor shape"
            );
        }

        if (rows >
            std::numeric_limits<std::size_t>::max() / cols)
        {
            throw std::overflow_error(
                "Tensor size overflow"
            );
        }

        return rows * cols;
    }

public:
    Tensor(std::size_t rows, std::size_t cols)
        : m_Rows(rows),
        m_Cols(cols),
        m_Data(CheckedSize(rows, cols))
    {
    }

    std::size_t Rows() const
    {
        // TODO 1：返回行数
        return m_Rows;
    }

    std::size_t Cols() const
    {
        // TODO 2：返回列数
        return m_Cols;
    }

    std::size_t Size() const
    {
        return m_Data.size();
    }

    std::span<float> Data()
    {
        return m_Data;
    }

    std::span<const float> Data() const
    {
        return m_Data;
    }

    float& At(std::size_t row, std::size_t col)
    {
        // TODO 6：检查 row 和 col 是否越界
        if (row >= m_Rows || col >= m_Cols)
        {
            throw std::out_of_range(
                "Tensor index out of range"
            );
        }
        // TODO 7：返回对应元素的引用
        return m_Data.at(row * m_Cols + col);
    }

    const float& At(
        std::size_t row,
        std::size_t col) const
    {
        if (row >= m_Rows || col >= m_Cols)
        {
            throw std::out_of_range(
                "Tensor index out of range"
            );
        }

        return m_Data.at(row * m_Cols + col);
    }

};

class TensorOps
{
private:
    static void CheckSameShape(
        const Tensor& a,
        const Tensor& b)
    {
        if (a.Rows() != b.Rows() ||
            a.Cols() != b.Cols())
        {
            throw std::invalid_argument(
                "Tensor shape mismatch"
            );
        }
    }

public:
    static void AddScalar(
        const Tensor& a,
        const Tensor& b,
        Tensor& result)
    {
        CheckSameShape(a, b);
        CheckSameShape(a, result);

        auto lhs = a.Data();
        auto rhs = b.Data();
        auto dst = result.Data();

        for (std::size_t i = 0; i < lhs.size(); ++i)
        {
            dst[i] = lhs[i] + rhs[i];
        }
    }

    static void AddAVX(
        const Tensor& a,
        const Tensor& b,
        Tensor& result)
    {
        // TODO 1：验证三个 Tensor 的 Shape
        CheckSameShape(a, b);
        CheckSameShape(a, result);
        // TODO 2：获取三个 Tensor 的数据视图
        auto lhs = a.Data();
        auto rhs = b.Data();
        auto dst = result.Data();
        std::size_t i = 0;
        // TODO 3：每次使用 AVX 处理 8 个元素
        for (; lhs.size() - i >= 8; i += 8)
        {
            __m256 va = _mm256_loadu_ps(lhs.data() + i);
            __m256 vb = _mm256_loadu_ps(rhs.data() + i);
            __m256 vc = _mm256_add_ps(va, vb);
            _mm256_storeu_ps(dst.data()+i, vc);
        }
        // TODO 4：处理剩余元素
        for (; i < lhs.size(); i++)
        {
            dst[i] = lhs[i] + rhs[i];
        }
    }

    static void ReLUScalar(
        const Tensor& input,
        Tensor& result)
    {
        CheckSameShape(input, result);

        auto src = input.Data();
        auto dst = result.Data();

        for (std::size_t i = 0; i < src.size(); ++i)
        {
            dst[i] = std::max(0.0f, src[i]);
        }
    }

    static void ReLUAVX(
        const Tensor& input,
        Tensor& result)
    {
        CheckSameShape(input, result);

        auto src = input.Data();
        auto dst = result.Data();

        __m256 zero = _mm256_setzero_ps();

        std::size_t i = 0;

        for (; src.size() - i >= 8; i += 8)
        {
            // TODO 1：加载 8 个 float
            __m256 va = _mm256_loadu_ps(src.data() + i);
            
            // TODO 2：使用 _mm256_max_ps() 计算 ReLU
            va = _mm256_max_ps(va, zero);
            // TODO 3：保存计算结果
            _mm256_storeu_ps(dst.data() + i, va);
        }

        for (; i < src.size(); ++i)
        {
            // TODO 4：处理剩余元素
            dst[i] = std::max(0.0f, src[i]);
        }
    }

    static void AddReLUAVX(
        const Tensor& a,
        const Tensor& b,
        Tensor& result)
    {
        CheckSameShape(a, b);
        CheckSameShape(a, result);

        auto lhs = a.Data();
        auto rhs = b.Data();
        auto dst = result.Data();

        __m256 zero = _mm256_setzero_ps();

        std::size_t i = 0;

        for (; lhs.size() - i >= 8; i += 8)
        {
            // TODO 1：分别加载 a 和 b 中的 8 个元素
            __m256 va = _mm256_loadu_ps(lhs.data() + i);
            __m256 vb = _mm256_loadu_ps(rhs.data() + i);
            // TODO 2：执行向量加法
            __m256 vc = _mm256_add_ps(va, vb);
            // TODO 3：执行 ReLU
            vc = _mm256_max_ps(vc, zero);
            // TODO 4：将最终结果写入 dst
            _mm256_storeu_ps(dst.data() + i,vc);
        }

        for (; i < lhs.size(); ++i)
        {
            // TODO 5：使用标量方式处理剩余元素
            dst[i] = std::max(0.0f, lhs[i] + rhs[i]);
        }
    }

};

template<typename F>
bool BenchmarkVector(
    const char* name,
    F&& workload,
    std::span<const float> result,
    std::span<const float> expected)
{
    constexpr int RepeatCount = 5;

    std::vector<double> times;
    times.reserve(RepeatCount);

    // Warm-up
    workload();

    for (int i = 0; i < RepeatCount; ++i)
    {
        auto start = std::chrono::steady_clock::now();

        workload();

        auto end = std::chrono::steady_clock::now();

        if (!std::equal(
            result.begin(), result.end(),
            expected.begin(), expected.end()))
        {
            std::cerr << "Result mismatch!\n";
            return false;
        }

        double milliseconds =
            std::chrono::duration<double, std::milli>(
                end - start
            ).count();

        times.emplace_back(milliseconds);
    }

    std::sort(times.begin(), times.end());

    double average = std::accumulate(
        times.begin(), times.end(), 0.0
    ) / times.size();

    std::cout << "===== " << name << " =====\n";
    std::cout << "Min: " << times.front() << " ms\n";
    std::cout << "Max: " << times.back() << " ms\n";
    std::cout << "Median: "
        << times[times.size() / 2] << " ms\n";
    std::cout << "Average: " << average << " ms\n";
    std::cout << "Verified: true\n\n";

    return true;
}

int main()
{
    {
        Tensor tensor(2, 3);

        try
        {
            tensor.At(2, 0) = 100;
        }
        catch (const std::out_of_range& e)
        {
            std::cout << e.what() << '\n';
        }

        for (std::size_t row = 0; row < tensor.Rows(); ++row)
        {
            for (std::size_t col = 0; col < tensor.Cols(); ++col)
            {
                tensor.At(row, col) =
                    static_cast<float>(
                        row * tensor.Cols() + col + 1
                        );
            }
        }

        std::cout << "Shape: "
            << tensor.Rows() << " x "
            << tensor.Cols() << '\n';

        std::cout << "Size: "
            << tensor.Size() << '\n';

        for (float value : tensor.Data())
        {
            std::cout << value << ' ';
        }

    }
    std::cout << '\n';
    std::cout << '\n';
    {
        Tensor a(3, 7);
        Tensor b(3, 7);

        Tensor scalar(3, 7);
        Tensor avx(3, 7);

        for (std::size_t i = 0; i < a.Size(); ++i)
        {
            a.Data()[i] = static_cast<float>(i + 1);
            b.Data()[i] = static_cast<float>((i + 1) * 10);
        }

        TensorOps::AddScalar(a, b, scalar);
        TensorOps::AddAVX(a, b, avx);

        bool match = std::equal(
            scalar.Data().begin(),
            scalar.Data().end(),
            avx.Data().begin(),
            avx.Data().end()
        );

        std::cout << std::boolalpha;
        std::cout << "Match: " << match << '\n';

        for (float value : avx.Data())
        {
            std::cout << value << ' ';
        }
    }
    std::cout << '\n';
    std::cout << '\n';
    {
        Tensor input(3, 5);

        Tensor scalar(3, 5);
        Tensor avx(3, 5);

        for (std::size_t i = 0; i < input.Size(); ++i)
        {
            input.Data()[i] =
                static_cast<float>(
                    static_cast<int>(i) - 7
                    );
        }

        TensorOps::ReLUScalar(input, scalar);
        TensorOps::ReLUAVX(input, avx);

        bool match = std::equal(
            scalar.Data().begin(),
            scalar.Data().end(),
            avx.Data().begin(),
            avx.Data().end()
        );

        std::cout << "\nReLU Match: "
            << std::boolalpha << match << '\n';

        for (float value : avx.Data())
        {
            std::cout << value << ' ';
        }
    }
    std::cout << '\n';
    std::cout << '\n';
    {
        Tensor a(3, 7);
        Tensor b(3, 7);

        Tensor temp(3, 7);
        Tensor unfused(3, 7);
        Tensor fused(3, 7);

        for (std::size_t i = 0; i < a.Size(); ++i)
        {
            a.Data()[i] =
                static_cast<float>(
                    static_cast<int>(i) - 10
                    );

            b.Data()[i] = 3.0f;
        }

        // 未融合版本
        TensorOps::AddAVX(a, b, temp);
        TensorOps::ReLUAVX(temp, unfused);

        // 融合版本
        TensorOps::AddReLUAVX(a, b, fused);

        bool match = std::equal(
            unfused.Data().begin(),
            unfused.Data().end(),
            fused.Data().begin(),
            fused.Data().end()
        );

        std::cout << "Fusion Match: "
            << std::boolalpha << match << '\n';

        for (float value : fused.Data())
        {
            std::cout << value << ' ';
        }

        std::cout << '\n';
    }
    std::cout << '\n';
    std::cout << '\n';
    {
        constexpr std::size_t Rows = 4096;
        constexpr std::size_t Cols = 2048;

        Tensor a(Rows, Cols);
        Tensor b(Rows, Cols);

        Tensor temp(Rows, Cols);
        Tensor result(Rows, Cols);
        Tensor expected(Rows, Cols);

        for (std::size_t i = 0; i < a.Size(); ++i)
        {
            a.Data()[i] = static_cast<float>(
                static_cast<int>(i % 100) - 50
                );

            b.Data()[i] = 10.0f;

            expected.Data()[i] = std::max(
                0.0f,
                a.Data()[i] + b.Data()[i]
            );
        }

        if (!BenchmarkVector("Unfused AVX", [&] {
            TensorOps::AddAVX(a, b, temp);
            TensorOps::ReLUAVX(temp, result);
            }, result.Data(), expected.Data()))
        {
            return 1;
        }

        if (!BenchmarkVector("Fused AVX", [&] {
            TensorOps::AddReLUAVX(a, b, result);
            }, result.Data(), expected.Data()))
        {
            return 1;
        }
    }
    return 0;
}