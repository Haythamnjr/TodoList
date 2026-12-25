#include "Mysql.h"

MysqlConn::MysqlConn() {
	try {
		sql::Driver* driver = sql::mysql::get_mysql_driver_instance();
		this->data.reset(driver->connect(this->Host, this->user, this->password));
		this->data->setSchema("ToDoList");
		cout << "Connected to MySQL database successfully!" << endl;

	}
	catch (sql::SQLException& e) {
		cout << "Error connecting to MySQL database: " << e.what() << endl;
		cout << "getSQLState: " << e.getSQLState() << endl;


	}

}




