#include <io/PathName.h>
#include <gr/Context.h> 
#include <gr/GraphicsException.h>
#include <lang/System.h>
#include <framework/App.h>
#include <pf/TextInput.h>
#include <framework/StdoutLogger.h>

using namespace framework;
using namespace io;
using namespace gr;
using namespace lang;
using namespace pf;

void initializeRemotes() //ABC 4.0.0 Roku 8DD38
{
	LANG_LOG_WARNING("Framework", "No connected remotes detected, defaulting to remote #0"); //291
}

main()
{
	try
	{
		//?
		throw Exception(Format("Unable to create persistent directory (errno:{0})"));
		//?
	}

	catch (Exception e)
	{
		LANG_LOG_ERROR("Framework", "Caught runtime exception: %s", e.what()); //360
	}

	catch (...)
	{
		LANG_LOG_ERROR("Framework", "Unrecognized fatal exception caught from main"); //365
	}
}