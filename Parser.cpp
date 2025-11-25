#include <iostream>
#include <stack>
#include <map>
#include <string>
#include <vector>
#include <fstream>
#include <cassert>
#include <set>
#include "Parser.h"


std::stack<char> stack;
std::set<char> terminals;
std::set<char> nonTerminals;
std::vector<std::pair<char, std::vector<std::string>>> grammar;
std::map<char, std::map<char, std::string>> table;
std::map<char, std::vector<char>> firstSet;
std::map<char, std::set<char>> followSet;
int memory_location = 5000;

//getline, pass through lexer, if find Keyword && keywword==int,bool,float,string,char -> declaration grammar
//if find Operator && '=' -> assignment
//if find Operator && Operator==+,-,*,/ -> assignment

//remember: type checking (int != float+float...), mulitple declarations of identifer, scope (nested,global)
//Symtable = token, lexeme, mem loc, data type, scope, line num

void Parser::check_leftRecursion(std::pair<char, std::vector<std::string>> map) {
	bool leftRec = false;
	//check for left recursion
	for (auto i : map.second) {
		if (i[0] == map.first) {
			leftRec = true;
			break;
		}
	}

	if (leftRec) { //if it does have left recursion, remove it
		std::string beta;
		std::string alpha;
		std::vector<std::string> newStrings;
		std::vector<std::string> newStrings2;
		auto s = *alph.begin();
		for (auto i : map.second) {
			if (i[0] == map.first) {
				alpha = i.substr(1, i.size());
				newStrings.push_back(alpha + s);
			}
			if (i[0] != map.first) {
				beta = i + s;
				newStrings2.push_back(beta);
			}
		}
		newStrings.push_back("e");
		grammar.push_back(std::pair<char, std::vector<std::string>>(map.first, newStrings2));
		grammar.push_back(std::pair<char, std::vector<std::string>>(s, newStrings));
		alph.erase(s);
	}
	else //doesn't have left recursion
		grammar.push_back(map);

}
void Parser::getGrammar(const std::string file) {
	std::pair<char, std::vector<std::string>> myMap;
	std::string line;
	std::fstream f(file, std::fstream::in);
	std::string buffer;
	std::string delimiter = "->";
	int index = 0;
	if (!f.is_open()) {
		std::cout << "error opening file\n";
		exit(0);
	}

	while (!f.eof()) {
		std::getline(f, line);
		std::cout << "Line: " << line << '\n';
		std::string l;
		std::string r;
		index = line.find("->");
		l = line.substr(0, index);
		l.erase(std::remove_if(l.begin(), l.end(), ::isspace), l.end());
		assert(l.size() == 1);
		char lhs = l[0];
		myMap.first = lhs;
		r = line.substr(index + 2, line.size());
		int count = 0;
		for (auto i : r) {
			if (i == ' ') {
				count++;
				continue;
			}
			if (i == '|') {
				myMap.second.push_back(buffer);
				buffer = "";
				count++;
				continue;
			}
			if (count == r.size() - 1) {
				buffer += i;
				myMap.second.push_back(buffer);
				buffer = "";
				break;
			}
			buffer += i;
			count++;
		}

		check_leftRecursion(myMap);
		myMap.second.clear();
	}
	f.close();
}
void Parser::printProd(std::set<char> v) {
	std::map<char, std::string> prod = { {'E', "<Expression>"}, {'Z',"<Expression Prime>"},{'F', "<Factor>"}, {'T', "<Term>"},{'e', "epsilon"},{'i', "id"}, {'I',"<ID>"}, {'N', "<NUM>" } };
	for (auto i : v) {
		if (isalpha(i))
			std::cout << prod[i] << " ";
		else
			std::cout << i << " ";
	}
	std::cout << '\n';
}
void Parser::get_NonTerminals() {
	for (auto i : grammar) {
		nonTerminals.insert(i.first);
	}
}
void Parser::get_Terminals() {
	for (auto i : grammar) {
		for (auto j : i.second) {
			for (char ch : j)
				if (!isupper(ch))
					terminals.insert(ch);
		}
	}
}
void Parser::makeTable() {
	auto itr = grammar.begin();
	for (auto j = firstSet.begin(); j != firstSet.end();j++) {
		if (firstSet[j->first].empty())
			continue;
		auto itr = grammar.begin();
		for (;itr != grammar.end();itr++) {
			if (itr->first == j->first)
				break;
		}
		std::cout << "firstSet->first: " << j->first << "\n";
		std::cout << "itr->first: " << itr->first << "\n";
		for (auto k : j->second) {
			//if we encounter epsilon, use Follow set
			if (k == 'e') {
				for (auto follow : followSet[j->first]) {
					table[j->first][follow] = "e";
				}
			}
			else {
				std::cout << "1";
				for (auto prod : itr->second) {
					if (k == prod[0]) {
						table[j->first][k] = prod;
						continue;
					}
				}

				for (auto prod : itr->second) {
					if (isupper(prod[0]) && !firstSet[prod[0]].empty()) {
						for (auto i : firstSet[prod[0]])
							if (i == k) {
								std::cout << "2";
								table[j->first][k] = prod;
								continue;
							}
					}
				}
			}
		}
	}
}
void Parser::get_FirstSet(char non_term) {
	for (auto i : grammar) { //pairs in vector
		//find non-term -> ?
		if (i.first != non_term)
			continue;
		std::cout << "i: " << i.first << '\n';
		std::cout << "nterm: " << non_term << '\n';
		//itr now points to the specific pair (non-term, vector[<strings>]) of the "firsts" map
		for (auto itr : i.second) { //strings in vector
			std::cout << "string done\n";
			for (auto r = itr.begin(); r != itr.end(); ++r) { //chars in string
				//Apply the rules to find the first set.
				// (1) if front char x is a terminal, First(x)={x}
				//if (*r == non_term)
					//continue;

				if (!isupper(*r)) {
					firstSet[non_term].push_back(*r);
					break;
				}

				//else x is a non-terminal

				//recursive call if First(X) = First(Y), where Y is non-terminal and First(Y) is empty (has yet to be computed)
				if (firstSet[*r].empty())
					get_FirstSet(*r);
				// (2) if x -> epsilon, add epsilon to First(x);
				if (std::find(firstSet[*r].begin(), firstSet[*r].end(), 'e') == firstSet[*r].end()) {
					for (auto p : firstSet[*r])
						firstSet[non_term].push_back(p);
					break;
				}
				//else doesn't have epsilon
				//add into First(X)
				for (auto p : firstSet[*r]) {
					if (p != 'e')
						firstSet[non_term].push_back(p);
				}
				if (r + 1 == itr.end()) {
					firstSet[non_term].push_back('e');
				}
			}

		}
	}
}
void Parser::get_FollowSet(char non_term) {
	for (auto pair : grammar) {
		for (auto str : pair.second) {
			for (auto ch = str.begin(); ch != str.end();ch++) {
				//find character
				if (*ch != non_term)
					continue;
				//check if end of string
				if (ch + 1 == str.end()) {
					if (!followSet[pair.first].empty())
						for (auto elem : followSet[pair.first])
							followSet[non_term].insert(elem);
					else {
						std::cout << "\n1: Followset is empty: " << pair.first << "\n";
						get_FollowSet(pair.first);
					}
					break;
				}

				for (auto p = ++ch; p != str.end();p++) {

					//check if terminal
					if (!isupper(*p)) {
						followSet[non_term].insert(*p);
						break;
					}
					//else it's a non-terminal
					bool epsilon = false;
					for (auto i : firstSet[*p]) {
						if (i == 'e')
							epsilon = true;
						else
							followSet[non_term].insert(i);
					}
					if (epsilon) {
						//check if end of str
						if (p + 1 == str.end()) {
							if (followSet[pair.first].empty()) {
								std::cout << "\n2: Followset is empty: " << pair.first << "\n";
								get_FollowSet(pair.first);
							}
							for (auto elem : followSet[pair.first])
								followSet[non_term].insert(elem);
						}
						continue;
					}

				}


			}
		}
	}
}
void Parser::print_symbolTable() {
	std::cout << "\nTOKEN\t\tLEXEME\t\tMEMORY LOC.\t\tTYPE\tLINE NUM.\n";
	std::cout << "------------------------------------------------------------------------------------------\n";
	for (auto i : symbol_table) {
		for (auto j : i) {
			std::cout << j << "  |\t\t";
		}
		std::cout << "\n";
	}
	std::cout << "\n";
}

