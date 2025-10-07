#include <antlr4-runtime/antlr4-runtime.h>

#include "../gen/gramparLexer.h"
#include "../gen/gramparParser.h"

#include "parser.hh"
#include "builder.hh"

#include <fstream>

namespace Grampar {

using namespace antlr4;

Parser MakeParser (Grammar);

Parser Parser::BuildFromGrammar (char* filename)
{
	std::ifstream file;
	file.open (filename, std::ios_base::in);
	
	if (not file.is_open ())
	{
		fprintf (stderr, "File '%s' did not open\n", filename);
		throw file;
	}
	
	ANTLRInputStream stream;
	stream.load (file);
	
	gramparLexer scanner (& stream);
	CommonTokenStream tokens (& scanner);
	gramparParser parser (&tokens);
	
	tree::ParseTree* tree = parser.start ();
	
	std::cout << tree->toStringTree (& parser, true) << '\n';
	
	return MakeParser (Builder::MakeGrammar (tree));
}

struct Partree
{
	
};

}
