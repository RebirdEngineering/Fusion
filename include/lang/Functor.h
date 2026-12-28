#ifndef _LANG_FUNCTOR_H
#define _LANG_FUNCTOR_H

#include <lang/pp.h>

BEGIN_NAMESPACE(lang)

class FuncBase //6
{
public:
    virtual void operator()() = 0; //9
    virtual FuncBase* clone() = 0; //10
    virtual ~FuncBase(); //11
};

template <class R, class B1&, class A1> void callFunc(R *(f)(B1), A1& a1) //25
{
    f(a1);
}

template <class R, class T, class I> void callFunc(R (T::*f)(), I* inst) //98
{
    inst->*f()();
}

template <class R, class T, class I, class B1, class A1> void callFunc(R (T::*f)(B1), I inst, A1& a1) //107
{
    inst->*f(a1);
}

template <class R, class T, class I, class B1, class B2, class A1, class A2> void callFunc(R(T::* f)(B1, B2), I inst, A1 a1, A2 a2) //116
{
    inst->*f(a1, a2);
}

template <class R, class T, class I, class B1, class B2, class B3, class A1, class A2, class A3> void callFunc(R(T::* f)(B1, B2, B3), I inst, A1 a1, A2 a2, A3 a3) //125
{
    inst->*f(a1, a2, a3);
}

template <class R, class T, class I, class B1, class B2, class B3, class B4, class A1, class A2, class A3, class A4> void callFunc(R(T::* f)(B1, B2, B3, B4), I inst, A1 a1, A2 a2, A3 a3, A4 a4) //134
{
    inst->*f(a1, a2, a3, a4);
}

template <class R, class T, class I, class B1, class B2, class B3, class B4, class B5, class A1, class A2, class A3, class A4, class A5> void callFunc(R(T::* f)(B1, B2, B3, B4, B5), I inst, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5) //Never seen in ABS 4.1.0 but according to line numbers these likely remained.
{
    inst->*f(a1, a2, a3, a4, a5);
}

template <class R, class T, class I, class B1, class B2, class B3, class B4, class B5, class B6, class A1, class A2, class A3, class A4, class A5, class A6> void callFunc(R(T::* f)(B1, B2, B3, B4, B5, B6), I inst, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6) //Never seen in ABS 4.1.0 but according to line numbers these likely remained.
{
    inst->*f(a1, a2, a3, a4, a5, a6);
}

template <class R, class T, class I, class B1, class B2, class B3, class B4, class B5, class B6, class B7, class A1, class A2, class A3, class A4, class A5, class A6, class A7> void callFunc(R(T::* f)(B1, B2, B3, B4, B5, B6, B7), I inst, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7) //Never seen in ABS 4.1.0 but according to line numbers these likely remained.
{
    inst->*f(a1, a2, a3, a4, a5, a6, a7);
}

template <class R, class F, class A1> class Func1 : public FuncBase //282
{
public:
    Func1(R f, A1 a1) : f(f), a1(a1); //285

    void call() { callFunc(f, *a1); } //287
    void operator()() { call(); } //288
    FuncBase* clone() { return new Func1(*this) } //289

private:
    F* f; //292 | Function
    A1* a1; //293 | Class
};

template <class R, class F, class A1, class A2> class Func2 : public FuncBase //298
{
public:
    Func2(R f, A1 a1, A2 a2) : f(f), a1(a1), a2(a2) {} //301

    void call() { callFunc(f, a1, a2); } //303
    void operator()() { call(); } //304
    FuncBase* clone() { return new Func2(*this); } //305 | Correct?

private:
    F* f; //308 | Function.
    A1* a1; //309 | Class.
    A2* a2; //310 | Parameters.
};

template <class R, class F, class A1, class A2, class A3> class Func3 : public FuncBase //315
{
public:
    Func3(R f, A1 a1, A2 a2, A3 a3) : f(f), a1(a1), a2(a2), a3(a3) {} //318

    void call() { callFunc(f, a1, a2, a3); } //321
    void operator()() { call(); } //322
    FuncBase* clone() { return new Func3(*this); } //323 | Correct?

private:
    F* f; //326
    A1* a1; //327
    A2* a2; //328
    A3* a3; //329
};

template <class R, class F, class A1, class A2, class A3, class A4> class Func4 : public FuncBase //334
{
public:
    Func4(R f, A1 a1, A2 a2, A3 a3, A4 a4) : f(f), a1(a1), a2(a2), a3(a3), a4(a4) {} //337

    void call() { callFunc(f, a1, a2, a3, a4); } //379
    void operator()() { call(); } //380
    FuncBase* clone() { return new Func4(*this); } //381 | Correct?

private:
    F* f; //345
    A1* a1; //346
    A2* a2; //347
    A3* a3; //348
    A4* a4; //349
};

