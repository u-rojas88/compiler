#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <set>
#include <stack>
#include "Lexer.h"
class Parser {
public:
	void check_leftRecursion(std::pair<char, std::vector<std::string>> map);
	void getGrammar(const std::string file);
	void get_NonTerminals();
	void get_Terminals();
	void get_FirstSet(char non_term);
	void get_FollowSet(char non_term);
	void makeTable();
	void parse(const std::string& file);
	void printProd(std::set<char> v);
	void print_symbolTable();
	std::set<char> alph;
private:
	std::vector<std::vector<std::string>> symbol_table;
};