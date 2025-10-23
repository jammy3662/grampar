#ifndef VARIANT_HH
#define VARIANT_HH

struct Variant
{
	void* ptr;
	
	template <typename T>
	T operator = (T value)
	{
		if (ptr == 0) delete ptr;
		
		ptr = new T (value);
	}
	
	template <typename T>
	T operator ()()
	{
		return *((T*) ptr);
	}
};

#endif
