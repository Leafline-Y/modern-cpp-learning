#include <iostream>
#include <any>
#include <optional>
#include <string>
#include <unordered_map>
#include <variant>
#include <type_traits>
#include <utility>

enum class ConfigError
{
    NotFound,
    TypeMismatch,
    InvalidValue
};

template<typename T>
using ConfigResult = std::variant<T, ConfigError>;

template<typename T>
std::optional<T> GetConfig(
    const std::unordered_map<std::string, std::any>& config,
    const std::string& key)
{

    auto it = config.find(key);

    if (it == config.end()) return std::nullopt;

    auto member = std::any_cast<T>(&it->second);

    if (member) return *member;
    else return std::nullopt;
}

template<typename T>
ConfigResult<T> GetConfigDetailed(
    const std::unordered_map<std::string, std::any>& config,
    const std::string& key)
{

    auto it = config.find(key);
    if (it == config.end())
    {
        return ConfigError::NotFound;
    }
    
    auto p = std::any_cast<T>(&it->second);

    if (!p)
    {
        return ConfigError::TypeMismatch;
    }
    return*p;
}

class InferenceConfig
{
public:
    int maxTokens;
    double temperature;
    std::string model;

    InferenceConfig(
        int tokens,
        double temp,
        std::string modelName)
        : maxTokens(tokens),
        temperature(temp),
        model(std::move(modelName))
    {
    }
};

using LoadResult =
std::variant<InferenceConfig, ConfigError>;

LoadResult LoadConfig(
    const std::unordered_map<std::string, std::any>& config)
{
    auto tokens =
        GetConfigDetailed<int>(config, "max_tokens");

    if (std::holds_alternative<ConfigError>(tokens))
    {
        return std::get<ConfigError>(tokens);
    }
    
    auto temperature =
        GetConfigDetailed<double>(config, "temperature");

    if (std::holds_alternative<ConfigError>(temperature))
    {
        return std::get<ConfigError>(temperature);
    }

    auto model =
        GetConfigDetailed<std::string>(config, "model");

    if (std::holds_alternative<ConfigError>(model))
    {
        return std::get<ConfigError>(model);
    }
    

    int maxTokens = std::get<int>(tokens);
    double tem = std::get<double>(temperature);
    std::string mo = std::get<std::string>(std::move(model));

    if (maxTokens <= 0 ||
        !(tem >= 0.0 && tem <= 2.0) ||
        mo.empty())
    {
        return ConfigError::InvalidValue;
    }
    return InferenceConfig(maxTokens, tem, std::move(mo));
}

void PrintResult(const LoadResult& result)
{
    std::visit([](const auto& value)
        {
            using T = std::decay_t<decltype(value)>;

            if constexpr (std::is_same_v<T, InferenceConfig>)
            {
                std::cout << "MaxTokens: " << value.maxTokens << '\n';
                std::cout << "Temperature: " << value.temperature << '\n';
                std::cout << "Model: " << value.model << '\n';
            }
            else
            {
                switch (value)
                {
                    case ConfigError::NotFound:
                        std::cout << "NotFound" << '\n';
                        break;
                    case ConfigError::TypeMismatch:
                        std::cout << "TypeMismatch" << '\n';
                        break;
                    case ConfigError::InvalidValue:
                        std::cout << "InvalidValue" << '\n';
                        break;
                    default:
                        std::cout << "Unknown Error" << '\n';
                        break;
                }
            }

        }, result);
}

int main()
{

    {
        std::unordered_map<std::string, std::any> config;

        config["max_tokens"] = 1024;
        config["temperature"] = 0.7;
        config["model"] = std::string("LanceLLM");

        auto tokens = GetConfig<int>(config, "max_tokens");

        auto temperature =
            GetConfig<double>(config, "temperature");

        auto model = GetConfig<std::string>(config, "model");

        auto invalid = GetConfig<int>(config, "model");

        std::cout << tokens.value_or(0) << '\n';
        std::cout << temperature.value_or(1.0) << '\n';
        std::cout << model.value_or("Unknown") << '\n';
        std::cout << invalid.has_value() << '\n';
    }
std::cout << '\n';
    {
        std::unordered_map<std::string, std::any> config;

        config["max_tokens"] = 1024;
        config["model"] = std::string("LanceLLM");
        auto r1 = GetConfigDetailed<int>(config, "max_tokens");

        auto r2 = GetConfigDetailed<int>(config, "unknown");

        auto r3 = GetConfigDetailed<int>(config, "model");
        
        auto print = [](const auto& r) {
            std::visit([](const auto& v) {
                using T = std::decay_t<decltype(v)>;
                if constexpr (std::is_same_v<T, ConfigError>)
                    std::cout << "Error: " << static_cast<int>(v) << '\n';
                else
                    std::cout << v << '\n';
                }, r);
            };

        print(r1);  // 1024
        print(r2);  // Error: 0 (NotFound)
        print(r3);  // Error: 1 (TypeMismatch)
    }
    std::cout << '\n';
    {
        std::unordered_map<std::string, std::any> config;

        config["max_tokens"] = 1024;
        config["temperature"] = 0.7;
        config["model"] = std::string("LanceLLM");

        auto result = LoadConfig(config);

        PrintResult(result);
       
        config.erase("model");
        PrintResult(LoadConfig(config));

        
        config["model"] = std::string("LanceLLM");

        
        config["max_tokens"] = std::string("1024");
        PrintResult(LoadConfig(config));

       
        config["max_tokens"] = -128;
        PrintResult(LoadConfig(config));
    }
    std::cout << '\n';
    return 0;
}