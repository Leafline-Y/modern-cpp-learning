#include<iostream>
#include<immintrin.h>
#include<span>
#include<vector>
#include <chrono>
#include <algorithm>
#include <numeric>

void AddScalar(
	std::span<const float> a,
	std::span<const float> b,
	std::span<float> result)
{
	for (std::size_t i = 0; i < a.size(); ++i)
	{
		result[i] = a[i] + b[i];
	}
}

void AddSSE(
	std::span<const float> a,
	std::span<const float> b,
	std::span<float> result)
{
	std::size_t i = 0;
	for (; a.size() - i >= 4; i += 4)
	{
		__m128 va = _mm_loadu_ps(a.data()+i);
		__m128 vb = _mm_loadu_ps(b.data() + i);
		__m128 vc = _mm_add_ps(va, vb);

		_mm_storeu_ps(result.data()+i, vc);
	}
	for (; i < a.size(); ++i)
	{
		result[i] = a[i] + b[i];
	}
}

void AddAVX(
	std::span<const float> a,
	std::span<const float> b,
	std::span<float> result)
{
	std::size_t i = 0;

	for (; a.size() - i >= 8; i += 8)
	{
		__m256 va = _mm256_loadu_ps(a.data() + i);
		__m256 vb = _mm256_loadu_ps(b.data() + i);
		__m256 vc = _mm256_add_ps(va, vb);

		_mm256_storeu_ps(result.data() + i, vc);
	}

	for (; i < a.size(); ++i)
	{
		result[i] = a[i] + b[i];
	}
}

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

		// 正确性验证（不计入运算耗时）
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
		float a[4] = { 1,2,3,4 };
		float b[4] = { 10,20,30,40 };
		float c[4]{};

		__m128 va = _mm_loadu_ps(a);
		__m128 vb = _mm_loadu_ps(b);
		__m128 vc = _mm_add_ps(va, vb);

		_mm_storeu_ps(c, vc);

		for (float value : c)
		{
			std::cout << value << ' ';
		}
	}
	std::cout << '\n';
	std::cout << '\n';
	{
		std::vector<float> a{
	 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11
		};

		std::vector<float> b{
			10, 20, 30, 40, 50, 60,
			70, 80, 90, 100, 110
		};

		std::vector<float> scalar(a.size());
		std::vector<float> simd(a.size());

		AddScalar(a, b, scalar);
		AddSSE(a, b, simd);

		std::cout << std::boolalpha;
		std::cout << "Match: " << (scalar == simd) << '\n';

		for (float value : simd)
		{
			std::cout << value << ' ';
		}
	}
	std::cout << '\n';
	std::cout << '\n';
	{
		constexpr std::size_t Count = 19;

		std::vector<float> a(Count);
		std::vector<float> b(Count);

		for (std::size_t i = 0; i < Count; ++i)
		{
			a[i] = static_cast<float>(i + 1);
			b[i] = static_cast<float>((i + 1) * 10);
		}

		std::vector<float> scalar(Count);
		std::vector<float> sse(Count);
		std::vector<float> avx(Count);

		AddScalar(a, b, scalar);
		AddSSE(a, b, sse);
		AddAVX(a, b, avx);

		std::cout << std::boolalpha;

		std::cout << "SSE Match: "
			<< (scalar == sse) << '\n';

		std::cout << "AVX Match: "
			<< (scalar == avx) << '\n';

		for (float value : avx)
		{
			std::cout << value << ' ';
		}
	}
	std::cout << '\n';
	std::cout << '\n';
	{
		constexpr std::size_t Count = 10000003;

		std::vector<float> a(Count);
		std::vector<float> b(Count);
		std::vector<float> result(Count);
		std::vector<float> expected(Count);

		for (std::size_t i = 0; i < Count; ++i)
		{
			float value = static_cast<float>(i % 100);

			a[i] = value;
			b[i] = value * 2;
			expected[i] = value * 3;
		}

		if (!BenchmarkVector("Scalar", [&] {
			AddScalar(a, b, result);
			}, result, expected))
		{
			return 1;
		}

		if (!BenchmarkVector("SSE", [&] {
			AddSSE(a, b, result);
			}, result, expected))
		{
			return 1;
		}

		if (!BenchmarkVector("AVX", [&] {
			AddAVX(a, b, result);
			}, result, expected))
		{
			return 1;
		}
	}
	return 0;
}