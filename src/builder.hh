#ifndef BUILDER_H
#define BUILDER_H

#include <antlr4-runtime/antlr4-runtime.h>
#include "../gen/gramparLexer.h"
#include "../gen/gramparVisitor.h"
#include "../gen/gramparBaseVisitor.h"

#include "grammar.hh"

namespace Grampar {

class Builder
{
public:
	
	static
	Grammar MakeGrammar (antlr4::tree::ParseTree*);
	
private:
	
	// Semantic table construction with ANTLR4 API
	// The visitor will populate a grammar with patterns recursively
	struct Visitor: public gramparBaseVisitor
	{
		Grammar grammar;
		
		antlrcpp::Any visitStart (gramparParser::StartContext*);
		antlrcpp::Any visitRuledef (gramparParser::RuledefContext*);
	};
};

}
#endif