template <class R, class F, class A1, class A2, class A3, class A4, class A5> class Func5 : public FuncBase //354
{
public:
    Func5(R f, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5) : f(f), a1(a1), a2(a2), a3(a3), a4(a4), a5(a5) {} //357

    void call() { callFunc(f, a1, a2, a3, a4, a5); } //360
    void operator()() { call(); } //361
    FuncBase* clone() { return new Func5(*this); } //362 | Correct?

private:
    F* f; //365
    A1* a1; //366
    A2* a2; //367
    A3* a3; //368
    A4* a4; //369
    A5* a5; //370
};

template <class R, class F, class A1, class A2, class A3, class A4, class A5, class A6> class Func6 : public FuncBase //Not seen in 4.1.0.
{
public:
    Func6(R f, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6) : f(f), a1(a1), a2(a2), a3(a3), a4(a4), a5(a5), a6(a6) {}

    void call() { callFunc(f, a1, a2, a3, a4, a5, a6); }
    void operator()() { call(); }
    FuncBase* clone() { return new Func6(*this); } //Correct?

private:
    F* f;
    A1* a1;
    A2* a2;
    A3* a3;
    A4* a4;
    A5* a5;
    A6* a6;
};

template <class R, class F, class A1, class A2, class A3, class A4, class A5, class A6, class A7> class Func7 : public FuncBase //Not seen in 4.1.0.
{
public:
    Func7(R f, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6) : f(f), a1(a1), a2(a2), a3(a3), a4(a4), a5(a5), a6(a6), a7(a7) {}

    void call() { callFunc(f, a1, a2, a3, a4, a5, a6, a7); }
    void operator()() { call(); }
    FuncBase* clone() { return new Func7(*this); } //Correct?

private:
    F* f;
    A1* a1;
    A2* a2;
    A3* a3;
    A4* a4;
    A5* a5;
    A6* a6;
    A7* a7;
};

class Functor //467
{
private:
    template <class R, class F> void invoke(F f) //470?
    {
        f();
    }
public:
    template <class F> Functor(F f) //479?
    {
        m_func = f;
    }

    Functor(); //488

    template <class R, class B1, class A1> Functor(R* (f)(B1), A1 a1); //502?
    
    template <class R, class T, class I> Functor(R(T::* f)(), I inst); //567?
    //{
    //    if (inst)
    //    {
    //        callFunc(f, I);
    //    }
    //}
    
    template <class R, class T, class I, class B1, class A1> Functor(R(T::* f)(B1), I inst, A1 a1); //575?
    
    template <class R, class T, class I, class B1, class B2, class A1, class A2> Functor(R(T::* f)(B1, B2), I inst, A1 a1, A2 a2); //583?
    
    template <class R, class T, class I, class B1, class B2, class B3, class A1, class A2, class A3> Functor(R(T::* f)(B1, B2, B3), I inst, A1 a1, A2 a2, A3 a3); //591?
    
    template <class R, class T, class I, class B1, class B2, class B3, class B4, class A1, class A2, class A3, class A4> Functor(R(T::* f)(B1, B2, B3, B4), I inst, A1 a1, A2 a2, A3 a3, A4 a4); //599?
    
    template <class R, class T, class I, class B1, class B2, class B3, class B4, class B5, class A1, class A2, class A3, class A4, class A5> Functor(R(T::* f)(B1, B2, B3, B4, B5), I inst, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5); //607?

    template <class R, class T, class I, class B1, class B2, class B3, class B4, class B5, class B6, class A1, class A2, class A3, class A4, class A5, class A6> Functor(R(T::* f)(B1, B2, B3, B4, B5), I inst, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6); //Never seen in ABS 4.1.0 but according to line numbers these likely remained.

    template <class R, class T, class I, class B1, class B2, class B3, class B4, class B5, class B6, class B7, class A1, class A2, class A3, class A4, class A5, class A6, class A7> Functor(R(T::* f)(B1, B2, B3, B4, B5), I inst, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7); //Never seen in ABS 4.1.0 but according to line numbers these likely remained.

    ~Functor() //638
    {
        delete m_func;
    }

    void operator()() //642
    {
        if (m_func != 0)
            m_func->operator()();
    }

    Functor(const Functor& other) //647
    {
        m_func = other.m_func->clone(); //649
    }

    Functor& operator=(const Functor& other) //652 | Unknown use and var.
    {
        *this = other;
    }

private:
    FuncBase* m_func; //664
};

END_NAMESPACE()

#endif