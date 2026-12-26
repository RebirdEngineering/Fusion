#ifndef _LANG_LOG_H
#define _LANG_LOG_H

#include <lang/LogListener.h>

namespace lang
{

namespace log
{

#define LANG_LOG_PRIORITY_AUDIT   0 //Never seen?
#define LANG_LOG_PRIORITY_ERROR   1
#define LANG_LOG_PRIORITY_WARNING    2
#define LANG_LOG_PRIORITY_INFO    3
#define LANG_LOG_PRIORITY_DEBUG   4
#define LANG_LOG_PRIORITY_VERBOSE 5

void log(const std::string& tag, const char* file, const char* function, int line, int priority, const char* message, ...); //Unofficial?
void logInternal(const std::string& tag, const char* file, const char* function, int line, int priority, const char* message, va_list args);

namespace
{
	std::string stringify(const char* fmt, va_list args);
}

void addListener(Listener* listener);
void removeListener(Listener* listener);
const char* priorityToString(int prio); //Unofficial?

//const std::string& tag, const char* file, const char* function, int line, int priority, const char* message, ...

}

namespace analytics
{

	void log(const std::string& eventname, const std::map<std::string, std::string>& params);
	void addListener(Listener* listener);
	void removeListener(Listener* listener);
	void logCommon(const std::map<std::string, std::string>& params); //Not on iOS.

}

}

#define LANG_LOG_AUDIT(tag, message, ...) lang::log::log(tag, __FILE__, __func__, __LINE__, LANG_LOG_PRIORITY_AUDIT, message, ##__VA_ARGS__) //Assuming unstripped in retail, but we never seen it anywhere.
#define LANG_LOG_ERROR(tag, message, ...) lang::log::log(tag, __FILE__, __func__, __LINE__, LANG_LOG_PRIORITY_ERROR, message, ##__VA_ARGS__)
#define LANG_LOG_WARNING(tag, message, ...) lang::log::log(tag, __FILE__, __func__, __LINE__, LANG_LOG_PRIORITY_WARNING, message, ##__VA_ARGS__)

#ifdef _DEBUG //Log only on Debug
#define LANG_LOG_INFO(tag, message, ...) lang::log::log(tag, __FILE__, __func__, __LINE__, LANG_LOG_PRIORITY_INFO, message, ##__VA_ARGS__) //CUSTOM, appears on OSX ABS 3.1.1
#define LANG_LOG_DEBUG(tag, message, ...) lang::log::log(tag, __FILE__, __func__, __LINE__, LANG_LOG_PRIORITY_DEBUG, message, ##__VA_ARGS__) //CUSTOM
#define LANG_LOG_VERBOSE(tag, message, ...) lang::log::log(tag, __FILE__, __func__, __LINE__, LANG_LOG_PRIORITY_VERBOSE, message, ##__VA_ARGS__) //CUSTOM
#else
#define LANG_LOG_INFO(tag, message, ...)
#define LANG_LOG_DEBUG(tag, message, ...) //CUSTOM
#define LANG_LOG_VERBOSE(tag, message, ...) //CUSTOM
#endif

#endif // !_LANG_LOG_H