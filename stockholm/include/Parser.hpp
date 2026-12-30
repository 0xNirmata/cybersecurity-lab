#pragma once
#include "Utils.hpp"
#include <string>

class Parser {
private:
	int option_field;
	std::string key;
public:
	Parser(int ac, char **av);
	int getOptionfield(void) const;
	std::string getKey(void) const;
};
