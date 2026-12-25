#include"exception.h"

Exception::Exception(string message) :
	message(message) {
}
const char* Exception::what() const noexcept {
	return this->message.c_str();
}