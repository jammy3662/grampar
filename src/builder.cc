#include "builder.hh"

namespace Grampar {

using namespace antlr4;

Grammar Builder::ReadGrammar (tree::ParseTree* tree)
{
	Visitor visitor;
	visitor.grammar = {};
	visitor.visit (tree);
	
	return visitor.grammar;
}

antlrcpp::Any Builder::Visitor::visitStart (gramparParser::StartContext* context)
{
	Pattern& root = grammar.root;
	
	root.kind = Pattern::PRODUCTION;
	root.nonterminal.options = new std::vector <Pattern::Nonterminal::Production>;
	
	root.multiple = false;
	root.optional = false;
	
	for (auto ruledef: context->ruledef ())
	{
		auto rule = visitRuledef (ruledef).as <Pattern>();
		
		root.production.options->push_back (rule);
	}
	
	return grammar;
}

antlrcpp::Any Builder::Visitor::visitRuledef (gramparParser::RuledefContext* context)
{
	Pattern pattern;
	
	return pattern;
}

}
