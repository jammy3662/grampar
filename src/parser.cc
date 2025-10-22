#include <antlr4-runtime/antlr4-runtime.h>

#include "../gen/gramparLexer.h"
#include "../gen/gramparParser.h"

#include "parser.hh"
#include "builder.hh"
#include "partree.hh"

#include <fstream>
#include <cstring>
#include <string>

namespace Grampar {

void Parser::Parse (FILE* file, Getter get, Ungetter unget)
{
	// For each token taken from the input,
	// follow exactly one edge of the parse tree
	// until end of input. The "decision" made
	// for each token has O(n) (linear) worse-case
	// time complexity.
}

// simple wrapper that attempts to
// produce a file pointer for you
void Parser::Parse (char* filepath, Getter get, Ungetter unget)
{
	FILE* file = fopen (filepath, "r");
	
	if (no file)
	{ 
		fprintf (stderr, "Couldn't find '%s'\n");
		return;
	}
	
	Parse (file, get, unget);
}

void Parser::callback (char* rule, fast idx, Callback fn)
{
	typedef std::map <fast, Callback>
	RuleMap;
	
	typedef std::map <std::string, RuleMap>
	Map;
	
	Map* map;
	
	if (no callback_map)
		map = new Map;
	else
		map = (Map*) callback_map;
	
	auto name = std::string (rule);
	
	(*map) [name] [idx] = fn;
}

bool operator < (Token L, Token R)
{ return L.id < R.id; }

Partree<Token> BuildPartree (Grammar);

using namespace antlr4;

// this is running the ANTLR4 parser on the grammar file,
// and has no effect on the parser produced by grampar
void Parser::Load (char* filename)
{
	std::ifstream file;
	file.open (filename, std::ios_base::in);
	
	if (not file.is_open ())
	{
		fprintf (stderr, "File '%s' did not open\n", filename);
		throw file;
	}
	
	// -----------------------------------
	// Use ANTLR to parse the grammar file
	// into a generalized representation
	
	Grammar grammar;
	{
		ANTLRInputStream stream;
		stream.load (file);
		
		gramparLexer scanner (& stream);
		CommonTokenStream tokens (& scanner);
		gramparParser parser (&tokens);
		
		tree::ParseTree* tree = parser.start ();
		
		std::cout << tree->toStringTree (& parser, true) << '\n';
		
		// Translate ANTLR's generated parse tree into
		// native API structures
		grammar = Builder::ReadGrammar (tree);
	}
	
	// ---------------------------------------
	// After the grammar is decoded, construct
	// a 1:1 parse tree
	
	parse_tree = new Partree <Token>;
	*((Partree <Token>*) parse_tree) = BuildPartree (grammar);
	
	// The parser is now "ready" to accept an input stream.
}

// simple wrapper for loading a precompiled grammar
void Parser::Load (void* language)
{
	parse_tree = language;
}

bool operator < (Pattern L, Pattern R)
{
	if (L.kind isnt R.kind)
		
		return L.kind < R.kind;
	
	if (L.kind is Pattern::TOKEN)
		
		return L.token.id < R.token.id;
	
	if (L.kind is Pattern::RULE)
		
		return strcmp (L.name, R.name) < 0;
	
	return L.id < R.id;
}

Partree<Token> BuildPartree (Grammar grammar)
{
	// Traverse the grammar and build a prefix tree
	// of patterns. The point is to dedeuplicate
	// overlapping paths where they contextually encode
	// the same state. Without this structure, the 
	// resulting parse tree would contain vast sections
	// of redundant subtrees.
	//
	
	Gramtree abstract_tree;
	
	for (int i = 0; i < grammar.definitions.size(); ++i)
	{
		auto rule = grammar.definitions [i];
		
		Handle handle = {rule.name, i+1};
		
		abstract_tree.insert (rule, handle);
	}
	
	// Prefixes are deduplicated by the prefix
	// tree structure, now perform suffix
	// deduplication by collapsing states with
	// identical edges.
	//
	abstract_tree.deduplicate ();
}

}
