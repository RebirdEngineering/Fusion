#include <util/RegistryAccessor.h>
#include <io/AppDataInputStream.h>
#include <util/AES.h>
#include <io/AppDataOutputStream.h>
#include <lang/Log.h>

using namespace io;
using namespace lang;

//#define FUSION_REGISTRY_KEY 0x3A, 0x7D, 0x2E, 0x03, 0x79, 0xE6, 0x49, 0x85, 0xA0, 0x1F, 0xA8, 0x01, 0x04, 0xD5, 0xD7, 0x7D, 0xA1, 0xBC, 0x7A, 0xE7, 0x03, 0x63, 0x24, 0x8E, 0x7A, 0xC9, 0xC0, 0xAD, 0x5F, 0x46, 0x60, 0xEA | Unused.

namespace util
{
	namespace
	{
		inline std::vector<unsigned char> getKey() //13
		{
			std::vector<unsigned char> key; //15
			key[0] = 0x3A; //This is accurate but ugly
			key[1] = 0x7D;
			key[2] = 0x2E;
			key[3] = 0x03;
			key[4] = 0x79;
			key[5] = 0xE6;
			key[6] = 0x49;
			key[7] = 0x85;
			key[8] = 0xA0;
			key[9] = 0x1F;
			key[10] = 0xA8;
			key[11] = 0x01;
			key[12] = 0x04;
			key[13] = 0xD5;
			key[14] = 0xD7;
			key[15] = 0x7D;
			key[16] = 0xA1;
			key[17] = 0xBC;
			key[18] = 0x7A;
			key[19] = 0xE7;
			key[20] = 0x03;
			key[21] = 0x63;
			key[22] = 0x24;
			key[23] = 0x8E;
			key[24] = 0x7A;
			key[25] = 0xC9;
			key[26] = 0xC0;
			key[27] = 0xAD;
			key[28] = 0x5F;
			key[29] = 0x46;
			key[30] = 0x60;
			key[31] = 0xEA;
			return key;
		}

		static Mutex s_mutex; //51
		static JSON s_data; //52
		static int s_refs; //53
	}

RegistryAccessor::RegistryAccessor() :
	m_lock(s_mutex)
{
	try
	{
		if (s_refs++ <= 0) //61
		{
			s_data = JSON::object_type(); //67 | ?
	
			AppDataInputStream in("fusion.registry"); //69
	
			const std::vector<unsigned char>& encrypted = toVector(in); //72
	
			const std::vector<unsigned char>& key = getKey(); //78
	
			AES aes(key, AES::KEY_LENGTH_AUTODETECT, AES::PAD_MODE_FIPS81); //81
	
			std::vector<unsigned char> plain; //84 | (encrypted.begin(), encrypted.end()
			if (aes.decrypt(encrypted, plain)) //85
			{
				JSON json; //89
				json.parse(std::string(plain.begin(), plain.end())); //90
				s_data = json; //93
			}
			else
			{
				LANG_LOG_ERROR("", "Registry load failed because the file seems to be corrupted"); //99
			}
		}
	}
	
	catch (const JSON::JSONException& e) //103
	{
		LANG_LOG_ERROR("", "Registry load failed because the file seems to be corrupted"); //105
	}
	catch (const std::exception&) //107
	{
	}
}

RegistryAccessor::~RegistryAccessor()
{
	try
	{
		const std::string& data = s_data.toString(false); //116

		const std::vector<unsigned char> key = getKey(); //122

		AES aes(key, AES::KEY_LENGTH_AUTODETECT, AES::PAD_MODE_FIPS81); //125

		std::vector<unsigned char> plain(data.begin(), data.end()); //128
		std::vector<unsigned char> encrypted; //129
		aes.encrypt(plain, encrypted);
		AppDataOutputStream out("fusion.registry");
		if (!encrypted.empty()) //134
			out.write(encrypted.data(), encrypted.size()); //135
	}
	catch (std::exception& e) //137
	{
		LANG_LOG_ERROR("", "Registry flush failed", e.what()); //139
	}

	s_refs--; //142
}

JSON& RegistryAccessor::registry()
{
	return s_data; //147
}

}