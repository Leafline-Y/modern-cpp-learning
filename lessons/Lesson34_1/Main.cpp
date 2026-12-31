#include<iostream>
#include<vector>
#include<chrono>
#include<algorithm>
#include<numeric>
#include<cstdint>
#include<span>
#include <random>

constexpr std::size_t DataCount = 10000000;
constexpr int RepeatCount = 5;
constexpr std::size_t MatrixSize = 4096;
constexpr std::size_t RequestCount = 4000000;

class RequestMetricsAoS
{
public:
	std::uint32_t requestId;
	std::uint32_t tokenCount;
	std::uint32_t latency;
	std::uint32_t status;
};

class RequestMetricSoA
{
public:
	std::vector<std::uint32_t> requestIds;
	std::vector<std::uint32_t> tokenCounts;
	std::vector<std::uint32_t> latencies;
	std::vector<std::uint32_t> statuses;
	explicit RequestMetricSoA(std::size_t count)
		:requestIds(count),tokenCounts(count)
		,latencies(count),statuses(count)
	{ }
};

std::uint64_t SumAoS(
	std::span<const RequestMetricsAoS> requests
)
{
	std::uint64_t sum = 0;
	for (const auto& p : requests) sum += p.tokenCount;
	return sum;
}

std::uint64_t SumSoA(
	const RequestMetricSoA& request
)
{
	std::uint64_t sum = 0;
	for (const auto& p : request.tokenCounts)sum += p;
	return sum;
}

std::uint64_t SumByRow(
	std::span<const std::uint32_t>data
) {
	std::uint64_t sum = 0;

	for (std::size_t row = 0; row < MatrixSize; ++row)
	{
		for (std::size_t col = 0; col < MatrixSize; ++col)
		{
			sum += data[row * MatrixSize + col];
		}
	}
	return sum;
}

std::uint64_t SumByColumn(
	std::span<const std::uint32_t>data
) {
	std::uint64_t sum = 0;

	for (std::size_t col = 0; col< MatrixSize; ++col)
	{
		for (std::size_t row = 0; row < MatrixSize; ++row)
		{
			sum += data[row * MatrixSize + col];
		}
	}
	return sum;
}

std::uint64_t CalculateSum(
	std::span<const std::uint32_t>data
) {
	std::uint64_t sum = 0;
	for (const auto& p : data)
	{
		sum += p;
	}
	return sum;
}

std::uint64_t SumBranch(
	std::span<const std::uint32_t>data
) {
	std::uint64_t sum = 0;
	for (const auto& p : data)
	{
		if (p >= 50)
			sum += p;
	}
	return sum;
}

std::uint64_t SumBranchless(
	std::span<const std::uint32_t>data
) {
	std::uint64_t sum = 0;
	for (const auto& p : data)
	{
		sum += p*(p>=50);
	}
	return sum;
}

std::uint64_t SumUnrolled(
	std::span<const std::uint32_t>data
) {
	std::uint64_t sum0= 0;
	std::uint64_t sum1 = 0;
	std::uint64_t sum2 = 0;
	std::uint64_t sum3 = 0;

	std::size_t i = 0;

	for (; i + 3 < data.size(); i += 4)
	{
		sum0 += data[i];
		sum1 += data[i + 1];
		sum2 += data[i + 2];
		sum3 += data[i + 3];
	}
	for(;i<data.size();++i)
	{
		sum3 += data[i];
	}
	return sum0 + sum1 + sum2 + sum3;
}

template<typename F>
void Benchmark(const char* name, F&& workload)
{
	std::uint64_t checksum = workload();
	std::vector<double> times;
	times.reserve(RepeatCount);
	for (int i = 0; i < RepeatCount; ++i)
	{
		auto start = std::chrono::steady_clock::now();
		auto result = workload();
		auto end = std::chrono::steady_clock::now();
		if (result != checksum)
		{
			std::cerr << "Incorrect result!\n";
			return;
		}
		double milliseconds =
			std::chrono::duration<double, std::milli>
			(end - start).count();
		times.emplace_back(milliseconds);
	}
	std::sort(times.begin(), times.end());
	double mindata = times[0];
	double maxdata = times.back();
	double middata = 0;
	if (times.size() % 2 == 0)
	{
		middata = (times[times.size() / 2 - 1] +
			times[times.size() / 2]) / 2;
	}
	else middata = times[times.size() / 2];
	double total = std::accumulate(
		times.begin(),
		times.end(),
		0.0
	);
	double average = total / times.size();
	std::cout << "===== " << name << " =====\n";
	std::cout << "Max: " << maxdata << " ms\n";
	std::cout << "Min: " << mindata << " ms\n";
	std::cout << "Median: " << middata << " ms\n";
	std::cout << "Average: " << average << " ms\n";
	std::cout << "Checksum: " << checksum << '\n';
}

