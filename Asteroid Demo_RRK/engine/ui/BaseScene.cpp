#include "BaseScene.h"

BaseScene::BaseScene(const char *name)
: m_Name(name ? name : "")
{
}

BaseScene::~BaseScene()
{
	destroy();
}

EntityList * BaseScene::getEntityListPointer()
{
	return &m_Entities;
}

void BaseScene::addEntity(IEntity *ent)
{
	if (ent != NULL)
		m_Entities.push_back(ent);
}

void BaseScene::destroy()
{
	EntityList::iterator it = m_Entities.begin();
	while(it != m_Entities.end())
	{
		IEntity *pEnt = (*it);
		++it;
		delete pEnt;
	}
	m_Entities.clear();
}

void BaseScene::update(float)
{
	// go through the list of entites, updating as we go
	EntityList::iterator it = m_Entities.begin();
	while(it != m_Entities.end())
	{
		if((*it) != NULL && (*it)->isVisible()) // only update the entity if it's visible
		{
			(*it)->update();
		}
		++it;
	}
}

void BaseScene::render(IRenderer *renderer)
{
	EntityList::iterator it = m_Entities.begin();
	while(it != m_Entities.end())
	{
		if((*it) != NULL && (*it)->isVisible())
		{
			(*it)->render(renderer);
		}
		++it;
	}
}

IEntity * BaseScene::getEntity(const char *name)
{
	if (name == NULL)
		return NULL;

	IEntity *pEnt = NULL;

	EntityList::iterator it = m_Entities.begin();
	while(it != m_Entities.end())
	{
		if((*it) != NULL && (*it)->getName().compare(name) == 0)
		{
			pEnt = (*it);
			break;
		}
		++it;
	}

	return pEnt;
}
IEntity * BaseScene::getEntity(unsigned long entityId)
{
	IEntity *pEnt = NULL;

	EntityList::iterator it = m_Entities.begin();
	while(it != m_Entities.end())
	{
		if((*it) != NULL && (*it)->getEntityId() == entityId)
		{
			pEnt = (*it);
			break;
		}
		++it;
	}

	return pEnt;
}

bool BaseScene::removeEntity(const char *name)
{
	if (name == NULL)
		return false;

	for (EntityList::iterator it = m_Entities.begin(); it != m_Entities.end(); ++it)
	{
		if ((*it) != NULL && (*it)->getName().compare(name) == 0)
		{
			m_Entities.erase(it);
			return true;
		}
	}
	return false;
}
bool BaseScene::removeEntity(unsigned long entityId)
{
	for (EntityList::iterator it = m_Entities.begin(); it != m_Entities.end(); ++it)
	{
		if ((*it) != NULL && (*it)->getEntityId() == entityId)
		{
			m_Entities.erase(it);
			return true;
		}
	}
	return false;
}

//void BaseScene::removeEntity(const char *name)
//{
//	EntityList::iterator it = m_Entities.begin();
//	while(it != m_Entities.end())
//	{
//		
//		++it;
//	}
//}
//void BaseScene::removeEntity(unsigned long entityId)
//{
//}