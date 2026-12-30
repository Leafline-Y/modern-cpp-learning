#include <array>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace fs = std::filesystem;

static_assert(CHAR_BIT == 8, "This format requires 8-bit bytes.");

constexpr std::size_t MaxIdLength = 1024;
constexpr std::size_t MaxTokens = 1000000;
constexpr std::size_t MaxTotalTokens = 4000000;
constexpr std::uint32_t MaxRequests = 10000;

constexpr std::array<char, 4> TraceMagic{ 'I', 'T', 'R', 'C' };
constexpr std::uint32_t TraceVersion = 1;

// 1. InferenceRequest: owns the request ID and token data.
class InferenceRequest
{
private:
    std::string m_Id;
    std::vector<std::uint32_t> m_Tokens;

public:
    InferenceRequest(
        std::string id,
        std::vector<std::uint32_t> tokens)
        : m_Id(std::move(id)),
        m_Tokens(std::move(tokens))
    {
    }

    const std::string& GetId() const
    {
        return m_Id;
    }

    const std::vector<std::uint32_t>& GetTokens() const
    {
        return m_Tokens;
    }
};

// 2. Write a uint32_t in little-endian byte order.
bool WriteU32(std::ostream& out, std::uint32_t value)
{
    std::array<unsigned char, 4> bytes{
        static_cast<unsigned char>(value & 0xFFu),
        static_cast<unsigned char>((value >> 8) & 0xFFu),
        static_cast<unsigned char>((value >> 16) & 0xFFu),
        static_cast<unsigned char>((value >> 24) & 0xFFu)
    };

    out.write(
        reinterpret_cast<const char*>(bytes.data()),
        static_cast<std::streamsize>(bytes.size())
    );

    return static_cast<bool>(out);
}

// 3. Read a little-endian uint32_t.
bool ReadU32(std::istream& in, std::uint32_t& value)
{
    std::array<unsigned char, 4> bytes{};

    in.read(
        reinterpret_cast<char*>(bytes.data()),
        static_cast<std::streamsize>(bytes.size())
    );

    if (!in)
    {
        return false;
    }

    value =
        static_cast<std::uint32_t>(bytes[0]) |
        (static_cast<std::uint32_t>(bytes[1]) << 8) |
        (static_cast<std::uint32_t>(bytes[2]) << 16) |
        (static_cast<std::uint32_t>(bytes[3]) << 24);

    return true;
}

bool IsValidRequest(const InferenceRequest& request)
{
    const auto& id = request.GetId();
    const auto& tokens = request.GetTokens();

    return !id.empty() &&
        id.size() <= MaxIdLength &&
        tokens.size() <= MaxTokens;
}

// 4. Serialize a single request.
bool SerializeRequest(
    std::ostream& out,
    const InferenceRequest& request)
{
    if (!IsValidRequest(request))
    {
        return false;
    }

    const auto& id = request.GetId();
    const auto& tokens = request.GetTokens();

    if (!WriteU32(out, static_cast<std::uint32_t>(id.size())))
    {
        return false;
    }

    out.write(id.data(), static_cast<std::streamsize>(id.size()));

    if (!out)
    {
        return false;
    }

    if (!WriteU32(out, static_cast<std::uint32_t>(tokens.size())))
    {
        return false;
    }

    for (std::uint32_t token : tokens)
    {
        if (!WriteU32(out, token))
        {
            return false;
        }
    }

    return true;
}

// 5. Deserialize a single request.
// The optional budget also limits cumulative token allocation.
std::optional<InferenceRequest> DeserializeRequest(
    std::istream& in,
    std::size_t tokenBudget = MaxTokens)
{
    std::uint32_t idLength = 0;

    if (!ReadU32(in, idLength) ||
        idLength == 0 ||
        idLength > MaxIdLength)
    {
        return std::nullopt;
    }

    std::string id(idLength, '\0');

    in.read(id.data(), static_cast<std::streamsize>(idLength));

    if (!in)
    {
        return std::nullopt;
    }

    std::uint32_t tokenCount = 0;

    if (!ReadU32(in, tokenCount) ||
        tokenCount > MaxTokens ||
        tokenCount > tokenBudget)
    {
        return std::nullopt;
    }

    std::vector<std::uint32_t> tokens(tokenCount);

    for (auto& token : tokens)
    {
        if (!ReadU32(in, token))
        {
            return std::nullopt;
        }
    }

    return InferenceRequest(std::move(id), std::move(tokens));
}

