#ifndef _AUDIO_AUDIOCONFIGURATION_H
#define _AUDIO_AUDIOCONFIGURATION_H

namespace audio
{

class AudioConfiguration //11
{
public:
	AudioConfiguration(int channels = 2, int bitsPerSample = 16, int samplesPerSound = 44100); //14

	int m_channels; //21
	int m_bitsPerSample; //22
	int m_samplesPerSecond; //23
};

}

#endif