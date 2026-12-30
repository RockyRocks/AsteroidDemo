#include "GraphicsManager.h"

GraphicsManager::GraphicsManager(void)
: m_pRenderer(NULL), m_Height(0), m_Width(0)
{
}

GraphicsManager::~GraphicsManager(void)
{
	stop();
}

void GraphicsManager::start()
{
#ifdef _WIN32
	if (m_pRenderer == NULL)
		m_pRenderer = new RenderWindow();
#endif
}
void GraphicsManager::stop()
{
	if (m_pRenderer != NULL)
	{
		m_pRenderer->stop();
		delete m_pRenderer;
		m_pRenderer = NULL;
	}
}

IRenderer * GraphicsManager::getRenderer() const
{
	return m_pRenderer;
}

void GraphicsManager::createExplosion(float nx, float ny)
{
	if (m_pRenderer != NULL)
		m_pRenderer->createExplosion(true, nx, ny);
}
