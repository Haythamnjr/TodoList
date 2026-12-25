#ifndef EXCEPTION_H
#define EXCEPTION_H
#include<iostream>
#include<string>
using namespace std;
class Exception
{
public:
	Exception(string message);
	virtual ~Exception() = default;
	virtual const char* what() const noexcept;
private:
	string message = "";
};


#endif // !EXCEPTION_H