// Header: 4-byte magic, 4-byte version, 4-byte request count.
bool WriteTraceHeader(
    std::ostream& out,
    std::uint32_t requestCount)
{
    if (requestCount > MaxRequests)
    {
        return false;
    }

    out.write(
        TraceMagic.data(),
        static_cast<std::streamsize>(TraceMagic.size())
    );

    if (!out || !WriteU32(out, TraceVersion))
    {
        return false;
    }

    return WriteU32(out, requestCount);
}

// An engaged optional containing zero is a valid empty trace.
std::optional<std::uint32_t> ReadTraceHeader(std::istream& in)
{
    std::array<char, 4> magic{};

    in.read(magic.data(), static_cast<std::streamsize>(magic.size()));

    if (!in || magic != TraceMagic)
    {
        return std::nullopt;
    }

    std::uint32_t version = 0;

    if (!ReadU32(in, version) || version != TraceVersion)
    {
        return std::nullopt;
    }

    std::uint32_t requestCount = 0;

    if (!ReadU32(in, requestCount) || requestCount > MaxRequests)
    {
        return std::nullopt;
    }

    return requestCount;
}

// Write one complete trace. Validate all records before writing.
bool WriteTrace(
    std::ostream& out,
    const std::vector<InferenceRequest>& requests)
{
    if (requests.size() > MaxRequests)
    {
        return false;
    }

    std::size_t remaining = MaxTotalTokens;

    for (const auto& request : requests)
    {
        if (!IsValidRequest(request) ||
            request.GetTokens().size() > remaining)
        {
            return false;
        }

        remaining -= request.GetTokens().size();
    }

    if (!WriteTraceHeader(
        out, static_cast<std::uint32_t>(requests.size())))
    {
        return false;
    }

    for (const auto& request : requests)
    {
        if (!SerializeRequest(out, request))
        {
            return false;
        }
    }

    return true;
}

// Read one complete trace. Reject truncated records and trailing data.
// This reader expects the stream's normal (non-throwing) error mask.
std::optional<std::vector<InferenceRequest>> ReadTrace(
    std::istream& in)
{
    auto count = ReadTraceHeader(in);

    if (!count)
    {
        return std::nullopt;
    }

    std::vector<InferenceRequest> requests;
    requests.reserve(*count);

    std::size_t remaining = MaxTotalTokens;

    for (std::uint32_t i = 0; i < *count; ++i)
    {
        auto request = DeserializeRequest(in, remaining);

        if (!request)
        {
            return std::nullopt;
        }

        remaining -= request->GetTokens().size();
        requests.emplace_back(std::move(*request));
    }

    if (in.peek() != std::char_traits<char>::eof() ||
        in.bad() || !in.eof())
    {
        return std::nullopt;
    }

    return requests;
}

int main()
{
    const fs::path path = "lesson33_trace.bin";

    std::vector<InferenceRequest> requests;
    requests.emplace_back(
        "req-001", std::vector<std::uint32_t>{101, 205, 307});
    requests.emplace_back(
        "req-002", std::vector<std::uint32_t>{201, 202});
    requests.emplace_back(
        "req-003", std::vector<std::uint32_t>{301});

    {
        std::ofstream out(path, std::ios::binary);

        if (!out || !WriteTrace(out, requests))
        {
            std::cerr << "Trace write failed!\n";
            return 1;
        }

        out.close();

        if (!out)
        {
            std::cerr << "File close failed!\n";
            return 1;
        }
    }

    std::cout << "Trace write completed!\n";
    std::cout << "File size: " << fs::file_size(path) << " bytes\n";

    std::ifstream in(path, std::ios::binary);
    auto result = ReadTrace(in);

    if (!result)
    {
        std::cerr << "Trace read failed!\n";
        return 1;
    }

    std::cout << "Trace read completed!\n";
    std::size_t totalTokens = 0;

    for (const auto& request : *result)
    {
        std::cout << request.GetId() << ": ";

        for (auto token : request.GetTokens())
        {
            std::cout << token << ' ';
        }

        std::cout << '\n';
        totalTokens += request.GetTokens().size();
    }

    std::cout << "Requests: " << result->size() << '\n';
    std::cout << "Total tokens: " << totalTokens << '\n';

    return 0;
}