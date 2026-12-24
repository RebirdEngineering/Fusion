#include <lang/Log.h>
#include <lang/String.h>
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

	std::string stringify(const char* fmt, va_list args) //43-56 | Correct? There is
	{
		s_data->mutex.lock(); //45

		if (vsnprintf(&s_data->buffer[0], s_data->buffer.size(), fmt, args) + 1 > 0) //47
		{
			return "encoding error"; //49
		}

		if (vsnprintf(&s_data->buffer[0], s_data->buffer.size(), fmt, args) + 1 > s_data->buffer.size()) //51
		{
			s_data->buffer.resize(vsnprintf(&s_data->buffer[0], s_data->buffer.size(), fmt, args) + 1); //52
			vsnprintf(&s_data->buffer[0], s_data->buffer.size(), fmt, args) + 1; //53
		}
		return std::string(s_data->buffer[0], vsnprintf(&s_data->buffer[0], s_data->buffer.size(), fmt, args)); //55
	}
}

void log(const std::string& tag, const char* file, const char* function, int line, int priority, const char* message, ...) //59-82 | Correct? | 4F2C50
{
	if (s_data) //61
	{
		Event entry; //63
		entry.timestamp = getTimestamp(); //64
		entry.filename = file;
		entry.line = line;
		entry.function = function;
		entry.priority = priority;
		entry.tag = tag; //69

		va_list args; //71
		va_start(args, message); //72
		entry.message = stringify(message, args); //73

		for (std::set<Listener*>::const_iterator it = s_data->listeners.begin(); it != s_data->listeners.end(); it++) //77
		{
			(*it)->onLogEvent(entry); //79
		}
	}
}

void logInternal(const std::string& tag, const char* file, const char* function, int line, int priority, const char* message, va_list args) //Not seen on iOS.
{
	if (s_data)
	{
		Event entry;
		entry.timestamp = getTimestamp();
		entry.filename = file;
		entry.function = function;
		entry.line = line;
		entry.priority = priority;
		entry.tag = tag;
		entry.message = stringify(message, args);

		if (!entry.message.empty() && entry.message.back() == '\n')
		{
			std::string::reverse_iterator it = entry.message.rbegin();
			if (*it == '\n')
			{
				entry.message.resize(entry.message.size() - 1);
			}
		}

		for (std::set<Listener*>::const_iterator it = s_data->listeners.begin(); it != s_data->listeners.end(); it++)
		{
			(*it)->onLogEvent(entry);
		}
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
		if (s_listeners)
		{
			Event entry; //155
			entry.timestamp = getTimestamp();
			std::set<Listener*>::const_iterator it = s_listeners->begin();
			while (it != s_listeners->end())
			{
				if (s_listeners != 0)
					s_listeners->insert(*it);
				it++;
			}
		}
	}

	void logCommon(const std::string& eventname, const std::map<std::string, std::string>& params) //TODO | Not on iOS.
	{
		if (!s_listeners)
			return;

		Event entry;
		entry.timestamp = getTimestamp();
		for (std::set<Listener*>::const_iterator it = s_listeners->begin(); it != s_listeners->end(); it++)
		{
			(*it)->onAnalyticsCommonParameters(entry);
		}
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