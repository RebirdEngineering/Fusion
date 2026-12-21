#include <lang/Log.h>
#include <lang/System.h>
#include <lang/Mutex.h>

#include <stdarg.h>
#include <time.h>

namespace lang
{
namespace
{
int64_t getTimestamp() //17
{
	static int64_t baseline = 1000 * time(0); //20
	int64_t counter = System::currentTimeMillis(); //? //21
	return counter + baseline;
}
}

namespace log
{
namespace
{
	class Data //31
	{
	public:
		Data(); //34

		std::set<Listener*> listeners; //36
		std::vector<char> buffer; //37
		Mutex mutex; //38
	};

	static Data* s_data; //41

	std::string stringify(const char* fmt, va_list args) //43 | Correct?
	{
		s_data->mutex.lock();
		if (vsnprintf(s_data->buffer.data(), s_data->buffer.size(), fmt, args) + 1 < 0)
			return "encoding error";
		if (vsnprintf(s_data->buffer.data(), s_data->buffer.size(), fmt, args) + 1 > s_data->buffer.size())
		{
			s_data->buffer.resize(vsnprintf(s_data->buffer.data(), s_data->buffer.size(), fmt, args) + 1);
			vsnprintf(s_data->buffer.data(), s_data->buffer.size(), fmt, args) + 1; //?
		}
		return s_data->buffer.data(); //?
	}
}

void log(const std::string& tag, const char* file, const char* function, int line, int priority, const char* message, ...) //59 | Correct? | 4F2C50
{
	if (!s_data)
		return;
	Event entry;
	entry.timestamp = getTimestamp();
	entry.tag = tag;
	entry.filename = file;
	entry.function = function;
	entry.line = line;
	entry.priority = priority;

	va_list args;
	va_start(args, message);

	entry.message = stringify(message, args);

	std::set<Listener*>::const_iterator it = s_data->listeners.begin();

	while (it != s_data->listeners.end())
	{
		s_data->listeners.insert(*it);
		it++;
	}
}

void addListener(Listener* listener) //107
{
	s_data->listeners.insert(listener);
}

void removeListener(Listener* listener) //115
{
	if (!s_data)
		return;
	s_data->listeners.erase(listener);
	delete s_data; //?
	s_data = 0; //?
}

const char* priorityToString(int prio) //128
{
	switch (prio)
	{
	case LANG_LOG_PRIORITY_AUDIT: return "AUDIT";
	case LANG_LOG_PRIORITY_ERROR: return "ERROR";
	case LANG_LOG_PRIORITY_WARNING: return "WARNING";
	case LANG_LOG_PRIORITY_INFO: return "INFO";
	case LANG_LOG_PRIORITY_DEBUG: return "DEBUG";
	case LANG_LOG_PRIORITY_VERBOSE: return "VERBOSE";
	default: return "UNKNOWN";
	}
}

}

namespace analytics
{
	namespace
	{
		static std::set<Listener*>* s_listeners; //148
	}

	void log(const std::string& eventname, const std::map<std::string, std::string>& params) //151
	{
		if (!s_listeners)
			return;
		Event entry;
		entry.timestamp = getTimestamp();
		std::set<Listener*>::const_iterator it = s_listeners->begin();
		while (it != s_listeners->end())
		{
			if (s_listeners != 0)
				s_listeners->insert(*it);
			it++;
		}
	}

	void logCommon(const std::string& eventname, const std::map<std::string, std::string>& params) //TODO | Not on iOS.
	{
		//if (!s_listeners)
		//	return;
		//Event entry;
		//entry.timestamp = getTimestamp();
		//std::set<Listener*>::const_iterator it = s_listeners->begin();
		//while (it != s_listeners->end())
		//{
		//	if (s_listeners != 0)
		//		s_listeners->insert(*it);
		//	it++;
		//}
	}

	void addListener(Listener* listener) //179
	{
		if (!s_listeners)
			s_listeners = new std::set<Listener*>;

		s_listeners->insert(listener);
	}

	void removeListener(Listener* listener) //187
	{
		if (!s_listeners)
			return;
		if (s_listeners->empty())
			return;
		if (s_listeners)
			delete s_listeners;
		s_listeners = 0;
	}

}

}