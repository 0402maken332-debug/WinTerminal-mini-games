#include <iostream>
#include <string>
#include <windows.h>

#include "Rock_Paper_Scissors.h"
int main(int argc, char* argv[])
{
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	if (argc < 2) {
		std::cout << "Wrong Arguments";
		return 0;
	}
	std::string gamecom = argv[1];
	if (gamecom == "--rps") {
		Rock_Paper_Scossors::game();
	}
	return 0;
}
