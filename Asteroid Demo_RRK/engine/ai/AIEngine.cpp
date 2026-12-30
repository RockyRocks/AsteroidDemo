#include "AIEngine.h"

AIEngine::AIEngine(void)
{
	m_RNG.randomise();
}

AIEngine::~AIEngine(void)
{
}

IEntity* AIEngine::getRandomPlayer()
{
	if (m_Players.empty())
		return NULL;

	unsigned int p = m_RNG.random(static_cast<unsigned int>(m_Players.size()));
	return m_Players.at(p);
}

