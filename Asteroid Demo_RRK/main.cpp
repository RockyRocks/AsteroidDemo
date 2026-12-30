//#include "..\Utils\MathLib.h"
//#include "vld.h"

#include <vector>
#include <iostream>
#include <sstream>

#include "common/StateManager/StateManager.h"
#include "game/states/SetupState.h"
#include "game/GameConstants.h"
#include "engine/Engine.h"
#include <cstdlib>

void Update();
void Render();
void Idle();
static void Shutdown();

static bool g_ShutdownDone = false;

static void Shutdown()
{
	if (g_ShutdownDone)
		return;
	g_ShutdownDone = true;

	Engine::GetInstance()->stop();
	Engine::DestroyInstance();
	StateManager::GetInstance()->stop();
	StateManager::DestroyInstance();
#ifdef _WIN32
	WinTimer::DestroyInstance();
#endif
	Logger::DestroyInstance();
}

int main(int argc,char** argv)
{	
	// create the main game state
	IState *mainGameState = new SetupState;
	// add to the StateManager
	StateManager::GetInstance()->addState(mainGameState);
	StateManager::GetInstance()->makeCurrentState(ID_SETUP_STATE.getHashValue());

	std::atexit(Shutdown);

	glutInit(&argc,argv);
	Engine::GetInstance()->start();
	glutDisplayFunc(Render);
	glutIdleFunc(Idle);
	
	// Legacy exit path: catch signal from Engine::render() until migrated to freeglut's glutLeaveMainLoop()
	try
	{
		glutMainLoop();
	}
	catch(const char *)
	{
		Shutdown();
	}

	Shutdown();
	return 0;
};

void Update()
{
	// engine update?
};
void Render()
{
	Engine::GetInstance()->render();
	//coreEngine.render();
};

void Idle()
{
	
	Engine::GetInstance()->render();
	//coreEngine.update();
};