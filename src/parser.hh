#ifndef PARSER_H
#define PARSER_H

#include "token.hh"
#include "variant.hh"
#include "optional.hh"

namespace Grampar {

class Parser
{
private:
	
	// internal state machine representing
	// all possible parsing paths per token
	void* parse_tree = 0;
	
	void* callback_map = 0;
	
public:

	// User can choose to implement specific callbacks.
	// Specify the rule by name and the production by
	// its order, starting with 1 and ascending from
	// top to bottom. Callback 0 represents default
	// edges or, more intuitively, errors.
	//
	// Each callback receives the sequence of patterns
	// that was matched. A pattern can be one of the
	// following kinds:
	//
	// - individual Variant
	// - optional Variant
	// - array of Variants
	// - optional array of Variants
	//
	// A Variant can be either a Token, or a
	// production. For a production of a named rule,
	// the Variant is produced by the user callback,
	// if defined. Otherwise, the Variant is invalid.
	// User callbacks are responsible for returning
	// appropriate values from productions where needed.
	//
	// There could be a better system for this,
	// but it's not possible without compiler reflection.
	// Consequently, memory safety is dependent on the
	// user's self-consistency.
	//
	typedef Variant (* Callback) (Variant production[], fast length);
	
	void callback (char* rule_name, fast index, Callback);
	
	// Build a parser from a grammar (.grampar) file
	// ----------------------------------------------
	// In a future version, grampar will generate a
	// static grammar that can be loaded at compile time.
	// For now, the grammar must be read before parsing.
	//
	void Load (char* grammar_filename);
	
	// Load a precomputed grampar state tree
	//
	void Load (void* language);
	
	
	typedef Token (* Getter)();
	typedef void  (* Ungetter) (Token);
	//
	// Parse an input file
	//
	void Parse (char* filename, Getter get, Ungetter unget);
	void Parse (FILE*, Getter get, Ungetter unget);
};

}
#endif
