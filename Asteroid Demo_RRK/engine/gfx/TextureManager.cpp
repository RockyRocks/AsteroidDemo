#include "TextureManager.h"
#include <algorithm>

#include "GxBase.h"
using namespace gxbase;

TextureManager::TextureManager(void)
{
}

TextureManager::~TextureManager(void)
{
	destroy();
}

void TextureManager::destroy()
{
	TextureHandleMap::iterator it;
	it = m_TextureHandles.begin();
	while(it != m_TextureHandles.end())
	{
		glDeleteTextures(1, &(it->second));
		it++;
	}

	m_TextureHandles.clear();
}

void TextureManager::start()
{
	//std::string imgdir = Utils::getResourcesDir("\\images\\");
	//imgdir.append("*.bmp");

	//WIN32_FIND_DATA ffd;
	//HANDLE hFind = INVALID_HANDLE_VALUE;
	//hFind = FindFirstFile(imgdir.c_str(), &ffd);
	//do
	//{
	//	char *filename = ffd.cFileName;

	//	std::string texdir = Utils::getResourcesDir("\\images\\");
	//	texdir.append(filename);
	//	//std::string out;
	//	//Utils::trimString(texdir, out);
	//	GLuint texhandle;
	//	if(strstr(filename, "alpha") != NULL)
	//	{
	//		// has alpha in the name, load as alpha texture
	//		texhandle = loadAlphaTexture(texdir.c_str(), GL_LINEAR);
	//	}
	//	else
	//	{
	//		texhandle = loadTexture(texdir.c_str(), GL_LINEAR);
	//	}

	//	std::string fname;
	//	fname.assign(filename);
	//	
	//	//std::transform(fname.begin(), fname.end(), fname.begin(), tolower);
	//	Utils::toLowerCase(fname);

	//	m_TextureHandles[fname] = texhandle;
	//}
	//while(FindNextFile(hFind, &ffd) != 0);

	//std::cout << "[TextureManager::start]" << std::endl;
}

GLuint TextureManager::getTexture(std::string &fname)
{
	std::string key = fname;
	Utils::toLowerCase(key);

	TextureHandleMap::iterator it = m_TextureHandles.find(key);
	if (it != m_TextureHandles.end())
		return it->second;

	std::string imgdir = Utils::getResourcesDir("\\images\\");
	imgdir.append(key);

	GLuint h = 0;

	if(strstr(key.c_str(), "alpha") != NULL)
	{
		// has alpha in the name, load as alpha texture
		h = loadAlphaTexture(imgdir.c_str(), GL_LINEAR);
	}
	else
	{
		h = loadTexture(imgdir.c_str(), GL_LINEAR_MIPMAP_LINEAR);
	}

	if (h != 0)
		m_TextureHandles[key] = h;

	return h;
}

GLuint TextureManager::getTexture(const char *texturename)
{
	if (!texturename)
		return 0;

	std::string fname(texturename);
	return getTexture(fname);
}

GLuint TextureManager::findHandle(const std::string &fname)
{
	TextureHandleMap::iterator it = m_TextureHandles.find(fname);
	if(it != m_TextureHandles.end())
		return it->second;

	TextureHandleMap::iterator defIt = m_TextureHandles.find("default.bmp");
	if(defIt != m_TextureHandles.end())
		return defIt->second;

	return 0;
}

GLuint TextureManager::loadTexture(const char *texturename, GLint filterparam)
{
	GLuint h = 0;

	Image image;
	if (!image.Load(texturename))
		return 0;

	glGenTextures(1, &h);
	glBindTexture(GL_TEXTURE_2D, h);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterparam);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	image.gluBuild2DMipmaps();
	image.Free();

	return h;
}

GLuint TextureManager::loadAlphaTexture(const char *texturename, GLint filterparam)
{
	GLuint h = 0;

	Image image;
	if (!image.Load(texturename))
		return 0;

	image.SetFormat(image.ALPHA);
	image.ScaleImagePow2();
	glGenTextures(1, &h);
	glBindTexture(GL_TEXTURE_2D, h);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterparam);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	image.glTexImage2D(0);
	image.Free();

	return h;
}