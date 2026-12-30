#include "PCSound.h"

#include "../../common/utils/Utils.h"

PCSound::PCSound()
: m_Mute(false), m_bAlutInitialized(false)
{
	m_bAlutInitialized = (alutInit(0, NULL) == AL_TRUE);
}

PCSound::~PCSound()
{
	stop();
	if (m_bAlutInitialized)
	{
		alutExit();
		m_bAlutInitialized = false;
	}
}

void PCSound::start()
{
	if (!m_SoundUtil.empty())
		return;
	loadSounds();
}

void PCSound::stop()
{
	for (vector<SoundUtil>::iterator it = m_SoundUtil.begin(); it != m_SoundUtil.end(); ++it)
	{
		it->StopSound();
		it->Destroy();
	}
	m_SoundUtil.clear();
}

void PCSound::play(SoundID id)
{
	if(!m_Mute)
	{
		if(id < m_SoundUtil.size())
		{
			m_SoundUtil.at(id).PlaySound();
		}
		else
		{
			std::string s = "Cannot find sound file id to play: ";
			s.append(Utils::numberToString((const int)id));
			Logger::GetInstance()->printMsg(WARNING, s.c_str());
		}
	}
}


void PCSound::stopAllSounds()
{
	for(vector<SoundUtil>::iterator it = m_SoundUtil.begin(); it != m_SoundUtil.end(); ++it)
	{
		it->StopSound();
	}
}

void PCSound::stop(SoundID id)
{
	if(id < m_SoundUtil.size())
	{
		m_SoundUtil.at(id).StopSound();
	}
	else
	{
		std::string s = "Cannot find sound file id to stop: ";
		s.append(Utils::numberToString((const int)id));
		Logger::GetInstance()->printMsg(WARNING, s.c_str());
	}
}

void PCSound::pause(SoundID id)
{
	if (id < m_SoundUtil.size())
		m_SoundUtil.at(id).PauseSound();
}

void PCSound::mute()
{
	m_Mute = !m_Mute;
	if (m_Mute)
		stopAllSounds();
	alListenerf(AL_GAIN, m_Mute ? 0.0f : 1.0f);
}

void PCSound::loadSounds()
{
	const struct { const char* file; bool loop; } kSounds[] = {
		{ "data\\music.wav",   true  },
		{ "data\\bg1.wav",     true  },
		{ "data\\bg2.wav",     true  },
		{ "data\\bg3.wav",     true  },
		{ "data\\bg4.wav",     true  },
		{ "data\\bg5.wav",     true  },
		{ "data\\bg6.wav",     true  },
		{ "data\\efire.wav",   false },
		{ "data\\explosn.wav", false },
	};

	const size_t count = sizeof(kSounds) / sizeof(kSounds[0]);
	for (size_t i = 0; i < count; ++i)
	{
		SoundUtil sound;
		if (!sound.InitializeSound(kSounds[i].file, kSounds[i].loop))
		{
			std::string msg = "Could not load sound file ";
			msg.append(kSounds[i].file);
			Logger::GetInstance()->printMsg(WARNING, msg.c_str());
		}
		m_SoundUtil.push_back(sound);
	}
}