#include<iostream>
#include<string>
#include<memory>
using namespace std;

class Model
{
public:
    Model()
    {
        cout << "Model Loaded!" << endl;
    }

    ~Model()
    {
        cout << "Model Released!" << endl;
    }

    void Infer() const
    {
        cout << "Running inference..." << endl;
    }
};

class InferenceTask
{
public:
    InferenceTask()
        :m_model(make_unique<Model>() )
    {
		cout << "InferenceTask Created!" << endl; 
	}
	
	~InferenceTask()
	{
		cout << "InferenceTask Destroyed!" << endl;
	}

	void Execute()
	{
		m_model->Infer();
	}

private:
	unique_ptr<Model> m_model;
};



class TaskMonitor
{
public:
    TaskMonitor(const shared_ptr<InferenceTask>& task)
        : m_Task(task)
    {
    }

    void Check()
    {
        // 1. 尝试获取任务对象
		auto p = m_Task.lock();
        // 2. 如果任务还活着，打印：
        // "Task is alive!"
        if(p)
		{
			cout << "Task is alive!" << endl;
		    p->Execute();
		}
        // 3. 如果任务已经销毁，打印：
        // "Task has expired!"
		else
		{
			cout << "Task has expired!" << endl;
		}
        
    }

private:
    weak_ptr<InferenceTask> m_Task;
};


int main()
{
    auto task = make_shared<InferenceTask>();
    TaskMonitor monitor(task);

    monitor.Check();

    task->Execute();
    task.reset();

    monitor.Check();

    return 0;
}