#include <iostream>
#include <string>
#include <utility>
#include <vector>

class Request {
private:
	std::string m_Id;
	std::size_t m_TokenCount;
public:
	Request(std::string id, std::size_t tokenCount) 
		: m_Id(std::move(id)), m_TokenCount(tokenCount)
	{
		std::cout << "Constructor:" << m_Id << std::endl;
	}
	Request(const Request& other)
		: m_Id(other.m_Id), m_TokenCount(other.m_TokenCount)
	{
		std::cout << "Copy Constructor:" << m_Id << std::endl;
	}
	Request(Request&& other) noexcept
		: m_Id(std::move(other.m_Id)), m_TokenCount(other.m_TokenCount)
	{
		std::cout << "Move Constructor:" << m_Id << std::endl;
	}
	void Print() const
	{
		std::cout << "Request ID: " << m_Id << ", Token Count: " << m_TokenCount << std::endl;
	}

};

int main()
{
	std::vector<Request> batch;
	batch.reserve(4);
	batch.emplace_back("req-001", 128);
	batch.push_back(Request("req-002", 256));
	Request req3("req-003", 512);
	batch.push_back(std::move(req3));
	batch.emplace_back("req-004", 1024);
	std::cout << batch.size() <<" "<<batch.capacity()<< std::endl;
	for (int i = 0; i < batch.size(); i++)
	{
		batch[i].Print();
	}

	while(batch.size()<batch.capacity())
	{
		batch.emplace_back("req-" + std::to_string(batch.size() + 1), 128);
	}
	std::cout << batch.size() << " " << batch.capacity() << std::endl;
	//输出扩容前的地址
	std::cout << "Before reallocation: "
		<< static_cast<const void*>(batch.data())
		<< std::endl;
	//保存旧 capacity
	auto oldCapacity = batch.capacity();
	batch.emplace_back("req-520", 2048);
	std::cout << batch.size() << " " << batch.capacity() << std::endl;
	std::cout << "After reallocation: " << static_cast<const void*>(batch.data()) << std::endl;
	//判断 capacity 是否增长
	if (batch.capacity() > oldCapacity)
	{
		std::cout << "Capacity increased from " << oldCapacity << " to " << batch.capacity() << std::endl;
	}
	else
	{
		std::cout << "Capacity did not increase." << std::endl;
	}

}