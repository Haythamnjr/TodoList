#include"TaskManager.h"
#include"Mysql.h"
#include"Task.h"
#include "exception.h"
#include <limits>
#define RED "\033[31m"
#define RESET "\033[0m"
#define GREEN "\033[32m"
#define ORANGE "\033[33m"
using namespace std;

int main() {
	unsigned int choice;
	TaskManager taskManager;
	vector<unique_ptr<Task>>tasks;
	string nameTask, currntDate, paddingDate, Description, Taskstatut;
	bool Completed, scanId, scanNameTask, scancurrntDate, scanpaddingDate, scanDescription;
	int id;
	auto task = make_unique<Task>();

	while (true) {
		cout << ORANGE;
		cout << "-----------------------------------------" << endl;
		cout << "Task Manager Menu:" << endl;
		cout << "1. Add Task" << endl;
		cout << "2. Remove Task" << endl;
		cout << "3. Update Task" << endl;
		cout << "4. Find Task by ID" << endl;
		cout << "5. Search Task by Title" << endl;
		cout << "6. Display All Tasks" << endl;
		cout << "7. Display Completed Tasks" << endl;
		cout << "8. Display Pending Tasks" << endl;
		cout << "9. Add Tasks to File" << endl;
		cout << "10. Exits" << endl;
		cout << "Choice :";
		try {
			if (!(cin >> choice))
			{
				cout << RED;
				throw Exception("Enter Number!");
			}

		}
		catch (Exception& e) {
			cout << e.what() << endl;
			cin.clear();
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
		}
		cout << RESET;
		cout << endl;
		switch (choice) {
		case 1: {
			scanId = true;
			while (scanId) {
				try {
					cout << ORANGE;
					cout << "Enter id task :";
					if (!(cin >> id)) {
						cout << RED;
						throw Exception("Enter Number !");
					}
					cout << RED;
					task->setId(id);
					scanId = false;

				}
				catch (Exception& e) {
					cout << e.what() << endl;
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
				}
				cout << RESET;

			}

			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << endl;
			scanNameTask = true;
			while (scanNameTask) {
				try {
					cout << ORANGE;
					cout << "Enter name task :";
					getline(cin, nameTask);
					if (nameTask.empty()) {
						cout << RED;
						throw Exception("Enter name task!");
					}
					cout << RED;
					task->setTitle(nameTask);
					scanNameTask = false;

				}
				catch (Exception& e) {
					cout << e.what() << endl;
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
				}
				cout << RESET;
			}
			cout << endl;
			scancurrntDate = true;
			while (scancurrntDate) {
				try {
					cout << ORANGE;
					cout << "Enter current Date :";
					getline(cin, currntDate);
					if (currntDate.empty()) {
						cout << RED;
						throw Exception("Enter current Date!");
					}
					cout << RED;
					task->setCurrentDate(currntDate);
					scancurrntDate = false;
				}
				catch (Exception& e) {
					cout << e.what() << endl;
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
				}
				cout << RESET;

			}
			cout << endl;
			scanpaddingDate = true;
			while (scanpaddingDate) {
				try {
					cout << ORANGE;
					cout << "Enter padding Date :";
					getline(cin, paddingDate);
					if (paddingDate.empty()) {
						cout << RED;
						throw Exception("Enter padding Date");
					}
					cout << RED;
					task->setDueDate(paddingDate);
					scanpaddingDate = false;
				}
				catch (Exception& e) {
					cout << e.what() << endl;
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');
				}
				cout << RESET;
			}
			cout << endl;
			scanDescription = true;
			while (scanDescription) {
				try {
					cout << ORANGE;
					cout << "Enter description task :";
					getline(cin, Description);
					if (Description.empty()) {
						cout << RED;
						throw Exception("Enter Description!");
					}
					cout << RED;
					task->setDescription(Description);
					scanDescription = false;

				}
				catch (Exception& e) {
					cout << e.what() << endl;
					cin.clear();
					cin.ignore(numeric_limits<streamsize>::max(), '\n');

				}
				cout << RESET;


			}
			cout << endl;
			cout << ORANGE << "task Completed ?" << RESET;
			cin >> Taskstatut;
			Taskstatut.erase(0, Taskstatut.find_first_not_of(" "));
			Taskstatut.erase(Taskstatut.find_last_not_of(" ") + 1);
			transform(Taskstatut.begin(), Taskstatut.end(), Taskstatut.begin(), [](unsigned char c) {
				return tolower(c);
				});
			(Taskstatut == "oui" || Taskstatut == "yes" ? Completed = true : Completed = false);
			cout << endl;
			tasks.push_back(move(task));
			taskManager.addTask(move(tasks), Taskstatut);
			break;
		}
		case 2: {
			cout << ORANGE;
			cout << "Enter id Delete task :";
			cin >> id;
			cout << RESET;
			taskManager.removeTask(id);
			cout << "the task was delete succes!";
			break;

		}
		case 3: {

			cout << ORANGE;
			cout << "Enter id update task :";
			cin >> id;
			cout << RESET;
			cout << endl;
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			cout << "Enter name task :";
			getline(cin, nameTask);
			break;

		}

		case 4: {
			cout << ORANGE;
			cout << "Enter id to find task :";
			cin >> id;
			cout << RESET;
			cout << GREEN;
			taskManager.FindTaskById(id);
			cout << RESET;
			break;

		}
		case 5: {
			cout << ORANGE;
			cout << "Enter Title task :";
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			getline(cin, nameTask);
			cout << RESET;
			cout << GREEN;
			taskManager.searchTaskByTitle(nameTask);
			cout << RESET;
			break;

		}
		case 6: {
			taskManager.displayAllTasks();
			break;

		}
		case 7: {
			taskManager.displayCompletedTasks();
			break;

		}
		case 8: {
			taskManager.displayPendingTasks();
			break;

		}
		case 9: {
			taskManager.addFileTask();
			break;
		case 10:
			return 0;
		}


		}




	}
}