int main()
{
	{
		std::vector<std::uint32_t> data(DataCount);
		for (std::size_t i = 0; i < data.size(); ++i)
		{
			data[i] = static_cast<std::uint32_t>(i % 1000);
		}
		Benchmark("Calculate", [&]()
			{
				return CalculateSum(data);
			});
	}
	std::cout << '\n';
	{
		std::vector<std::uint32_t> data(
			MatrixSize * MatrixSize
		);
		for (std::size_t i = 0; i < data.size(); ++i)
		{
			data[i] = static_cast<std::uint32_t>(i % 100);
		}
		Benchmark("Row Major", [&] {
			return SumByRow(data);
			});
		Benchmark("Column Major", [&] {
			return SumByColumn(data);
			});

	}
	std::cout << '\n';
	{
		std::vector<RequestMetricsAoS> aos(RequestCount);
		RequestMetricSoA soa(RequestCount);

		for (std::size_t i = 0; i < RequestCount; ++i)
		{
			auto id = static_cast<std::uint32_t>(i);
			auto tokens = static_cast<std::uint32_t>(i % 1000);
			auto latency = static_cast<std::uint32_t>(i % 500);
			auto status = static_cast<std::uint32_t>(i % 2);
			aos[i] = { id,tokens,latency,status };
			soa.requestIds[i] = id;
			soa.tokenCounts[i] = tokens;
			soa.latencies[i] = latency;
			soa.statuses[i] = status;
		}
		constexpr std::uint64_t Expected = 1998000000ULL;

		if (SumAoS(aos) != Expected ||
			SumSoA(soa) != Expected)
		{
			std::cerr << "Checksum mismatch!\n";
			return 1;
		}

		Benchmark("AOS", [&] {
			return SumAoS(aos);
			});
		Benchmark("SOA", [&] {
			return SumSoA(soa);
			});
	}
	std::cout << '\n';
	{
		std::vector<std::uint32_t>sorted(DataCount);
		for (std::size_t i = 0; i < sorted.size(); ++i)
		{
			sorted[i] = static_cast<std::uint32_t>(i % 100);
		}
		std::sort(sorted.begin(), sorted.end());
		auto shuffled = sorted;
		std::mt19937 rng(42);
		std::shuffle(shuffled.begin(), shuffled.end(),rng);
		constexpr std::uint64_t Expected = 372500000ULL;

		if (SumBranch(sorted) != Expected ||
			SumBranch(shuffled) != Expected ||
			SumBranchless(sorted) != Expected ||
			SumBranchless(shuffled) != Expected)
		{
			std::cerr << "Checksum mismatch!\n";
			return 1;
		}
		Benchmark("Branch Sorted",[&] {
			return SumBranch(sorted);
			});
		Benchmark("Branch Shuffled", [&] {
			return SumBranch(shuffled);
			});
		Benchmark("Branchless Sorted", [&] {
			return SumBranchless(sorted);
			});
		Benchmark("Branchless Shuffled", [&] {
			return SumBranchless(shuffled);
			});
	}
	std::cout << '\n';
	{
		std::vector<std::uint32_t>data(DataCount + 3);
		for (std::size_t i = 0; i < data.size(); ++i)
		{
			data[i] = static_cast<std::uint32_t>(i % 1000);
		}
		
		constexpr std::uint64_t Expected = 4995000003ULL;

		if (CalculateSum(data) != Expected ||
			SumUnrolled(data) != Expected)
		{
			std::cerr << "Checksum mismatch!\n";
			return 1;
		}

		Benchmark("Normal Sum", [&] {
			return CalculateSum(data);
			});
		Benchmark("Unrolled Sum", [&] {
			return SumUnrolled(data);
			});
	}
	return 0;
}