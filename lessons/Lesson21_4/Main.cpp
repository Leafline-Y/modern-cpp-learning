#include<iostream>
#include<utility>
#include<queue>
#include<vector>

struct Task
{
    int Id;
    int Priority;
	std::size_t TokenCount;
	std::size_t Sequence;
};

class TaskCompare
{
public:
	bool operator()(const Task& lhs, const Task& rhs) const
	{
		if (lhs.Priority == rhs.Priority)
		{
			return lhs.Sequence > rhs.Sequence;
		}
		return lhs.Priority > rhs.Priority;
	}
};

std::size_t nextSequence = 1;

void SubmitTask(std::priority_queue<Task, std::vector<Task>, TaskCompare>& taskQueue, int id, int priority, std::size_t tokenCount)
{
	Task newTask;
	newTask.Id = id;
	newTask.Priority = priority;
	newTask.TokenCount = tokenCount;
	newTask.Sequence = nextSequence++;
	taskQueue.push(newTask);
}

void ProcessNextTask(
	std::priority_queue<Task, std::vector<Task>, TaskCompare>& taskQueue)
{
	// TODO 1：判断队列是否为空
	if (taskQueue.empty())
	{
		std::cout << "Task queue is empty." << std::endl;
		return;
	}

	// TODO 2：获取堆顶任务
	const Task& currentTask = taskQueue.top();

	// TODO 3：输出任务 ID、Priority、TokenCount
	std::cout << "Processing task: ID=" << currentTask.Id << ", Priority=" << currentTask.Priority << ", TokenCount=" << currentTask.TokenCount << std::endl;

	// TODO 4：删除已经处理的任务
	taskQueue.pop();
}


int main()
{
	std::priority_queue<Task, std::vector<Task>, TaskCompare> tasks;
	SubmitTask(tasks, 1, 2, 128);
	SubmitTask(tasks, 2, 1, 512);
	SubmitTask(tasks, 3, 1, 256);
	SubmitTask(tasks, 4, 3, 1024);
	std::cout << "Task count: " << tasks.size() << std::endl;
	while (!tasks.empty())
	{
		ProcessNextTask(tasks);
	}
	ProcessNextTask(tasks);
	return 0;
}