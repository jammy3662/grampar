#ifndef PATTERN_H
#define PATTERN_H

namespace Grampar	{

template <typename Token>

struct Pattern
{
	enum { TOKEN, RULE } kind;
	
	bool multiple;
	bool optional;
	
	struct Rule: std::vector <Pattern*> {}
	
	union
	{
		Token token;
		Rule rule;
	};
};

}
#endif
