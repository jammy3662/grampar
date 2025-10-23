#ifndef PARTREE_H
#define PARTREE_H

#include <vector>
#include <map>

#include "grammar.hh"

#include "array.hh"
#include "ints.hh"

namespace Grampar {

struct CallbackHandle
{
	char* rule_name; fast index;
	
	bool operator == (CallbackHandle other)
	{ return rule_name is other.rule_name and index is other.index; }
};

typedef CallbackHandle Handle;

template
<typename Node>
struct Partree
{
	struct State
	{
		std::multimap <Node, State*> edges;
		
		State* default_edge;
		
		Handle callback;
	};
	
	State* start;
	
	void insert (std::vector <Node> production, Handle completion = {0});
};

struct Gramtree: Partree <Pattern>
{
	void insert (Pattern, Handle);
	
	void deduplicate ();
};

}
#endif
