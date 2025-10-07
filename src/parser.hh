#ifndef PARSER_H
#define PARSER_H

#include "grammar.hh"

#include "ints.hh"

namespace Grampar {

class Parser
{
private:
	
	// internal state machine representing
	// all possible parsing paths per token
	struct
	Partree* parse_tree = null;
	
public:
	
	// build a parser from a grammar (.grampar) file
	static
	Parser BuildFromGrammar (char* filename);
	
	// parse an input file
	// parser MUST be built first
	// with BuildFromGrammar
	void Parse (FILE* input);
};

}
#endif
