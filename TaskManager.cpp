#include "TaskManager.h"
#include<fstream>
#define RED "\033[31m"
#define RESET "\033[0m"
void TaskManager::addTask(vector<unique_ptr<Task>> task, string taskstatut) {
	try {
		unique_ptr<sql::PreparedStatement>D(
			this->data->prepareStatement("INSERT INTO task(id,title,Description,dueDate,completed,createdAt) VALUES(?,?,?,?,?,?)")
		);
		for (auto& c : task) {
			D->setInt(1, c->getId());
			D->setString(2, c->getTitle());
			D->setString(3, c->getDescription());
			D->setString(4, c->getDueDate());
			D->setString(5, taskstatut);
			D->setString(6, c->getCurrentDate());
			D->execute();
			this->list.push_back(move(c));

		}
	}
	catch (sql::SQLException& e) {
		cout << "Error insert :" << e.getSQLState();

	}

}


void TaskManager::removeTask(unsigned int id) {
	this->list.erase(remove_if(begin(this->list), end(this->list), [id](const unique_ptr<Task>& task) {
		return task->getId() == id;
		}), end(this->list));
	try {
		unique_ptr<sql::PreparedStatement>DeleT(
			this->data->prepareStatement("DELETE FROM task WHERE id = ?")
		);

		DeleT->setInt(1, id);
		DeleT->execute();

	}
	catch (sql::SQLException& e) {
		cout << "Error delete :" << e.getSQLState();
	}

}

void TaskManager::updateTask(unsigned int id, vector<unique_ptr<Task>>listUpdat, const string& taskstatut) {
	size_t index = id - 1;
	if (index < this->list.size() && listUpdat[index])
	{
		this->list[index] = move(listUpdat[index]);
	}
	try {
		unique_ptr<sql::PreparedStatement>Update(
			this->data->prepareStatement("Update task SET title=?,Description=?,dueDate=?,completed=?,createdAt=?  WHERE id = ?")
		);
		for (const auto& id : this->list)
		{
			Update->setInt(1, id->getId());
			Update->setString(2, id->getTitle());
			Update->setString(3, id->getDescription());
			Update->setString(4, id->getDueDate());
			Update->setString(5, taskstatut);
			Update->setString(6, id->getCurrentDate());
		}

	}
	catch (sql::SQLException& e) {
		cout << "Error update :" << e.getSQLState();
	}

}

void TaskManager::FindTaskById(unsigned int id) {
	//if (this->list[id - 1])
	//{
	//	cout << "Le task est Found And name :" << this->list[id - 1]->getTitle();
	//}
	//else {
	//	cout << "Le task not found!";
	//}
	unique_ptr<sql::PreparedStatement>D(
		this->data->prepareStatement("SELECT * FROM task WHERE id = ?")

	);
	D->setInt(1, id);
	unique_ptr<sql::ResultSet>s(D->executeQuery());
	if (s->next()) {
		cout << "id :" << s->getInt("id") << endl;
		cout << "title :" << s->getString("title") << endl;
		cout << "Description :" << s->getString("Description") << endl;
		cout << "dueDate :" << s->getString("dueDate") << endl;
		cout << "completed :" << s->getString("completed") << endl;
		cout << "createdAt :" << s->getString("createdAt") << endl;

	}
	else {
		cout << RED;
		cout << "Task Not Found" << endl;
		cout << RESET;
	}




}

void TaskManager::searchTaskByTitle(const string& title) {
	//auto find = find_if(begin(this->list), end(this->list), [&title](const unique_ptr<Task>& task) {
	//	return task->getTitle() == title;
	//	});
	//if (find == begin(this->list)) {
	//	cout << "Task Found Name :" << (*find)->getTitle() << endl;
	//}
	//else {
	//	cout << "Task Not Found " << endl;
	//}
	unique_ptr<sql::PreparedStatement> S(
		this->data->prepareStatement("SELECT * FROM task WHERE title = ?")
	);
	S->setString(1, title);
	unique_ptr<sql::ResultSet> result(S->executeQuery());
	if (result->next()) {
		cout << "id :" << result->getInt("id") << endl;
		cout << "Task Found Name :" << result->getString("title") << endl;
		cout << "Description :" << result->getString("Description") << endl;
		cout << "dueDate :" << result->getString("dueDate") << endl;
		cout << "completed :" << result->getString("completed") << endl;
		cout << "createdAt :" << result->getString("createdAt") << endl;
	}
	else {
		cout << RED;
		cout << "Task Not Found " << endl;
		cout << RESET;
	}
}

void TaskManager::addFileTask()const {
	ofstream text("Task.txt", ios::app);
	if (text.is_open()) {
		for (const auto& c : this->list)
		{
			text << "all Information :" << c->displayTask();
		}
	}
	text.close();
	cout << "File is close" << endl;
}
void TaskManager::displayAllTasks()const {
	for (const auto& c : this->list)
	{
		cout << "all Information :" << c->displayTask();
	}
}
void TaskManager::displayCompletedTasks()const {
	for (const auto& c : this->list)
	{
		if (c->markCompleted()) {
			cout << "all Information :" << c->displayTask();
		}
	}
}
void TaskManager::displayPendingTasks()const {
	for (const auto& c : this->list)
	{
		if (!c->markCompleted()) {
			cout << "All Information Non Completed :" << c->displayTask();
		}
	}
}\
\