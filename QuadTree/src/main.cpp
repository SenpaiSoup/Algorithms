#include <iostream>
#include "logger/Logger.h"

int main()
{
	std::cout << "Boo" << std::endl;

	Core::Logger::Instance(LOG_DIRECTORY);
	Core::Logger::Instance()->SetPattern("[%D %T] [%t] %^[%l] %v %$");

	LOG_INFO("Boo");
	LOG_WARN("Boo");
	LOG_ERROR("Boo");
	LOG_CRITICAL("Boo");

	return -1;
}