#include "Laser.h"
#include "../../common/utils/Utils.h"

Laser::Laser(const Vector2f &startPt, const Vector2f &endPt)
: BaseEntity(ID_LASER.getStr().c_str(), startPt) // start the translation from startPt
{
	static int s_LaserIdx = 0;
	++s_LaserIdx;
	std::string uniqueName = ID_LASER.getStr() + Utils::numberToString(s_LaserIdx);
	m_EntityIdent = HashedString(uniqueName.c_str());

	m_RotMtx.identity();

	m_CurrStartPt = startPt;
	m_CurrEndPt = endPt;

	m_Colour.r = 0.0f;
	m_Colour.g = 0.0f;
	m_Colour.b = 1.0f;
	m_Colour.a = 1.0f;

	m_CollisionPrimitive = new CollisionLine(m_CurrStartPt, m_CurrEndPt);

	//setVisible(true);

	// register this entity with the entity manager
	EntityManager::GetInstance()->registerEntity(this);
}


void Laser::setPosition(const Vector2f &newPos)
{
	m_Centre = newPos;
	m_CurrStartPt = newPos;
}

void Laser::setAngle(const float angle)
{
	m_Angle = angle;

	float radians = MathLib::degToRad(m_Angle);

	Vector2f head;
	head.x = -sin(radians);
	head.y = cos(radians);
	head.normalise();

	m_CurrEndPt = m_CurrStartPt + (head * 135.0f);
}

void Laser::update()
{	
	CollisionLine *cl = (CollisionLine*) m_CollisionPrimitive;
	if (cl != NULL)
	{
		cl->StartPoint = m_CurrStartPt;
		cl->EndPoint = m_CurrEndPt;
	}
}

void Laser::render(IRenderer *renderer)
{
	if(m_bIsVisible) // only draw if it's visible
	{
		glPushMatrix();
		// change the colour of the entity
		float r = m_Colour.r;
		float g = m_Colour.g;
		float b = m_Colour.b;

		glColor3f(r, g, b);

		// now draw the vertices
		glBegin(GL_LINES);
		glVertex2f(m_CurrStartPt.x, m_CurrStartPt.y);
		glVertex2f(m_CurrEndPt.x, m_CurrEndPt.y);
		glEnd();
		glPopMatrix();
	}
}

Laser::~Laser(void)
{
}
