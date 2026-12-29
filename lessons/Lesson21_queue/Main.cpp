#include <iostream>
#include <queue>
#include <string>




int main()
{
    std::queue<std::string> requests;

    // TODO 1：添加四个请求
	requests.emplace("Request 1");
	requests.emplace("Request 2");
	requests.emplace("Request 3");
	requests.emplace("Request 4");
    // TODO 2：输出队首请求
    std::cout << "Front request: " << requests.front() << std::endl;

    // TODO 3：输出队尾请求
    std::cout << "Back request: " << requests.back() << std::endl;

    // TODO 4：处理一个请求（删除队首）
    requests.pop();

    // TODO 5：再次输出队首请求
    std::cout << "Front request after processing: " << requests.front() << std::endl;

    // TODO 6：输出剩余请求数量
    std::cout << "Remaining requests: " << requests.size() << std::endl;

    std::priority_queue<int,std::vector<int>,std::greater<int>> pq;
    //priority的比较器是看后面的元素
	//sort 的比较器是看前面的元素
    pq.push(10);
    pq.push(30);
    pq.push(20);
	pq.push(5);
    pq.push(80);

	std::cout << "Priority Queue elements: ";
	while (!pq.empty()) {
		std::cout << pq.top() << " ";
		pq.pop();
	}
	std::cout << std::endl;

    return 0;
}