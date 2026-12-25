#ifndef Task_Manager
#define Task_Manager
#include "Task.h"
#include "exception.h"
#include <iostream>
#include <vector>
using namespace std;
class TaskManager :public MysqlConn
{
public:
	TaskManager() = default;
	virtual ~TaskManager() = default;
	void addTask(vector<unique_ptr<Task>> task, string taskstatut);
	void removeTask(unsigned int id);
	void updateTask(unsigned int id, vector<unique_ptr<Task>>listUpdat, const string& taskstatut);
	void FindTaskById(unsigned int id);
	void searchTaskByTitle(const string& title);
	void addFileTask()const;
	void displayAllTasks()const;
	void displayCompletedTasks()const;
	void displayPendingTasks()const;



private:
	vector<unique_ptr<Task>>list;
};

#endif // !Task_Manager
