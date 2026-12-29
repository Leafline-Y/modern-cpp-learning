#include <iostream>
#include <vector>
#include <functional>
#include<queue>

struct Task
{
    int Id;
    int Priority;
};

class TaskCompare
{
public:
	bool operator()(const Task& t1, const Task& t2)
	{
		return t1.Priority > t2.Priority;
	}
};

int	main()
{
	std::priority_queue<Task,std::vector<Task>,TaskCompare> tasks;

	tasks.emplace(Task{ 1, 5 });
	tasks.emplace(Task{ 2, 3 });
	tasks.emplace(Task{ 3, 7 });

	while (!tasks.empty())
	{
		Task t = tasks.top();
		tasks.pop();
		std::cout << "Task ID: " << t.Id << ", Priority: " << t.Priority << std::endl;
	}
	return 0;
}