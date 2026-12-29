#include<iostream>
#include<vector>
#include<string>
#include<utility>
#include<map>
#include<unordered_map>
#include <functional>
#include <cstddef>
#include <algorithm>

class Student
{
private:
	int m_Id;
	std::string m_Name;
	int m_Score;
public:
	Student(int id, std::string name, int score)
		:m_Id(id), m_Name(std::move(name)), m_Score(score){ }

	int GetId() const { return m_Id; }	
	std::string GetName() const { return m_Name; }
	int GetScore() const { return m_Score; }

	void Print() const
	{
		std::cout << "Id: " << m_Id << std::endl;
		std::cout << "Name: " << m_Name << std::endl;
		std::cout << "Score: " << m_Score << std::endl;
	}
};

class Request
{
private:
	std::string m_Id;
	std::size_t m_TokenCount;
public:
	Request(std::string id, std::size_t tokenCount)
		:m_Id(std::move(id)), m_TokenCount(tokenCount) {
	}
	std::string GetId() const { return m_Id; }
	std::size_t GetTokenCount() const { return m_TokenCount; }

	void Print() const
	{
		std::cout << "Request ID: " << m_Id << std::endl;
		std::cout << "Token Count: " << m_TokenCount << std::endl;
	}

};

void AddStudent(
	std::unordered_map<int, Student>& studentIndex,
	std::map<int, std::vector<int>, std::greater<int>>& ranking,
	int id,
	std::string name,
	int score)
{
	auto [it, inserted] =
		studentIndex.try_emplace(id, id, std::move(name), score);

	if (inserted)
	{
		ranking[it->second.GetScore()].push_back(id);
	}

}

void RemoveStudent(
	std::unordered_map<int, Student>& studentIndex,
	std::map<int, std::vector<int>, std::greater<int>>& ranking,
	int id
)
{
	auto it = studentIndex.find(id);
	if (it == studentIndex.end())
	{
		return;
	}

	int score = it->second.GetScore();

	auto rankingIt = ranking.find(score);
	if (rankingIt == ranking.end())
	{
		return;
	}
	
	auto& ids = rankingIt->second;
	auto idIt = std::find(ids.begin(), ids.end(), id);
	if (idIt == ids.end())
	{
		return;
	}

	ids.erase(idIt);
	if (ids.empty())
	{
		ranking.erase(rankingIt);
	}
	studentIndex.erase(it);
}

int main()
{
	std::unordered_map<int, Student> studentIndex;
	std::unordered_map<std::string, Request> requestCache;
	std::map<int, std::vector<int>, std::greater<int>> ranking;

	AddStudent(studentIndex, ranking, 1001, "Alice", 95);
	AddStudent(studentIndex, ranking, 1002, "Bob", 85);
	AddStudent(studentIndex, ranking, 1003, "Charlie", 95);

	auto i = studentIndex.find(1001);
	if (i != studentIndex.end())
	{
		i->second.Print();
	}

	for (const auto& p : ranking)
	{
		for (int id : p.second)
		{
			auto it = studentIndex.find(id);
			if (it != studentIndex.end())
			{
				it->second.Print();
			}
		}
	}

	requestCache.try_emplace("req-001", "req-001", 128);
	requestCache.try_emplace("req-002", "req-002", 256);
	requestCache.try_emplace("req-003", "req-003", 512);

	auto it = requestCache.find("req-002");
	if (it != requestCache.end())
	{
		it->second.Print();
	}
	requestCache.erase("req-002");
	std::cout << requestCache.size() << std::endl;
		
	RemoveStudent(studentIndex, ranking, 1001);
	RemoveStudent(studentIndex, ranking, 9999);
	RemoveStudent(studentIndex, ranking, 1003);

	std::cout << "Student count: "
		<< studentIndex.size() << std::endl;

	std::cout << "Ranking group count: "
		<< ranking.size() << std::endl;

	for (const auto& p : ranking)
	{
		std::cout << p.first << " : ";

		for (int id : p.second)
		{
			std::cout << id << " ";
		}

		std::cout << std::endl;
	}
	return 0;
}