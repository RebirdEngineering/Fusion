#include <pf/DrmV2.h>

using namespace lang;

namespace pf
{
	class DrmV2Impl : public Object //Not in ABS410 DWARF at all, it's likely there due to GameLua.h included the base header, assuming from TrilogyU.
	{
	public:
		DrmV2Impl()
		{
		}

		~DrmV2Impl()
		{
		}

		bool consumeKey(std::string key, std::string udid, bool* param3, bool* param4)
		{
			return false;
		}

		std::string getDeviceID()
		{
			return "";
		}

		bool areDeviceIDsEqual(const std::string& param1, const std::string& param2)
		{
			return false;
		}
	};

#include <pf/common/DrmV2.h> //TODO

}