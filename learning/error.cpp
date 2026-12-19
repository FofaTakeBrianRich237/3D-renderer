#include "error.h"

void error(const string& errorMessage)
{
    char c;
    std::cout << errorMessage << std::endl;
    std::cin >> c;
}