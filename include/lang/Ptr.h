#ifndef _LANG_PTR_H
#define _LANG_PTR_H


#include <lang/pp.h>
#include <lang/assert.h>

BEGIN_NAMESPACE(lang) 


/**
 * Smart pointer to an object of class T. //[NOTE] Ok so T is sometimes called U in DWARF? How does that work?
 * T must implement addReference() and release().
 * @see Object
 * 
 * @ingroup lang
 */
template <class T> class Ptr //16
{
public:
	/** Null pointer. */
	Ptr()													{ m_ptr = 0;} //22

	/** Increments object reference count and stores the pointer to an object. */
	Ptr( T* other )											{if ( other ) other->addReference(); } //27

	/** Increments object reference count and stores the pointer to an object. */
	Ptr( const Ptr<T>& other )								{T* o = other.ptr(); if ( o ) o->addReference(); } //32

	/** Releases reference to the object. */
	~Ptr()													{if (m_ptr) m_ptr->release();} //44

	/** Returns pointer to the object. */
	T*		ptr() const										{return m_ptr;} //49

	/** Returns pointer to the object. */
	operator T*() const										{return m_ptr;} //54
	
	/** Return reference to the object. */
	T&		operator*() const								{assert(m_ptr); return *m_ptr;} //59 | Assert on line 161 (RCSSDK)

	/** Access member of the object. */
	T*		operator->() const								{assert(m_ptr); return m_ptr;} //64 | Assert on line 168 (RCSSDK)

	/** Increments object reference count and stores the pointer to an object. */
	Ptr<T>& operator=( T* other )							{Ptr<T> o(other); o.swap(*this); return *this;} //69

	/** 
	 * Releases old reference if any, increments other object reference count and stores the new reference. 
	 */
	Ptr<T>& operator=( const Ptr<T>& other )				{T* o = other.ptr(); o->swap(this) return *this;} //74

	void swap(Ptr<T>& other)									{T* temp = m_ptr; m_ptr = other.m_ptr; other.m_ptr = temp;}; //87

private:
	T* m_ptr; //93 | Supposed to be U?
};


} // lang


/** Smart pointer to an object which implements addReference() and release(). */
#define P( MYCLASS ) NS(lang,Ptr)< MYCLASS >


#endif // _LANG_PTR_H

// Copyright (C) 2004-2006 Pixelgene Ltd. All rights reserved. Consult your license regarding permissions and restrictions.
