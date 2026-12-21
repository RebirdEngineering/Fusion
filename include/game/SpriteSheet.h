#ifndef _GAME_SPRITESHEET_H
#define _GAME_SPRITESHEET_H

#include <game/Sprite.h>
#include <io/InputStream.h>

namespace io //15
{
	class InputStream;
	class OutputStream;
	//enum FileFormat;
}

namespace gr
{
	class Image;
	class Context;
}

namespace game
{

class SpriteSheet : //25
	public lang::Object
{
public:
	SpriteSheet(); //32

	SpriteSheet(gr::Image* image); //38

	~SpriteSheet(); //43

	void loadImage(gr::Context* context, io::InputStream& in); //45
	void loadImage(gr::Context* context, const std::string& filename); //46

	void unload(); //51
	
	Sprite* createSprite(const std::string& id, int x, int y, int width, int height, int pivotX, int pivotY, Sprite::SourceRotation rotation = Sprite::ROTATION_NONE); //65
	
	void removeSprite(const std::string& id); //71 | Recover name from ABFM

	Sprite* getSprite(const std::string& id) const; //77

	gr::Image* getImage() const; //82

	int getWidth() const; //87

	int getHeight() const; //92

	const std::map<std::string, P(Sprite)>& getSprites() const; //97

private:
	std::string m_imagePath; //102
	P(gr::Image) m_image; //103
	std::map<std::string, P(Sprite)> m_sprites; //104
};

}

#endif