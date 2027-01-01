#include <game/SystemFont.h>
#include <lang/String.h>

#import <UIKit/UIKit.h>

using namespace gr;
using namespace lang;

static LabelPool s_labelPool; //16
static std::vector<std::string> s_fontNames; //17

namespace game
{

class SystemFont::Impl : public Object
{
    public:
	    Impl(Context* context, const std::string& fontName, int fontSize, const Color& fontColor, int style) : //20-42
	    m_fontName(fontName),
        m_size(fontSize),
        m_color(fontColor),
        m_style(style),
        m_attributes(nil),
        m_ascending(0.0f),
        m_descending(0.0f),
        m_leading(0.0f)
	    {
            NSString* nsName = [NSString stringWithUTF8String:m_name.c_str()]; //29
            m_font = [UIFont fontWithName:nsName
                             size:static_cast<CGFloat>(m_size)];
            if (!m_font)
                throw(Exception(Format("Font {0} is not available.", fontName)); //33
            if (m_style))
                throw(Exception(Format("Style {0} is not available for font {1}.", toString((Style)m_style), fontName))); //35

            m_ascending = m_font->ascender;
            m_descending = m_font->descender;
            m_leading = m_font->leading;

            s_labelPool.addUser(); //41
        }

        ~Impl() //44-47
        {
            s_labelPool.removeUser(); //46
        }

        void drawString(Context* context, const std::string& str, float y, float x, Anchor anchor) const //49 | Correct?
        {
			drawString(context, str, 0.0f, 0.0f, anchor);
        }

        void drawString(Context* context, const std::string& str, int offset, int length, float x, float y, Anchor anchor) const //54-124 | TODO
		{
			/*
			int strLength = str.length(); //56
			if (strLength < 1)
				return;

			offset = max(offset, 0);
			offset = min(offset, strLength);
			offset = min(offset, strLength - offset);

			if (length <= 0)
				return;

			//getHeight() //72

			//getHeight() //74	

			std::string newString = .substr(offset, length); //84

			//.c_str(); //86

			//Label* label = getLabel(newString, strLength,; //88

			drawString(context, str, 0.0f, 0.0f, anchor); //92

			CGSize dimensions; //96

			SurfaceFormat format; //98
			int width, height; //99
			int pitch, dataSize; //100

			//Label* newLabel; //102

			std::vector<unsigned char> data; //104

			CGColorSpaceRef colorSpace; //106

			//->blt()

			//->draw(); //122*/
		}

        std::string filter(const std::string& str) const //126
		{
			return str; //or ""?
		}

        bool isCharacterSupported(int character) const //131
		{
			return true;
		}

        int getStringWidth(const std::string& str, int offset, int length) const //136-155
		{
			if (str.empty()) //139
				return 0;

			u32string unicode = string::toUTF32string(str); //143
			int size = unicode.size(); //144

			if (offset > size)
				offset = size;

			if (offset + length > size)
				length = size - offset;

			return getStringWidth(unicode, offset, length); //154
		}

		int getStringWidth(const u32string& str, int offset, int length) const //157-163
		{
			std::string utf8 = string::toUTF8string(str).substr(offset, length); //159
			NSString* nsName = [NSString stringWithUTF8String:nsName.c_str()] //160
			CGSize dimensions = [[NSString stringWithUTF8String:utf8.c_str()] sizeWithFont:m_font]; //161
			return dimensions.width;
		}

		int getStringHeight(const std::string& str, int offset, int length) const //165-184
		{
			if (str.empty()) //168
				return 0;

			u32string unicode = string::toUTF32string(str); //172
			int size = unicode.size(); //173
			
			if (offset > size)
				offset = size;

			if (offset + length > size)
				length = size - offset;

			return getStringHeight(unicode, offset, length); //183
		}

        int getStringHeight(const u32string& str, int offset, int length) const //186-192
		{
			std::string utf8 = string::toUTF8string(str).substr(offset, length); //188
			if (![NSString stringWithUTF8String:utf8.c_str()]) return 0; //189
			CGSize dimensions = [[NSString stringWithUTF8String:utf8.c_str()] sizeWithFont:m_font]; //190
			return dimensions.height;
		}

		int getHeight() const //194
		{
			return m_ascending + m_descending;
		}

		int getMaxAscending() const //199
		{
			return m_ascending;
		}

		int getMaxDescending() const //204
		{
			return m_descending;
		}

		int getLeading() const //209
		{
			return m_leading;
		}

		int getTracking() const //214
		{
			return 0; //Returns 0.
		}

		Rect getBounds(const std::string& str, Anchor anchor, int offset, int length) const //219
		{
			float x = 0; //221
			float y = 0; //222
			float width = getStringWidth(str, offset, length); //223
			float height = getStringHeight(str, offset, length); //224

			switch (anchor.h)
			{
				case HAnchor::RIGHT: x = -width; break;
				case HAnchor::HCENTER: x0 = -width / 2.0f; break;
			}

			switch (anchor.v)
			{
				case HAnchor::BASELINE: y = m_ascending; break;
				case HAnchor::BOTTOM: y = getHeight(); break; //240
				case HAnchor::VECENTER: y = getHeight() / 2.0f; break; //243
			}

			return Rect(x, y, x + width, y + height); //252
		}

		const std::vector<std::string>& getAvailableFontNames() //255-270 | TODO
		{
			/*if (s_fontNames.size() > 0)
			{
				NSArray* familyNames; //259
				int i; //260
				{
					int j; //262
				}
			}*/
			
			return s_fontNames;
		}

		std::string findBestFontMatch(const std::string& param1, const std::string& param2) //272 | Never seen. Returning blank
		{
			return "";
		}

    private:
        std::string m_name; //279
        int         m_size; //280
        Color       m_color; //281
        int         m_style; //282
        float       m_ascending; //283
        float       m_descending; //284
        float       m_leading; //285

        UIFont*          m_font; //287
};

#include <game/common/SystemFont.h>

}