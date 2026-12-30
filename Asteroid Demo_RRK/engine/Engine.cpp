#include "Engine.h"

const float Engine::g_TimeStep  = 1.0f / 60.0f; // 60 fps
float Engine::g_DeltaTime = 1.0f / 60.0f;

bool AnimateNextFrame(int desiredFrameRate)
{
	if (desiredFrameRate <= 0)
		return false;

	// TODO: Change the timer for different platforms!!
	static float lastTime = WinTimer::GetInstance()->GetTime() * 0.001f;
	static float elapsedTime = 0.0f;

	float currentTime = WinTimer::GetInstance()->GetTime() * 0.001f; // Get the time (milliseconds = seconds * .001)
	float deltaTime = currentTime - lastTime; // Get the slice of time
	if (deltaTime < 0.0f)
		deltaTime = 0.0f;
	float desiredFPS = 1.0f / static_cast<float>(desiredFrameRate); // Store 1 / desiredFrameRate

	elapsedTime += deltaTime; // Add to the elapsed time
	lastTime = currentTime; // Update lastTime

	// Prevent spiral-of-death catch-up loops after stalls/pauses
	if (elapsedTime > desiredFPS * 5.0f)
		elapsedTime = desiredFPS;

	// Check if the time since we last checked is greater than our desiredFPS
	if( elapsedTime >= desiredFPS )
	{
		WinTimer::GetInstance()->setDeltaTime(desiredFPS); // Set the delta time
		elapsedTime -= desiredFPS; // Adjust our elapsed time

		// Return true, to animate the next frame of animation
		return true;
	}

	// We don't animate right now.
	return false;
}

Engine::Engine()
{
	m_bDoExit = false;
	m_pSoundSystem = NULL;
	m_pRenderer = NULL;
	m_pCurrentState = NULL;
	m_pController = NULL;
	m_TextureManager = NULL;
	m_pGUIsystem = NULL;
#ifdef _WIN32
	m_pTimer = NULL;
#endif
}

Engine::~Engine()
{
	m_pSoundSystem = NULL;
	m_pRenderer = NULL;
	m_pCurrentState = NULL;
	m_pController = NULL;
	m_TextureManager = NULL;
	m_pGUIsystem = NULL;
#ifdef _WIN32
	m_pTimer = NULL;
#endif
}

void Engine::start()
{
#ifdef _WIN32
	// Start the timer
	WinTimer::GetInstance()->Initialize();
	m_pTimer = WinTimer::GetInstance();
#endif

	// Start the managers
	EntityManager::GetInstance()->start();
	GraphicsManager::GetInstance()->start();
	SoundManager::GetInstance()->start(); // already calls m_pSound->start()

	// AI Engine
	AIEngine::GetInstance()->start();

	// Initialize the gfx engine
	m_pRenderer = GraphicsManager::GetInstance()->getRenderer();
	if(m_pRenderer == NULL) 
	{
		Logger::GetInstance()->printMsg(ERRORLOG, " - [Engine] - Failed to initialize Renderer");
		return;
	}

	m_pGUIsystem = GUI::GUISystem::GetInstance();

	// Sound system was already started by SoundManager::start()
	m_pSoundSystem = SoundManager::GetInstance()->getSoundSystem();

	// Start the input engine
	if(!InputManager::GetInstance()->start())
	{
		Logger::GetInstance()->printMsg(ERRORLOG, " - [Engine] - Failed to initialize InputManager");
	}
	// hold an instance of controller for engine specific controller stuff
	m_pController = InputManager::GetInstance()->getController();

	m_TextureManager = TextureManager::GetInstance();
	
	// Start the renderer
	m_pRenderer->start();

	// load the state
	loadState();
}

void Engine::stop()
{
	// Destroy GL textures & GUI while the OpenGL context is still alive
	TextureManager::GetInstance()->DestroyInstance();
	GUI::GUISystem::GetInstance()->DestroyGUI();
	GUI::GUISystem::GetInstance()->DestroyInstance();

	// stop the remaining managers
	InputManager::GetInstance()->stop();	
	StateManager::GetInstance()->stop();
	GraphicsManager::GetInstance()->stop();
	SoundManager::GetInstance()->stop();
	EntityManager::GetInstance()->stop();

	// destroy the singletons (Logger last so shutdown logs don't recreate it)
	InputManager::GetInstance()->DestroyInstance();
	StateManager::GetInstance()->DestroyInstance();
	GraphicsManager::GetInstance()->DestroyInstance();
	SoundManager::GetInstance()->DestroyInstance();
	EntityManager::GetInstance()->DestroyInstance();
	WinTimer::GetInstance()->DestroyInstance();
	AIEngine::GetInstance()->DestroyInstance();
	Logger::GetInstance()->DestroyInstance();

	m_pSoundSystem = NULL;
	m_pRenderer = NULL;
	m_pCurrentState = NULL;
	m_pController = NULL;
	m_TextureManager = NULL;
	m_pGUIsystem = NULL;
#ifdef _WIN32
	m_pTimer = NULL;
#endif
}

void Engine::loadState()
{
	// set the current state & scene
	m_pCurrentState = StateManager::GetInstance()->getCurrentState();

	assert(m_pCurrentState != NULL);
	if (m_pCurrentState != NULL)
		m_pCurrentState->start();
}

void Engine::update()
{
	if(!m_bDoExit)
	{
		if (m_pController != NULL)
			m_pController->Update();
		if (m_pCurrentState != NULL)
			m_pCurrentState->update();
	}
	else
		throw "EXIT_ENGINE";
}

void Engine::render()
{
	if(AnimateNextFrame(60)) // lock the frame rate at 60fps
	{
		// update
		update();

		if (m_pRenderer != NULL)
		{
			m_pRenderer->preRender();

			if (m_pCurrentState != NULL)
				m_pCurrentState->render(m_pRenderer);
			
			// render the GUI
			GUI::GUISystem::GetInstance()->RenderPage();

			m_pRenderer->postRender();
		}
	}
	else
		Sleep(1);//TODO: Exception caught here need to solve....
}

void Engine::processEngineInput()
{

}