void Parser::parse(const std::string& file) {

	std::fstream f(file, std::fstream::in);
	std::string line;
	unsigned int nested = 0;
	int lineNum = 0;
	stack.push('$');
	//stack.push('A');
	lexer_DFSM lexer;
	std::string buffer;
	std::string token;
	int index = 0;
	std::map<std::string, char> rhs;
	if (!f.is_open()) {
		std::cout << "error opening file\n";
		exit(0);
	}
	
	while (!f.eof()) {
		std::getline(f, line); //from fstream 'f', store in variable 'line'
		lineNum++;
		lexer.tokenize(line);
		if (lexer.token_table.empty()) 
			continue;
		bool declaration = false;
		std::string str1 = lexer.token_table[0][0];
		std::string str2 = lexer.token_table[0][1];
		if (str1 == "KEYWORD")
			if (str2 == "int" || str2 == "float" || str2 == "boolean" || str2 == "string") {
				getGrammar("declaration_grammar.txt");
				declaration = true;
			}
			else
				getGrammar("conditional_grammar.txt");
		if (str1 == "IDENTIFIER")
			getGrammar("assignment_grammar.txt");
		
		std::cout << "grammar:\n";
		for (auto i = grammar.begin(); i != grammar.end();++i) {
			std::cout << i->first << ": ";
			for (auto k : i->second) {
				std::cout << k << ", ";
			}
			std::cout << '\n';
		}


		//get terminals
		get_NonTerminals();
		printProd(nonTerminals);
		//get non terms
		get_Terminals();
		terminals.insert('$');
		printProd(terminals);

		//get first set
		for (auto i : nonTerminals)
			if (firstSet[i].empty())
				get_FirstSet(i);
		std::cout << "\nprint firstsset\n";
		for (auto i : firstSet) {
			std::cout << i.first << ": ";
			for (auto j : i.second)
				std::cout << j << ", ";
			std::cout << '\n';
		}

		//get follow set
		followSet[grammar.begin()->first].insert('$');
		get_FollowSet(grammar.begin()->first);
		std::cout << "\nprint followset\n";
		for (auto i : nonTerminals)
			if (followSet[i].empty())
				get_FollowSet(i);
		for (auto i : followSet) {
			std::cout << i.first << ": ";
			for (auto j : i.second)
				std::cout << j << ", ";
			std::cout << '\n';
		}

		//make table
		std::cout << "\nmaking table...\n";
		makeTable();
		std::cout << "\ndone. printing...\n";
		for (auto i = table.begin(); i != table.end();i++) {
			std::cout << i->first << ": ";
			for (auto j : i->second) {
				std::cout << "{" << j.first << ": " << j.second << "}";
			}
			std::cout << "\n";
		}

		//continue parsing
		stack.push(grammar[0].first); //initialize stack
		line += "$"; //EOS marker
		std::cout << "start Line: " << line << '\n';
		std::cout << "start stack: " <<stack.top() << '\n';
		bool valid = true;
		buffer = "";
		int size=0;
		int cursor = 0;
		while (stack.top() != '$' || line[0] != '$' || line.size() != 1) {

			if (buffer.empty()) {
				if (lexer.token_table[cursor][1] == ";")
					continue;
				index = line.find(lexer.token_table[cursor][1]);
				token = lexer.token_table[cursor][0];
				size = lexer.token_table[cursor][1].size();
				buffer = line.substr(0, index + size);
				buffer.erase(std::remove_if(buffer.begin(), buffer.end(), ::isspace), buffer.end());
				if (buffer == "{")
					nested++;
				else if (buffer == "}")
					nested--;

				if (declaration && token == "IDENTIFIER" && !buffer.empty()) {
					if (!symbol_table.empty()) {
						for (auto i : symbol_table) {
							if (i[1] == buffer) {
								std::cout << "Error: multiple declarations; line: " << lineNum << "\n";
								exit(0);
							}
						}
					}
						symbol_table.push_back(std::vector<std::string> {token, buffer, std::to_string(memory_location), lexer.token_table[0][1], std::to_string(lineNum)});
						memory_location++;
				}
				if (buffer == "int")
					rhs.insert({ buffer, 'n' });
				if (token == "IDENTIFIER")
					rhs.insert({ buffer, 'i' });
				else
					if (buffer != "int")
						rhs.insert({ buffer, buffer[0]});
			}
			std::cout << "\nparser buffer: <" << buffer <<">\n";
			//if match, (pop top from stack and remove element from input string)
			if ( rhs[buffer]== stack.top()) {
				std::wcout << "MATCH";
				stack.pop();
				line.erase(0, index+size);
				//std::cout << "MATCH, top: " <<stack.top() << '\n';
				//std::cout << "MATCH, Line: <" << line << ">\n";
				buffer = "";
				token = "";
				size = 0;
				rhs.clear();
				index = 0;
				if (cursor!=lexer.token_table.size()-1)
					cursor++;
			}
			else if (!isupper(stack.top())) { //mismatch btw terminals
				valid = false;
				break;
			}
			else { //find production
				char top = stack.top();
				stack.pop(); //pop non-terminal
				std::string prod;
				if (token == "IDENTIFIER")
					prod = table[top][rhs[buffer]]; //get production
				else
					prod = table[top][rhs[buffer]]; //get production
				if (prod == "e") { //ignore epsilon case
					continue;
				}
				for (int i = prod.size() - 1; i >= 0; --i) //push into stack in reverse
					stack.push(prod[i]);
			}

			std::cout << "top: <" << stack.top() << ">\n";
			std::cout << "Line: <" << line << ">\n";

		}
		std::cout << "END, top: " << stack.top() << '\n';
		std::cout << "END, Line: " << line << '\n';
		if (valid)
			std::cout << "\n valid string\n";
		else
			std::cout << "\n invalid string\n";

		lexer.token_table.clear();
		grammar.clear();
		terminals.clear();
		nonTerminals.clear();
		firstSet.clear();
		followSet.clear();
		table.clear();
		token = "";
		rhs.clear();
		//stack.pop(); //release '$' EOS marker
		line = "";
		index = 0;
		alph.insert('Z');
		alph.insert('Y');
		alph.insert('X');
		alph.insert('W');
		alph.insert('U');
		alph.insert('V');
	}
	f.close();
	print_symbolTable();
}