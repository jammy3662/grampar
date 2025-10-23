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
	Grammar ReadGrammar (antlr4::tree::ParseTree* tree)
	{
		Visitor visitor;
		visitor.grammar = {};
		
		// Recursively construct a grammar using
		// the ANTLR parse tree.
		visitor.visit (tree);
		
		return visitor.grammar;
	}
	
private:
	
	// Semantic table construction with ANTLR4 API
	// The visitor will populate a grammar with patterns recursively
	struct Visitor: public gramparBaseVisitor
	{
		Grammar grammar;
		
		antlrcpp::Any visitStart(gramparParser::StartContext *ctx)
		{
			for (auto rule: ctx->rules())
			{
				Pattern pipe = visitPipe (rule->pipe ());
				
				grammar.rules [rule->RULE_NAME()->getText()] = pipe;
				
				grammar.definitions.push_back (pipe);
			}
		}
		
		antlrcpp::Any visitPipe(gramparParser::PipeContext *ctx);
		
		antlrcpp::Any visitProduction(gramparParser::ProductionContext *ctx);
		
		antlrcpp::Any visitPattern(gramparParser::PatternContext *ctx);
		
		antlrcpp::Any visitSubpattern(gramparParser::SubpatternContext *ctx)
		{
			// subpatterns are just a wrapper for
			// unnamed pipes (not attached to a rule)
			return visitPipe (ctx->pipe ());
		}
		
		antlrcpp::Any visitOptional(gramparParser::OptionalContext *ctx);
		
		antlrcpp::Any visitMultiple(gramparParser::MultipleContext *ctx);
		
		antlrcpp::Any visitAny(gramparParser::AnyContext *ctx);
	};
};

}
#endif
