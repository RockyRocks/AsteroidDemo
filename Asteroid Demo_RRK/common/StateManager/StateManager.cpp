#include "StateManager.h"

StateManager::StateManager()
{
	m_pCurrentState = NULL;
}

StateManager::~StateManager()
{
	stop();
}

void StateManager::stop()
{
	StateMap::iterator it = m_States.begin();
	while(it != m_States.end())
	{
		if (it->second != NULL)
		{
			it->second->stop();
			delete it->second;
		}
		++it;
	}

	m_States.clear();
	m_pCurrentState = NULL;
}

void StateManager::addState(IState *state)
{
	if (state == NULL)
		return;

	unsigned long sid = state->getId();
	StateMap::iterator it = m_States.find(sid);
	if (it != m_States.end() && it->second != state)
	{
		if (m_pCurrentState == it->second)
			m_pCurrentState = state;
		it->second->stop();
		delete it->second;
	}
	m_States[sid] = state;
}
void StateManager::removeState(IState *state)
{
	if (state == NULL)
		return;

	StateMap::iterator it = m_States.find(state->getId());

	if(it != m_States.end())
	{
		if (m_pCurrentState == it->second)
			m_pCurrentState = NULL;
		m_States.erase(it);
	}
}
bool StateManager::makeCurrentState(const unsigned long sceneId)
{
	StateMap::iterator it = m_States.find(sceneId);

	if(it != m_States.end())
	{
		m_pCurrentState = it->second;
		return true;
	}
	else // state doesn't exist
		return false;
}

bool StateManager::makeCurrentState(const HashedString &stateName)
{
	StateMap::iterator it = m_States.find(stateName.getHashValue());

	if(it != m_States.end())
	{
		m_pCurrentState = it->second;
		return true;
	}
	else // state doesn't exist
		return false;
}
IState* StateManager::getCurrentState() const
{
	return m_pCurrentState;
}