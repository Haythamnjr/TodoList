#include "Task.h"
#include<format>
#include "exception.h"
int Task::getId() const {
	return this->id;

}

void Task::setId(int id) {

	if (id < 0) {
		throw Exception("Invalid ID. ID must be a non-negative integer Enter nother one :");
		return;
	}
	this->id = id;



}
const string& Task::getTitle()const {
	return this->title;
}
void Task::setTitle(const string& title) {
	bool valide = all_of(title.begin(), title.end(), [](unsigned char c) { return isspace(c) || iscsym(c); });
	if (!valide) {
		throw Exception("Invalid title. Title must contain only alphanumeric characters and spaces Enter noher one :");
		return;
	}
	this->title = title;


}
const string& Task::getDescription()const {
	return this->description;
}
void Task::setDescription(const string& description) {
	bool valide = all_of(description.begin(), description.end(), [](unsigned char c) { return isspace(c) || iscsym(c); });
	if (!valide) {
		throw Exception("Invalid description. Description must contain only alphanumeric characters and spaces Enter nother one :");
		return;
	}
	this->description = description;



}
const string& Task::getDueDate()const {

	return this->dueDate;
}
void Task::setDueDate(const string& dueDate) {
	date::year_month_day ymd;
	istringstream in(dueDate);
	in >> date::parse("%d/%m/%Y", ymd);
	if (in.fail() || !ymd.ok()) {
		throw Exception("Invalid Due date. Due date must be in the format YYYY-MM-DD Enter Ok to continue :");
		return;
	}
	this->dueDate = dueDate;




}
const string& Task::getCurrentDate()const {
	return this->createdAt;
}
void Task::setCurrentDate(const string& currentDate) {
	date::year_month_day ymd;
	istringstream in(currentDate);
	in >> date::parse("%d/%m/%Y", ymd);
	if (in.fail() || !ymd.ok()) {
		throw Exception("Invalid current date. Current date must be in the format YYYY-MM-DD Enter Ok to continue :");
		return;
	}
	this->createdAt = currentDate;



}
bool Task::markCompleted() const {
	return this->completed;
}

string Task::displayTask() const {
	return format("Task id : {}\n Task Title : {}\n Task Description : {}\n Task Due Date : {}\n Task current Date : {}\n Task Completed : {}", this->getId(), this->getTitle(), this->getDescription(), this->getDueDate(), this->getCurrentDate(), (this->markCompleted() ? "Yes" : "No"));
}
