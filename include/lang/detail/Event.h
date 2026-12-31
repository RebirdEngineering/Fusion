#ifndef _LANG_DETAIL_EVENT_H
#define _LANG_DETAIL_EVENT_H

//#include <lang/Event.h>
#include <lang/Object.h>

namespace lang
{
    namespace event
    {
        class Link;

        namespace detail
        {
            template <class Signature> struct EventHandle : //33
                public Object
            {
            public:
                template <class Signature, class F> EventHandle(Link* link, F func) : //37
                    m_link(link),
                    m_func(func)
                {
                }

                ~EventHandle() //43
                {
                    if (isActive()) //45
                        destructLink(m_link); //46
                }

                bool isActive() const //49
                {
                    return m_link != 0;
                }

                void disable(); //54 | Never seen.
                /*{
                    m_link = 0;
                    m_func = 0;
                }*/

                Link* m_link; //60
                Signature m_func; //61

                //69 Link* rhs
            };
        }
    }
}

#endif  