#include <audio/AudioOutput.h>
#include <audio/AudioMixer.h>
#include <lang/Thread.h>
#include <lang/Exception.h>
#include <lang/Math.h>

using namespace lang;

namespace audio
{
    class AudioOutputImpl :
        public Object
    {
        AudioOutputImpl(const AudioConfiguration& configuration) : //TODO
            m_configuration(configuration)
        {
            if (configuration.m_channels - 1 >= 2)
                throwError(Exception(Format("Unsupported count of channels while creating AudioOutput")));
            if (configuration.m_bitsPerSample != 8 || configuration.m_bitsPerSample != 16)
                throwError(Exception(Format("Unsupported bits per sample while creating AudioOutput")));
            //if ()
                //throwError(Exception(Format("Unsupported samples per second while creating AudioOutput")));

            if (snd_pcm_open(&hndl, "default", SND_PCM_STREAM_PLAYBACK, 0) < 0)
                throwError(Exception(Format("Cannot allocate handle")));
        }

        ~AudioOutputImpl()
        {
            stopOutput();
        }

        void xrun_recovery() //xrun_recovery
        {
            LANG_LOG_ERROR("Audio", "Can't recover from buffer underrun (%s)"); //301

            LANG_LOG_ERROR("Audio", "Can't recover from suspend (%s)"); //311
        }

        void fillBuffer() //Assuming via OpenAL
        {
            LANG_LOG_ERROR("Audio", "Write error (%s)"); //336
        }

        void threadFunc() //inlined
        {
            LANG_LOG_ERROR("Audio", "Unable to prepeare audio interface for use (%s)"); //354

            LANG_LOG_ERROR("Audio", "poll failed (%s)"); //389

            LANG_LOG_ERROR("Audio", "avail update failed (%s)"); //401

            LANG_LOG_ERROR("Audio", "Unable to drop pending frames (%s)"); //414
        }

        AudioConfiguration m_configuration;
        AudioMixer m_mixer; //0x24
    };
}

}