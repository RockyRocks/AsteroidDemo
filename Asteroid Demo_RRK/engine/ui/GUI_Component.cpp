#include "GUI_Component.h"

//For creating a vector to vector<Point>
#include "Character.h"
//OpenGL
#include <glut.h>

namespace GUI
{
	GUI_Component::GUI_Component(const string& name)
		: m_name(name), m_bSelected(false)
	{
	}

	GUI_Component::~GUI_Component(void)
	{
	}

	void GUI_Component::SetName(const std::string& name)
	{
		m_name = name;
	}

	std::string GUI_Component::GetName() const
	{
		return m_name;
	}

	void GUI_Component::SetLabel(const std::string& lable)
	{
		UpdateCharacters(lable);
	}

	void GUI_Component::SetMiddlePosition()
	{
		int screenWidth = GraphicsManager::GetInstance()->getWidth();
		int isize = static_cast<int>(m_property.characters.size());
		m_property.x = static_cast<int>(screenWidth * 0.5f - 15.0f * m_property.size * isize * 0.5f);
	}

	void GUI_Component::SetSelected(bool b)
	{
		m_bSelected = b;
	}

	bool GUI_Component::GetSelected() const
	{
		return m_bSelected;
	}

	void GUI_Component::SetDisplayProperty(const DisplayProperty& myproperty)
	{
		m_property = myproperty;
	}

	GUI_Component::DisplayProperty& GUI_Component::GetDisplayProperty()
	{
		return m_property;
	}


	void GUI_Component::Render()
	{
		vector<Character*>::iterator charIter = m_property.characters.begin();
		float size = m_property.size;

		glPushAttrib(GL_CURRENT_BIT);
		glColor4fv(m_property.color.ptr());	

		glPushMatrix();
		glTranslatef(static_cast<GLfloat>(m_property.x), static_cast<GLfloat>(m_property.y), 0.f);
		glScalef(size, size, 1.f);

		for(; charIter != m_property.characters.end(); ++charIter) 
		{
			if (*charIter == NULL)
				continue;

			const Character::PointsVec& thePoints = (*charIter)->GetPointsVec();
			glBegin(GL_LINE_STRIP);
			for(Character::PointsVec::const_iterator pointIter = thePoints.begin(); pointIter != thePoints.end(); ++pointIter) 
			{
				glVertex2f(pointIter->m_x, pointIter->m_y);
			}
			glEnd();
			glTranslatef(15.f, 0.f, 0.f);
		}
		glPopMatrix();
		glPopAttrib();
	}

	void GUI_Component::UpdateCharacters(const string& name)
	{
		m_property.characters.clear();
		
		Character* ptemp = 0;

		size_t length = name.size();
		for (size_t i = 0; i < length; i++)
		{
			ptemp = GetCharacterManager().GetCharacterPointer(name[i]);
			if (ptemp != 0)
				m_property.characters.push_back(ptemp);
		}
	}
}

