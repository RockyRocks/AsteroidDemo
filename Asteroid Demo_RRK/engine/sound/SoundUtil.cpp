#include "SoundUtil.h"
#include <cstring>

//ALfloat SoundUtil::m_ListenerPos[]={0.0,0.0,4.0};
ALfloat SoundUtil::m_ListenerPos[]={0.0,0.0,0.0};
ALfloat SoundUtil::m_ListenerVel[]={0.0,0.0,0.0};
ALfloat	SoundUtil::m_ListenerOri[]={0.0,0.0,1.0, 0.0,1.0,0.0};

ALfloat SoundUtil::m_SourcePos[]={ -2.0, 0.0, 0.0};
ALfloat SoundUtil::m_SourceVel[]={ 0.0, 0.0, 0.0};

SoundUtil::SoundUtil()
: m_SoundId(0),
  m_Buffer(0),
  m_Source(0),
  m_environment(0),
  m_Soundloop(AL_FALSE),
  m_SoundFileSize(0),
  m_SoundFreq(0),
  m_SoundFormat(0),
  m_SoundData(NULL),
  m_bSoundLoaded(false),
  m_bSoundPlaying(false)
{
	m_soundFileName[0] = '\0';
}

SoundUtil::~SoundUtil()
{
}

void SoundUtil::Destroy()
{
	if (m_bSoundLoaded)
	{
		if (m_Source != 0)
		{
			alSourceStop(m_Source);
			alDeleteSources(1, &m_Source);
			m_Source = 0;
		}
		if (m_Buffer != 0)
		{
			alDeleteBuffers(1, &m_Buffer);
			m_Buffer = 0;
		}
		m_bSoundLoaded = false;
		m_bSoundPlaying = false;
	}
}

bool SoundUtil::InitializeSound(const char *cFileName, bool loop)
{
	if (!cFileName)
		return false;
	sprintf_s(m_soundFileName, sizeof(m_soundFileName)/sizeof(char), "%s", cFileName);
	return CreateSound(loop);
}

bool SoundUtil::CreateSound(bool loop)
{
	ALfloat ListenerPos[]={0.0,0.0,4.0};
	ALfloat ListenerVel[]={0.0,0.0,0.0};
	ALfloat	ListenerOri[]={0.0,0.0,1.0, 0.0,1.0,0.0};

	ALfloat SourcePos[]={ -2.0, 0.0, 0.0};
	ALfloat SourceVel[]={ 0.0, 0.0, 0.0};

	alGetError(); // clear stale error state

	alListenerfv(AL_POSITION,ListenerPos);
	alListenerfv(AL_VELOCITY,ListenerVel);
	alListenerfv(AL_ORIENTATION,ListenerOri);
	
	if(alGetError() != AL_NO_ERROR) 
	{
		return false;
	}

	alGenBuffers(1, &m_Buffer);
	if(alGetError() != AL_NO_ERROR || m_Buffer == 0)
	{
		m_Buffer = 0;
		return false;
	}

	// Load the file
	m_SoundData = NULL;
	m_SoundFileSize = 0;
	alutLoadWAVFile((ALbyte *)m_soundFileName,&m_SoundFormat,&m_SoundData,
		&m_SoundFileSize,&m_SoundFreq,&m_Soundloop);
	if (m_SoundData == NULL || m_SoundFileSize <= 0)
	{
		alDeleteBuffers(1, &m_Buffer);
		m_Buffer = 0;
		return false;
	}
	alBufferData(m_Buffer,m_SoundFormat,m_SoundData,m_SoundFileSize,m_SoundFreq);
	alutUnloadWAV(m_SoundFormat,m_SoundData,m_SoundFileSize,m_SoundFreq);
	m_SoundData = NULL;

	if(alGetError() != AL_NO_ERROR) 
	{
		alDeleteBuffers(1, &m_Buffer);
		m_Buffer = 0;
		return false;
	}

	alGenSources(1, &m_Source);
	if(alGetError() != AL_NO_ERROR || m_Source == 0) 
	{
		alDeleteBuffers(1, &m_Buffer);
		m_Buffer = 0;
		m_Source = 0;
		return false;
	}

	alSourcef(m_Source,AL_PITCH,1.0f);
	alSourcef(m_Source,AL_GAIN,1.0f);
	alSourcefv(m_Source,AL_POSITION, SourcePos);
	alSourcefv(m_Source,AL_VELOCITY,SourceVel);
	alSourcei(m_Source,AL_BUFFER, m_Buffer);

	if(loop)
		alSourcei(m_Source,AL_LOOPING,AL_TRUE);
	
	m_bSoundLoaded = true;
	return true;
}


void SoundUtil::PlaySound()
{
	if(!m_bSoundLoaded)
		return;

	ALint state = AL_STOPPED;
	alGetSourcei(m_Source, AL_SOURCE_STATE, &state);
	if (state != AL_PLAYING)
	{
		alSourcePlay(m_Source);
		m_bSoundPlaying = true;
	}
}


void SoundUtil::StopSound()
{
	if(!m_bSoundLoaded)
		return;
	alSourceStop(m_Source);
	m_bSoundPlaying = false;
}

void SoundUtil::PauseSound()
{
	if(!m_bSoundLoaded)
		return;
	alSourcePause(m_Source);
	m_bSoundPlaying = false;
}