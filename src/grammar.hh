#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <unordered_map>
#include <string>
#include <vector>

#include "ints.hh"
#include "token.hh"

namespace Grampar {

struct Grammar
{
	struct Pattern;
	
	// Productions are nothing more than a junction
	// between alternative patterns or sequences
	struct Nonterminal
	{
		typedef std::vector <Pattern> Production;
		
		std::vector <Production>* options;
	};
	
	struct Pattern
	{
		enum { TOKEN, WILDCARD, NONTERMINAL, RULE } kind;
		
		bool multiple;
		bool optional;
		char* name;
		fast id;
		
		typedef Nonterminal Nonterminal;
		
		union
		{
			Token token; // single token
			Nonterminal nonterminal;
			char* rule_name; // production defined by name
		};
	};
	
	// All named patterns count as rules
	// They're identical to any other pattern
	std::unordered_map <std::string, Pattern>*
	rules;
	
	std::vector <Pattern> definitions;
};

typedef Grammar::Pattern Pattern;

}
#endif
