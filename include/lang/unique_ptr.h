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
			}
		};
	}

	template <class T, class Deleter> class unique_base //31 | Likely custom.
	{
	public:
		unique_base() : m_pointer(0) //34
		{
		}

		explicit unique_base(T* pointer) : m_pointer(pointer) //38
		{
		} //40

		unique_base(unique_base& other) : m_pointer(other.release()) //42 | Correct?
		{
		}

		~unique_base() //46
		{
			Deleter()(this->m_pointer); //48
		}

		void swap(unique_base& other) //51 | Unknown parameters. Guess? Not seen on iOS and RCSSDK.
		{
			//std::swap(m_pointer, other.m_pointer)
		}

		unique_base& operator=(unique_base&& other) //58 | Unknown parameter.
		{
			if (*this != other)
				*this = other.release();

			return *this;
		}

		T* get() const //68
		{
			return this->m_pointer;
		}

		typedef T* (*safe_bool_t)(const unique_base*); //74 | Correct?

		safe_bool_t operator*() const //77
		{
			return get();
		}

		T* release() //82
		{
			T* p = m_pointer;
			m_pointer = 0;
			return p;
		}

		void reset(T* pointer) //89
		{
			Deleter()(this->m_pointer);
			this->m_pointer = pointer; //91
		}

	protected:
		unique_base(const unique_base&); //96
		unique_base& operator=(const unique_base&); //97

		T* m_pointer; //99 | Is this supposed to be a typedef?
	};

	template <class T, class Deleter = detail::default_delete<T>> class unique_ptr : public unique_base<T, Deleter> //110
	{
	public:
		unique_ptr() : unique_base(0) //115
		{
		}

		explicit unique_ptr(T* pointer) : unique_base(pointer) //119
		{
		} //121

		unique_ptr(unique_ptr&& other) : m_pointer(other.release()) //123 | Unknown param.
		{
		}

		unique_ptr& operator=(const unique_ptr&& other) //127 | Unknown param.
		{
			*this = other;
			return *this;
		}

		safe_bool_t operator*() const //133 | Correct? return labelled as type?
		{
			assert(this->m_pointer); //135 (RCSSDK)
			return *this->m_pointer;
		}

		T* operator->() const //139
		{
			assert(this->m_pointer); //141 (RCSSDK)
			return this->m_pointer;
		}

	private:
		unique_ptr(const unique_ptr&); //146
		unique_ptr& operator=(const unique_ptr&); //147
	};
}

#endif