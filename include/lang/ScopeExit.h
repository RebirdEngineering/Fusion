#ifndef _LANG_SCOPEEXIT_H
#define _LANG_SCOPEEXIT_H

#include <lang/Property.h>

BEGIN_NAMESPACE(lang) //7

template <class F> struct ScopeExit //11 | Lambda at line 290?
{
public:
	F f; //13
	bool active; //14

	ScopeExit(const F& func) //16
	{
		f = std::move(func);
		active = true;
	}

	//ScopeExit(F f) //22
	//{
	//
	//
	//}
	//
	//ScopeExit(F f) //28
	//{
	//
	//
	//
	//}

	ScopeExit operator=(F&& func) //35
	{
		other.active = false;
	}

	~ScopeExit() //42
	{
		if (active)
		{
			f(); //46
		}
	}

private:
	ScopeExit(const F&); //51
	ScopeExit& operator=(const F&); //52
};

}

#endif