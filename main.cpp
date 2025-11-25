#include <iostream>
#include "Parser.h"

//Driver program
int main() {
	char input = ' ';
	Parser a;
	a.alph.insert('Z');
	a.alph.insert('Y');
	a.alph.insert('X');
	a.alph.insert('W');
	a.alph.insert('U');
	a.alph.insert('V');
	a.parse("Test_case_5.txt");
	
	while (input != 'N') {
		std::cout << "Run new test file? [y/n] ";
		std::cin >> input;
		input = toupper(input);

		if (input == 'Y') {
			std::string file = "";
			std::cout << "Enter file name ";
			std::cin >> file;
			a.parse(file);
			std::cout << '\n';
		}
		else if (input == 'N') {
			std::cout << "Closing program\n";
		}
		else {
			std::cout << "Invalid input: Please press y to enter new test file or n to exit\n";
		}
	}
	return 0;
}