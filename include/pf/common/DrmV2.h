#ifndef _PF_COMMON_DRMV2_H
#define _PF_COMMON_DRMV2_H

//Includes and namespaces are redundant since we're including this file in the namespace

DrmV2::DrmV2()
{
}

DrmV2::~DrmV2()
{
}

bool DrmV2::consumeKey(std::string key, std::string udid, bool* param3, bool* param4)
{
	return m_impl->consumeKey(key, udid, param3, param4);
}

std::string DrmV2::getDeviceID()
{
	return m_impl->getDeviceID();
}

bool DrmV2::areDeviceIDsEqual(const std::string& localDeviceID, const std::string& deviceID)
{
	return m_impl->areDeviceIDsEqual(localDeviceID, deviceID);
}

#endif // !_PF_COMMON_DRMV2_H