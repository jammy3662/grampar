#ifndef TOKEN_HH
#define TOKEN_HH

#include "ints.hh"

namespace Grampar {

struct Location
{
	short line, column;
	char* source_file;
};

struct Token
{
	fast id;
	
	// multi-purpose token data registers
	char* text;
	longest int integer;
	double decimal;
	
	Location location;
};

}
#endif
