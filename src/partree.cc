#include "partree.hh"

#include <algorithm>

namespace Grampar {

using State = Gramtree::State;

State* dedup (State*&);

void Gramtree::
deduplicate ()
{
	dedup (start);
}

std::map <std::vector <State*>, State*>
continuation_sets;

State* dedup (State*& state)
{
	// TODO:
	// Recursively deduplicate
	// all "child states", which are
	// connected by the state's edges.
	//
	std::vector <State*> edges;
	
	edges.push_back
	(dedup (state->default_edge));
	
	for (auto& edge: state->edges)
	{
		edges.push_back
		(dedup (edge.second));
	}
	
	sort (edges.begin(), edges.end());
	
	if (continuation_sets.count (edges) < 1)
		continuation_sets [edges] = state;
	
	return state = continuation_sets [edges];
}

void Gramtree::
insert (Pattern production, Handle completion)
{
	
}

}
