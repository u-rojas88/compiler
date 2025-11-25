#pragma once
#include <iostream>
#include <vector>
class lexer_DFSM {
public:
	bool isOperator(const std::string& str);
	bool isIdentifier(const std::string& str);
	bool isKeyword(const std::string& str);
	bool isDelimiter(const std::string& str);
	bool isString(const std::string& str);
	bool isWhitespace(const std::string& str);
	bool isNum(const std::string& str);
	bool isBoolean(const std::string& str);
	void tokenize(const std::string& file);
	void printResult(const std::string& token, int lineNumber);
	void printstuff();

	//table containing [[<Token>,<Lexeme>,<Line Number>]...]
	std::vector<std::vector<std::string>> token_table;
};