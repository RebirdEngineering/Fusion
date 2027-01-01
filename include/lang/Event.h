#ifndef _LANG_EVENT_H
#define _LANG_EVENT_H

#include <lang/Object.h>
#include <lang/detail/Event.h>
#include <lang/Property.h>
//#include <lang/ScopeExit.h>
#include <functional>

namespace lang
{
    template <class T, class Storage> //Piece of work
    class Property;

    namespace event //10
    {
        typedef int event_id_t; //31

        template <class Signature> struct Event //40
        {
        public:
            Event() : m_id(detail::getNextID()) {}  //42
            bool operator<(const Event& rhs) const { return m_id < rhs.m_id; } //43

            event_id_t id() { return m_id; } //45

        private:
            event_id_t m_id; //48
        };

        template <class Signature> struct SourcedEvent //71
        {
            SourcedEvent() : m_id(detail::getNextID()), m_source(0) {} //73

            bool operator<(const SourcedEvent& rhs) const; //75 | Never seen on iOS (TODO)
            /*{
                return m_id == rhs.m_id ?
                    m_source < rhs.m_source : m_id < rhs.m_id;
            }*/

            template <class T> SourcedEvent operator()(const SourcedEvent&, const Property<T>&) const; //{ return *this; }; //81 | Never seen on iOS (TODO)

        private:
            event_id_t m_id; //84
            const void* m_source; //85 | Correct?
        };

        namespace detail
        {
            enum CallState { Idle, Active, Dirty }; //98

            template <class Signature> struct StorageState //101
            {
            public:
                StorageState() : listeners(0), state(Idle) {} //103
                std::vector<P(EventHandle<Signature>)> listeners; //104
                CallState state; //105
            };

            template <class EventType, class Signature> StorageState<Signature>* getStorage(const Event<Signature>& e, bool create) //109
            {
                typedef std::map<Event<Signature>, StorageState<Signature>> Storage; //111
                static Storage storage; //112

                if (create)
                    return &storage[e];

                Storage::iterator it = storage.find(e); //119
                if (it != storage.end())
                    return &it->second;

                return 0;
            }
        }

        class Link : //144
            public Object
        {
        public:
            enum Status //148
            {
                CONNECTED,
                DISCONNECTED,
                DESTRUCTED,
            };

            ~Link(); //156

            void connect(); //163

            void disconnect(); //169

            Status status() const //174
            {
                return m_status;
            }

            Link(const std::function<Status(Link*, Status)>& func); //180

        private:
            std::function<Status(Link*, Status)> m_changeStatus; //185
            Status m_status; //186

            Link(const Link&); //188
            Link& operator=(const Link&); //189
        };

        template <class EventType, class Signature, class F> P(Link) listen(const Event<Signature>& e, const F& func) //196
        {
            detail::StorageState<Signature> storage = detail::getStorage<EventType, Signature>(e, true); //198
            auto statusChange; //199 //Status operator(Link* link, Status newstatus);
            
            //203
            
            //::iterator it //208
        
            Link* link; //224
            link->connect(); //225
        
            return link;
        }

        /*#define EVENT_CALLBACK(event, ...) \ //TODO
        auto* storage = detail::getStorage(event, false); \
        if (event_storage) \
        { \
            storage->state = detail::Active; \
            auto& listeners = storage->listeners; \
            const std::size_t count = listeners.size(); \
            ScopeExit<void<...>> _scopeExit; \
            for (std::size_t i = 0; i < count; i++) \
            { \
                if (listeners[i]->isActive()) \
                    listeners[i]->callback(std::function<void()>(signature)); \
            } \
                \
                    if (storage->state == detail::Dirty) \
                    { \
                        listeners.erase(std::remove(listeners.begin(), listeners.end(), 0), listeners.end()); \
                    } \
                        storage->state = detail::Idle; \
        }
        #undef EVENT_CALLBACK*/

        template <class EventType, class Signature> void call(const Event<Signature>& e) //260
        {
            //262 | assert(storage->state == detail::Idle && "recursive call to event"); //262 (RCSSDK debug)
        }

        template <class EventType, class Signature, class A1> void call(const Event<Signature>& e, A1 a1) //267
        {
            //EVENT_CALLBACK(e, a1); //detail::StorageState<Signature>* storage = detail::getStorage(e, false); //269 | size_t i [] it .begin() scopeExit count listeners
        }

        template <class EventType, class Signature, class A1, class A2> void call(const Event<Signature>& e, A1 a1, A2 a2) //274
        {
           //size_t i //it; //276
        }

        template <class EventType, class Signature, class A1, class A2, class A3> void call(const Event<Signature>& e, A1 a1, A2 a2, A3 a3) //281
        {
            //detail::StorageState<Signature> storage = detail::getStorage(e, false), const long unsigned int count = 0, _scopeExit_283, std::vector<Ptr<event::detail::EventHandle>>; //283
        }

        template <class EventType, class Signature, class A1, class A2, class A3, class A4> void call(const Event<Signature>& e, A1 a1, A2 a2, A3 a3, A4 a4) //288
        {
            //detail::StorageState<Signature> storage = detail::getStorage(e, false); //290 size_t i?
        }

        template <class EventType, class Signature> void post(Event<Signature> e) //315
        {
            detail::addQueue(0.0f, std::function<void()>( //317
                [e] {
                    e();
                }));
        }

        template <class EventType, class Signature, class A1> void post(const Event<Signature>& e, A1 a1) //322
        {
            detail::addQueue(0.0f, std::function<void()>( //324
                [e, a1] {
                    e(a1);
                }));
        }

        template <class EventType, class Signature, class A1, class A2> void post(const Event<Signature>& e, A1 a1, A2 a2) //329
        {
            detail::addQueue(0.0f, std::function<void()>( //331
                [e, a1, a2] {
                    e(a1, a2);
                }));
        }

        template <class EventType, class Signature, class A1, class A2, class A3> void post(const Event<Signature>& e, A1 a1, A2 a2, A3 a3) //336
        {
            detail::addQueue(0.0f, std::function<void()>( //338
                [e, a1, a2, a3] {
                    e(a1, a2, a3);
                }));
        }

        template <class EventType, class Signature, class A1, class A2, class A3, class A4> void post(const Event<Signature>& e, A1 a1, A2 a2, A3 a3, A4 a4) //343
        {
            detail::addQueue(0.0f, std::function<void()>( //345
                [e, a1, a2, a3, a4] {
                    e(a1, a2, a3, a4);
                }));
        }

        template <class EventType, class Signature, class A1, class A2, class A3, class A4, class A5> void post(const Event<Signature>& e, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5) //Never seen.
        {

        }

        template <class EventType, class Signature, class A1, class A2, class A3, class A4, class A5, class A6> void post(const Event<Signature>& e, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6) //Never seen.
        {

        }

        template <class EventType, class Signature, class A1, class A2, class A3, class A4, class A5, class A6, class A7> void post(const Event<Signature>& e, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5, A6 a6, A7 a7) //Never seen.
        {

        }

        template <class EventType, class Signature> void postDelay(float delay, const Event<Signature>& e) //368
        {
            detail::addQueue(delay, std::function<void()>([e] { //370
                e();
                }));
        }

        template <class EventType, class Signature, class A1> void postDelay(float delay, const Event<Signature>& e, A1 a1) //375
        {
            detail::addQueue(delay, std::function<void()>([e, a1] { //377
                e();
                }));
        }
    }
}

#endif //_LANG_EVENT_H