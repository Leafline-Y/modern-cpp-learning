#include <iostream>
#include <filesystem>
#include <fstream>
#include <string>
#include <cstddef>
#include <array>
#include <cstdint>
#include <vector>
#include <utility>
#include <optional>

namespace fs = std::filesystem;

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

bool WriteU32(
    std::ostream& out,
    std::uint32_t value)
{
    std::array<unsigned char, 4> bytes
    {
        static_cast<unsigned char>(value & 0xFFu),
        static_cast<unsigned char>((value >> 8) & 0xFFu),
        static_cast<unsigned char>((value >> 16) & 0xFFu),
        static_cast<unsigned char>((value >> 24) & 0xFFu)
    };

    out.write(
        reinterpret_cast<const char*>(bytes.data()),
        bytes.size()
    );

    return static_cast<bool>(out);
}

bool ReadU32(
    std::istream& in,
    std::uint32_t& value)
{
    std::array<unsigned char, 4> bytes{};

    // TODO 1：使用 read() 读取4个字节
    in.read(reinterpret_cast<char*>(bytes.data()),
        bytes.size());
    // TODO 2：判断读取是否成功
    // 如果失败，返回 false
    if (!in) return false;
    // TODO 3：将4个字节还原为 uint32_t
    value =
        static_cast<std::uint32_t>(bytes[0]) |
        (static_cast<std::uint32_t>(bytes[1]) << 8) |
        (static_cast<std::uint32_t>(bytes[2]) << 16) |
        (static_cast<std::uint32_t>(bytes[3]) << 24);
    // TODO 4：返回 true
    return true;
}

constexpr std::size_t MaxIdLength = 1024;
constexpr std::size_t MaxTokens = 1000000;

bool SerializeRequest(
    std::ostream& out,
    const InferenceRequest& request)
{
    const auto& id = request.GetId();
    const auto& tokens = request.GetTokens();

    if (id.empty() ||
        id.size() > MaxIdLength ||
        tokens.size() > MaxTokens)
    {
        return false;
    }

    if (!WriteU32(out,
        static_cast<std::uint32_t>(id.size())))
    {
        return false;
    }

    out.write(
        id.data(),
        static_cast<std::streamsize>(id.size())
    );

    if (!out)
    {
        return false;
    }

    if (!WriteU32(out,
        static_cast<std::uint32_t>(tokens.size())))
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

std::optional<InferenceRequest> DeserializeRequest(
    std::istream& in)
{
    // 1. 读取 ID 长度
    std::uint32_t idLength = 0;

    if (!ReadU32(in, idLength))
    {
        return std::nullopt;
    }

    // 2. 验证 ID 长度
    if (idLength == 0 || idLength > MaxIdLength)
    {
        return std::nullopt;
    }

    // 3. 读取 ID 内容
    std::string id(idLength, '\0');

    in.read(
        id.data(),
        static_cast<std::streamsize>(idLength)
    );

    if (!in)
    {
        return std::nullopt;
    }

    // 4. 读取 Token 数量
    std::uint32_t tokenCount = 0;

    if (!ReadU32(in, tokenCount))
    {
        return std::nullopt;
    }

    // 5. 验证 Token 数量
    if (tokenCount > MaxTokens)
    {
        return std::nullopt;
    }

    // 6. 创建 vector
    std::vector<std::uint32_t> tokens(tokenCount);

    // 7. 读取所有 Token
    for (auto& token : tokens)
    {
        if (!ReadU32(in, token))
        {
            return std::nullopt;
        }
    }

    // 8. 构造并返回对象
    return InferenceRequest(
        std::move(id),
        std::move(tokens)
    );
}

int main()
{
    InferenceRequest request(
        "req-001",
        { 101, 205, 307 }
    );

    // 序列化
    {
        std::ofstream out(
            "request.bin",
            std::ios::binary
        );

        if (!out || !SerializeRequest(out, request))
        {
            std::cerr << "Serialization failed!\n";
            return 1;
        }

        out.close();

        if (!out)
        {
            std::cerr << "File close failed!\n";
            return 1;
        }
    }

    std::cout << "Serialization completed!\n";

    std::cout << "File size: "
        << fs::file_size("request.bin")
        << " bytes\n";

    // 反序列化
    {
        std::ifstream in(
            "request.bin",
            std::ios::binary
        );

        if (!in)
        {
            std::cerr << "Failed to open file!\n";
            return 1;
        }

        auto result = DeserializeRequest(in);

        if (!result)
        {
            std::cerr << "Deserialization failed!\n";
            return 1;
        }

        std::cout << "Deserialization completed!\n";

        std::cout << "Request ID: "
            << result->GetId() << '\n';

        std::cout << "Tokens: ";

        for (auto token : result->GetTokens())
        {
            std::cout << token << ' ';
        }

        std::cout << '\n';
    }

    return 0;
}