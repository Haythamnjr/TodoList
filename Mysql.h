
#include<mysql/jdbc.h>
#include<iostream>
using namespace std;
#ifndef MYSQL_H
#define MYSQL_H

class MysqlConn {
protected:
	unique_ptr <sql::Connection> data;
	string Host = "localhost";
	string user = "root";
	string password = "";

public:
	MysqlConn();

	virtual ~MysqlConn() = default;


};

#endif // !MYSQL_H

