#ifndef GRAMMAR_H
#define GRAMMAR_H

#include <unordered_map>
#include <string>
#include <functional>
#include <deque>

namespace Grampar {

// TODO (figure out how to integrate the lexer/scanner)
struct Token;

struct Grammar
{
	struct Pattern;
	
	// Productions are nothing more than a junction
	// between alternative patterns or sequences
	struct Production
	{
		std::deque <Pattern>* options;
	};
	
	struct Pattern
	{
		enum { TOKEN, SEQUENCE, PRODUCTION, RULE, WILDCARD } kind;
		
		typedef std::deque <Pattern>*
		Sequence;
		
		bool multiple;
		bool optional;
		char* name;
		
		union
		{
			Token* token; // single token
			Sequence sequence; // multiple subpatterns
			Production production; // junction of many patterns
			char* rule_name; // production defined by name
		};
	};
	
	// All named patterns count as rules
	// They're identical to any other pattern
	std::unordered_map <std::string, Pattern>*
	rules;
	
	Pattern root;
};

typedef Grammar::Pattern Pattern;

}
#endif
