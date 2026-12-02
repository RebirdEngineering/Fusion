#ifndef _LANG_UNIQUE_PTR_H
#define _LANG_UNIQUE_PTR_H

#include <lang/pp.h>

//Fusion's custom std::unique_ptr. Do we directly copy std's impl?
//https://en.cppreference.com/cpp/header/memory
//https://en.cppreference.com/cpp/memory/default_delete
//https://en.cppreference.com/cpp/memory/unique_ptr
//https://en.cppreference.com/cpp/algorithm/unique
//<memory>

namespace lang 
{
	namespace detail
	{
		template <class T> struct default_delete { //14
			void operator()(T* p) const //15
			{
				delete p;
				::operator delete(p);
			}
		};
	}

	template <class T, class Deleter> class unique_base //31 | Likely custom.
	{
	public:
		unique_base(T* pointer) : //38
			m_pointer(pointer) //40
		{}

		unique_base(T&& pointer);// : //42 | Unknown param. Correct param?
			//m_pointer(pointer)
		//{}

		~unique_base() //46
		{
			Deleter(m_pointer); //48
		}

		void swap(T& other) //51 | Unknown parameters. Guess? Not seen on iOS and RCSSDK.
		{
			*T = other;
			std::swap(m_pointer, other.m_pointer);
		}

		T& operator=(const T&& other) //58 | Unknown parameter.
		{
			if (*this != other)
				Deleter(other);

			return *this;
		}

		T* get() const //68
		{
			return m_pointer;
		}

		typedef T** safe_bool_t; //74

		operator T*() const; //77

		T* release() //82
		{
			*this = 0;
			return *this;
		}

		void reset(T* pointer) //89
		{
			Deleter(m_pointer);
			*this->m_pointer = pointer; //91
		}

	protected:
		unique_base(const T&); //96
		T& operator=(const T&); //97

		T* m_pointer; //99 | Is this supposed to be a typedef?
	};

	template <class T, class Deleter = detail::default_delete<T>> class unique_ptr : unique_base<T, Deleter> //110
	{
		using base = unique_base<T, Deleter>; //?

	public:
		unique_ptr() : base(0) //115
		{
		}

		explicit unique_ptr(T* pointer) //119
		{
			unique_base(pointer); //121
		}

		unique_ptr(T&&); //123 (?)

		T& operator=(const T&&) //127 | Unknown param.
		{
			if (this != p)
				return *this;
		}

		//unique_base::type operator*() const //133
		//{
		//	assert(this->m_pointer); //135 (RCSSDK)
		//	return *this;
		//}

		T* operator->() const //139
		{
			assert(this->m_pointer); //141 (RCSSDK)
			return *this;
		}

	private:
		unique_ptr(const T&); //146
		T& operator=(const T&); //147
	};
}

#endif