#include <iostream>
#include <fstream>
#include <cstring>

#include <antlr4-runtime/antlr4-runtime.h>
#include "../gen/gramparLexer.h"
#include "../gen/gramparParser.h"

void parse_input (std::ifstream&);

int main (int argc, char* argv[])
{
	enum arg_t { FILE, FLAG };
	arg_t args [argc];
	
	for (int i = 1; i < argc; ++i)
	{
		std::ifstream stream;
		stream.open (argv [i], std::ios_base::in);
		parse_input (stream);
	}
	
	return 0;
}

void parse_input (std::ifstream& in_file)
{
	using namespace antlr4;
	
	ANTLRInputStream stream;
	stream.load (in_file);
	
	gramparLexer lexer (&stream);
	CommonTokenStream tokens (&lexer);
	gramparParser parser (&tokens);
	
	tree::ParseTree* tree = parser.start ();
	
	std::cout << tree->toStringTree (&parser, true) << '\n';
}
