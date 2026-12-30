#include "ai_EnemyStates.h"
#include <cfloat>

// TODO: Make some asteroids into collectibles and add power ups to players who destroys that enemy ship.

SeekAsteroid* SeekAsteroid::Instance()
{
	static SeekAsteroid ob;
 	return &ob;
}

void SeekAsteroid::Enter( Enemy* enemy )
{
	if (enemy == NULL)
		return;

	if (IEntity* prevOwned = enemy->GetOwning())
	{
		prevOwned->SetOwner(NULL);
		enemy->SetOwning(NULL);
	}

	// Ask the AI Engine for the nearest available target
	const TargetList* pTargets = AIEngine::GetInstance()->getTargetList();
	if (pTargets == NULL)
	{
		enemy->GetStateMachine()->ChangeState(AttackPlayer::Instance());
		return;
	}
	
	size_t nfules = pTargets->size();
	enemy->SetTarget(NULL);
	IEntity* target = NULL;
	float prevdistance = FLT_MAX;

	for(size_t i = 0; i < nfules; i++)
	{	
		IEntity* candidate = pTargets->at(i);
		// only assign targets if they don't have an owner and if they are in play (visible)
		if(candidate != NULL && candidate->GetOwner() == NULL && candidate->isVisible() == true)
		{
			float nowdistance = (candidate->getPosition() - enemy->getPosition()).length();

			if(nowdistance < prevdistance || target == NULL)
			{
				if(target != NULL)
					target->SetOwner(NULL);

				target = candidate;
				prevdistance = nowdistance;
				candidate->SetOwner(enemy);
				enemy->SetOwning(candidate);
			}
		}
	}

	if(target == NULL)
	{
		enemy->GetStateMachine()->ChangeState(AttackPlayer::Instance());
		return;
	}
	enemy->SetTarget(target);
}

void SeekAsteroid::Execute( Enemy* enemy )
{
	if (enemy == NULL)
		return;

	IEntity* target = enemy->GetTarget();
	if (target == NULL || !target->isVisible() || target->isDestroyed())
	{
		enemy->GetStateMachine()->ChangeState(SeekAsteroid::Instance());
		return;
	}

	enemy->RotateHeading(target->getPosition());

	Vector2f toTarget = target->getPosition() - enemy->getPosition();
	float length = toTarget.length();
	
	enemy->AddForce(toTarget * 2.0f);
	
	if(length < 50.0f)
		enemy->GetStateMachine()->ChangeState(FetchAsteroid::Instance());
}

void SeekAsteroid::Exit( Enemy* enemy )
{
}

SeekAsteroid::~SeekAsteroid()
{

}


FetchAsteroid* FetchAsteroid::Instance()
{
	static FetchAsteroid ob;
	return &ob;
}

void FetchAsteroid::Enter( Enemy* enemy )
{
	if (enemy == NULL)
		return;

	Vector2f heading = enemy->getHeading();
	if (heading.length() <= 1e-6f)
		heading = Vector2f(0.0f, 1.0f);
	else
		heading.normalise();

	enemy->SetExitpoint(enemy->getPosition() - heading * 1000.0f);
	IEntity* target = enemy->GetTarget();
	if (target != NULL)
		target->setMaxSpeed(enemy->getMaxSpeed());
}

void FetchAsteroid::Execute( Enemy* enemy )
{
	if (enemy == NULL)
		return;

	IEntity* target = enemy->GetTarget();
	if (target == NULL || !target->isVisible() || target->isDestroyed())
	{
		if (IEntity* owned = enemy->GetOwning())
			owned->SetOwner(NULL);
		enemy->SetOwning(NULL);
		enemy->GetStateMachine()->ChangeState(SeekAsteroid::Instance());
		return;
	}

	if (!enemy->RotateHeading(enemy->GetExitpoint(), 0.6f))
		return;

	Vector2f currentdistance = enemy->getPosition() - enemy->GetExitpoint();
	if(currentdistance.length() < 50.0f && enemy->getCurrentState() == ALIVE)
	{
		if (IEntity* owned = enemy->GetOwning())
			owned->SetOwner(NULL);
		enemy->SetOwning(NULL);	
		enemy->GetStateMachine()->ChangeState(SeekAsteroid::Instance());
		return;
	}

	enemy->AddForce(enemy->getHeading() * 200.0f);
	target->AddForce(enemy->getHeading() * 200.0f);
}

void FetchAsteroid::Exit( Enemy* enemy )
{
#ifdef _DEBUG
	if (enemy != NULL)
	{
		std::string s = "Enemy: ";
		s.append(enemy->getName());
		s.append(" exiting fetch Asteroid state");
		Logger::GetInstance()->printMsg(INFO, s.c_str());
	}
#endif
}

FetchAsteroid::~FetchAsteroid()
{

}

AttackPlayer* AttackPlayer::Instance()
{
	static AttackPlayer instance;
	return &instance;
}

void AttackPlayer::Enter( Enemy* enemy )
{
	if (enemy == NULL)
		return;

	if (IEntity* prevOwned = enemy->GetOwning())
	{
		prevOwned->SetOwner(NULL);
		enemy->SetOwning(NULL);
	}

#ifdef _DEBUG
	Logger::GetInstance()->printMsg(INFO, "Enter AttackingPlayer");
#endif
	IEntity *player = AIEngine::GetInstance()->getRandomPlayer();
	enemy->SetTarget(player);
}

void AttackPlayer::Execute( Enemy* enemy )
{
	if (enemy == NULL)
		return;

	IEntity* target = enemy->GetTarget();
	if (target == NULL)
		return;

	enemy->RotateHeading(target->getPosition());

	Vector2f toTarget = target->getPosition() - enemy->getPosition();
	enemy->AddForce(toTarget);
	
	enemy->fire();	
}

void AttackPlayer::Exit( Enemy* enemy )
{

}

AttackPlayer::~AttackPlayer()
{

}