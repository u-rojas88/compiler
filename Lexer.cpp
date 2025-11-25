#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include "Lexer.h"
std::vector<std::string> temp(0);
//start state, input alphabet, set of states, transition table, final state
bool lexer_DFSM::isOperator(const std::string& str) {
	const std::vector<std::string> operators{ "<", ">", "*", "+", "-", "/", "=", "%" };
	for (auto op : operators)
		if (op == str)
			return true;

	return false;
}
bool lexer_DFSM::isIdentifier(const std::string& str) {
	if (!isalpha(str[0]))
		return false;
	for (unsigned int i=1; i<str.size(); ++i)
		if (!(isalnum(str[i]) || str[i] == '_' || str[i] == '$'))
			return false;
	return true;
}
bool lexer_DFSM::isKeyword(const std::string& str) {
	const std::vector<std::string> keywords{ "int", "float", "bool","True", "False","if","else","then","endif","endelse","while","whileend", "enddo","for","endfor","and","or","not" "do" };
	for (auto k : keywords)
		if (k == str)
			return true;
	return false;
}
bool lexer_DFSM::isDelimiter(const std::string& str) {
	const std::vector<std::string> sep{ "{", "}", ",", "(", ")", ";" };
	for (auto s : sep)
		if (s == str)
			return true;
	return false;
}
bool lexer_DFSM::isString(const std::string& str) {
	return str[0] == '"' && str[str.size() - 1] == '"';
}
bool lexer_DFSM::isWhitespace(const std::string& str) {
	return str == " " || str=="\n" || str=="\t";
}
bool lexer_DFSM::isNum(const std::string& str) {
	return std::all_of(str.begin(), str.end(), [](char i)->bool {return std::isdigit(i);});
}
bool lexer_DFSM::isBoolean(const std::string& str) {
	return str == "true" || str == "false";
}
bool dfa(const std::string& str, std::vector<std::string> v) {
	for (std::vector<std::string>::iterator i = v.begin(); i != v.end(); ++i) {
		if (*i == str)
			return true;
		return false;
	}
	return false; //default
}
void lexer_DFSM::printResult(const std::string& token, int lineNumber)
{
	if (lexer_DFSM::isOperator(token)) {
		//std::cout << "OPERATOR\t" << "=\t" << token << "\n";
		temp.push_back("OPERATOR");
	}
	else if (lexer_DFSM::isDelimiter(token)) {
		//std::cout << "DELIMITER\t" << "=\t" << token << "\n";
		temp.push_back("DELIMITER");
	}
	else if (lexer_DFSM::isKeyword(token)) {
		//std::cout << "KEYWORD\t\t" << "=\t" << token << "\n";
		temp.push_back("KEYWORD");
	}
	else if (lexer_DFSM::isBoolean(token)) {
		//std::cout << "BOOLEAN\t\t" << "=\t" << token << "\n";
		temp.push_back("BOOLEAN");
	}
	else if (lexer_DFSM::isNum(token)) {
		//std::cout << "NUMBER\t\t" << "=\t" << token << "\n";
		temp.push_back("NUMBER");
	}
	else if (lexer_DFSM::isString(token)){
		//std::cout << "STRING\t\t" << "=\t" << token << "\n";
		temp.push_back("STRING");
	}
	else if (lexer_DFSM::isIdentifier(token)) {
		//std::cout << "IDENTIFIER\t" << "=\t" << token << "\n";
		temp.push_back("IDENTIFIER");
	}
		
		//else if (is_Comment(token))
	 //   cout << "COMMENT\t\t" << "=\t" << token << "\n";
	else {
		std::cout << "returned error\t" << "=\t" << token << "\t token size: " << token[0] << '\n';
		
	}
	
	//update other details
	temp.push_back(token);
	temp.push_back(std::to_string(lineNumber));
	token_table.push_back(temp);
	temp.clear();
}


//Tokenize: source code --> (Token, Lexeme) pairs
void lexer_DFSM::tokenize(const std::string& line) {
	token_table.clear();
	std::cout << "entered lexer...";
	//std::fstream f(line, std::fstream::in);
	char cursor= NULL;
	std::string cursor_str = std::string(1, cursor);
	std::string buffer="";
	bool c = false;
	int lineNumber = 1;
	

	for(auto cursor: line){
		cursor_str = cursor;

		if (cursor == '\n') {
			if (!buffer.empty()) {
				printResult(buffer, lineNumber);
				buffer = "";
			}
			lineNumber++;
		}

		//skip any comments
		if (cursor == '!') {
			if (c)
				c = false;
			else
				c = true;
			buffer = "";
			continue;
		}
		if (c && cursor != '!') {
			buffer = "";
			continue;
		}
		//check for whitespace
		if (isWhitespace(cursor_str)) {
			if (!buffer.empty()) {
				printResult(buffer,lineNumber);
				buffer = "";
			}
			continue;
		}

		//check for unspaced lexemes
		if (!isOperator(buffer) && isOperator(cursor_str)) {
			if (!buffer.empty()) {
				printResult(buffer, lineNumber);
				buffer = "";
			}
		}

		if (isOperator(buffer) && !isOperator(cursor_str)) {
			printResult(buffer, lineNumber);
			buffer = "";
		}

		//check for delimiter
		if (isDelimiter(cursor_str)) {
			if (!buffer.empty()) {
				printResult(buffer, lineNumber);
				buffer = "";
			}
			printResult(cursor_str, lineNumber);
			continue;
		}

		//add cursor value into buffer
		buffer += cursor;

	}//end of while loop
	if (!buffer.empty())
		printResult(buffer, lineNumber);
	//f.close(); //close file
}

void lexer_DFSM::printstuff() {
	for (auto i : token_table) {
		std::cout << i.size()<<" ";
		for (std::vector<std::string>::iterator j = i.begin(); j != i.end(); ++j) {
			std::cout << *j << " ";
		}
		std::cout << '\n';
	}
}