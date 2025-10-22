#ifndef OPTIONAL_H
#define OPTIONAL_H

#include "ints.hh"

template <typename T>
struct opt
{
	T value;
	byte valid;
	
	opt () = default;
	opt (T Value) { value = Value, valid = true; }
	
	bool operator ! () const
	{ return not valid; }
	
	operator T& () const
	{ return value; }
};

#endif
