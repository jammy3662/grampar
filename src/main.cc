#include <iostream>
#include <fstream>
#include <cstring>

#include <antlr4-runtime/antlr4-runtime.h>

#include "parser.hh"

void parse_input (std::ifstream&);

int main (int argc, char* argv[])
{
	enum arg_t { FILE, FLAG };
	arg_t args [argc];
	
	using namespace Grampar;
	Parser parser;
	
	for (int i = 1; i < argc; ++i)
	{
		parser.BuildFromGrammar (argv [i]);
	}
	
	return 0;
}
