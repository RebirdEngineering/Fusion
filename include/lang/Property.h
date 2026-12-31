#ifndef _LANG_PROPERTY_H
#define _LANG_PROPERTY_H

#include <lang/FastDelegate.h>
#include <lang/Event.h>

namespace lang
{

template <class T> struct ValueAccessorModifier //15
{
public:
	ValueAccessorModifier(); // : m_value(0) {} //18 | Never seen.
	ValueAccessorModifier(const T& value) : m_value(value) {} //19
	void set(const T& value) { m_value = value; } //20
	const T& get() const { return m_value; } //21

protected:
	T m_value; //24
};

template <class T, class Storage = ValueAccessorModifier<T>> class Property //37
{
public:
	//static const event::SourcedEvent<void(Property&, const std::string&)> CHANGED; //41 | TODO

	Property(); // : m_value(), m_attached(false), m_setFunction(0) {} //44 | Never seen.

	~Property(); //46 | Never seen.
	//{}

	Property(const T& value) : m_value(value), m_attached(false), m_setFunction() //49
	{}

	const T& get() const //52
	{
		return m_value.get();
	}

	void set(const T& value) //58
	{
		if (m_attached && value != m_value.get())
			m_value.set(value);
	}

	Property& operator=(const T& value); // { return } //64 | Never seen.

	operator const T& () const //67
	{
		return get();
	}

	void setFunction(const FastDelegate<void(Property&)>& setFunction); //{ m_setFunction = setFunction; } //70

	void attach() //76
	{
		//assert(!(m_flags & ATTACHED)) //178 in RCS | Newer revision.
		m_attached = true;
	}

	void detach() //82
	{
		m_attached = false;
	}

	Ptr<event::Link> listen(const FastDelegate<void(Property&, const T&)>&); //88

	bool setFunctionSet(const lang::FastDelegate<void(Property&)>& set) { m_setFunction = set; } //93 | Never seen.

private:
	Storage m_value; //96
	bool m_attached; //97
	FastDelegate<void (T)&> m_setFunction;
};

}

#endif