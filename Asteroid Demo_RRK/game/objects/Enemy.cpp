#include "Enemy.h"
#include "..\..\engine\ai\ai_EnemyStates.h"

static const float MAX_FIRE_TIME = 3.0f;

Enemy::Enemy(const std::string &name, const Vector2f &centre)
: BaseEntity(name, centre), fired(false), m_FireCooldown(MAX_FIRE_TIME), laser(NULL), maxturnrate(212.5f), target(NULL)
{
	m_Heading = Vector2f(0.0f, 1.0f);
	m_Matrix.identity();

	m_Colour.r = 0.0f;
	m_Colour.g = 1.0f;
	m_Colour.b = 1.0f;
	m_Colour.a = 1.0f;

	m_CollisionPrimitive = new CollisionCircle(10.0f);
	m_CollisionPrimitive->Position = m_Centre;
	setVisible(true);

	// Seed per instance to avoid identical states for enemies created in the same second
	static unsigned int s_EnemySeedOffset = 1;
	rng.setRandomSeed(static_cast<unsigned int>(time(NULL)) + s_EnemySeedOffset++);

	// register this entity with the entity manager
	EntityManager::GetInstance()->registerEntity(this);

	sStateMachine=new StateMachine<Enemy>(this);
}

Enemy::~Enemy(void)
{
	//delete laser;
	delete sStateMachine;
}

const VertexList* Enemy::getVertexListPointer() const
{
	return EntityManager::GetInstance()->getCurrentVertexInstancePointer();
}

bool Enemy::RotateHeading(Vector2f targetPos,float val)
{	
	Vector2f dirtotarget = targetPos - m_Centre;
	if (dirtotarget.length() <= 1e-6f)
		return true;
	dirtotarget.normalise();

	if (m_Heading.length() <= 1e-6f)
		m_Heading = Vector2f(0.0f, 1.0f);
	else
		m_Heading.normalise();

	float dot = m_Heading.dot(dirtotarget);
	if (dot > 1.0f) dot = 1.0f;
	if (dot < -1.0f) dot = -1.0f;

	float angleRad = acos(dot);
	if(angleRad < val)
		return true;

	float angleDeg = MathLib::radToDeg(angleRad);
	if(angleDeg > maxturnrate)
		angleDeg = maxturnrate;
	
	// ClockWise (-1) or Anti-ClockWise (+1)
	int sign = 1;
	if(m_Heading.y * dirtotarget.x > m_Heading.x * dirtotarget.y)
		sign = -1;
	
	// Update TotalAngle (CCW positive, matching glRotatef and row-vector Matrix44f::rotate)
	m_Angle += angleDeg * sign;
	m_Matrix.rotate(Vector3f(0.0f, 0.0f, 1.0f), angleDeg * sign);
	m_Heading = m_Heading * m_Matrix;
	m_Heading.normalise();
	
	return false;
}

void Enemy::fire()
{
	// only fire at certain intervals
	if(!fired && laser != NULL)
	{
		laser->setVisible(true);
		fired = true;
		
		Engine::GetInstance()->getSoundSystem()->play(7);
	}
}

void Enemy::update()
{
	if(laser == NULL && !m_Children.empty())
		laser = (Laser*) m_Children.at(0);

	// only update the enemy & ai if it's alive
	if(m_State == ALIVE)
	{
		if(laser != NULL)
		{
			// update position before angle so laser endpoint uses current start point
			laser->setPosition(m_Centre);
			laser->setAngle(m_Angle);
		}

		BaseEntity::update();

		sStateMachine->Update();

		// update our collision primitive
		if (m_CollisionPrimitive != NULL)
			m_CollisionPrimitive->Position = m_Centre;	

		if(m_FireCooldown < 0.0f)
		{			
			fired = false;
			m_FireCooldown = MAX_FIRE_TIME;
		}
		
		m_FireCooldown -= Engine::GetInstance()->getDt();
	}
}

void Enemy::render(IRenderer *renderer)
{
	if(isDestroyed())
	{
		bool bExplosionDrawn;
		glColor3f(1.0f,1.0f,1.0f);
		if(!GetExplosionDrawn())
		{
			bExplosionDrawn = renderer->renderExplosion(m_Centre.x, m_Centre.y);
			SetExplosionDrawn(bExplosionDrawn);
		}

		if (laser != NULL)
			laser->setVisible(false);
	}
	else
	{
		BaseEntity::render(renderer);

		if(laser != NULL && m_FireCooldown < 2.0f)
			laser->setVisible(false);

		if(laser != NULL && !isDestroyed())
			laser->render(renderer);
	}
}

void Enemy::reset()
{
	m_FireCooldown = MAX_FIRE_TIME;
	fired = false;
	m_Heading = Vector2f(0.0f, 1.0f);

	InitState();

	if(laser != NULL)
	{
		laser->setVisible(false);
		// update position before angle so laser endpoint uses current start point
		laser->setPosition(m_Centre);
		laser->setAngle(m_Angle);
		laser->update();
	}

	setVisible(false); // make them invisible and let the round state change them
	setDestroyed(false);
	SetAcceleration(Vector2f(0.0f,0.0f));
	setVelocity(Vector2f(0.0f,0.0f));
	setCurrentState(DEAD);
	ClearForce();
}

void Enemy::InitState()
{
	if(rng.random() <= 0.5f)
	{
		sStateMachine->ChangeState(AttackPlayer::Instance());
	}
	else
	{
		sStateMachine->ChangeState(SeekAsteroid::Instance());
	}
}