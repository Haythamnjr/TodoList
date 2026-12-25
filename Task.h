#ifndef TASK_H
#define TASK_H
#include "Mysql.h"
#include <date/date.h>
using namespace std;

class Task
{
public:
	Task() = default;
	int getId() const;
	void setId(int id);
	const string& getTitle()const;
	void setTitle(const string& title);
	const string& getDescription()const;
	void  setDescription(const string& description);
	const string& getDueDate()const;
	void  setDueDate(const string& dueDate);
	const string& getCurrentDate()const;
	void setCurrentDate(const string& currentDate);
	bool markCompleted() const;
	string displayTask() const;


private:
	int id = 0;
	string title = "";
	string description = "";
	string dueDate = "";
	bool completed = false;
	string priority = "";
	string createdAt = "";

};


#endif // !TASK_H

