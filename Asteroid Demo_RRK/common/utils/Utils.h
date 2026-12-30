#ifndef __UTILS_H
#define __UTILS_H

#include <string>
#include <iostream>
#include <sstream>
#include <cctype>
#include <cstdlib>
#ifdef _WIN32
#include <direct.h>
#else
#include <unistd.h>
#include <limits.h>
#ifndef _MAX_PATH
#define _MAX_PATH PATH_MAX
#endif
#endif
#include <algorithm>
#include <assert.h>

namespace Utils
{
	inline void clamp(float &value, float min, float max)
	{
		if(value > max)
		{
			value = max;
		}
		else if(value < min)
		{
			value = min;
		}
	}

	inline std::string numberToString(const int i)
	{
		std::string s;
		std::stringstream out;
		out << i;
		s = out.str();

		return s;
	}

	inline std::string numberToString(const float f)
	{
		std::string s;
		std::stringstream out;
		out << f;
		s = out.str();

		return s;
	}

	inline char toLowerChar(unsigned char c)
	{
		return static_cast<char>(std::tolower(c));
	}

	inline char toUpperChar(unsigned char c)
	{
		return static_cast<char>(std::toupper(c));
	}

	inline void toLowerCase(std::string &str)
	{
		std::transform(str.begin(), str.end(), str.begin(), toLowerChar);
	}

	inline void toUpperCase(std::string &str)
	{
		std::transform(str.begin(), str.end(), str.begin(), toUpperChar);
	}

	inline void trimString(const std::string &in, std::string &out)
	{
		std::string str = in;
		size_t found = str.find_last_not_of(" ");
		if (found != std::string::npos)
			str.erase(found+1);
		else
			str.clear();            // str is all whitespace

		out = str;
	}

	inline std::string getRootDir()
	{
#ifdef _WIN32
		char *progdir = _getcwd(NULL, _MAX_PATH);
#else
		char *progdir = getcwd(NULL, _MAX_PATH);
#endif
		if (!progdir)
			return "";

		std::string shdir(progdir);
		free(progdir);
#ifdef _WIN32
		shdir.append("\\");
#else
		shdir.append("/");
#endif
		return shdir;
	}
	
	inline std::string getDir(const char *queryDir)
	{
#ifdef _WIN32
		char *progdir = _getcwd(NULL, _MAX_PATH);
#else
		char *progdir = getcwd(NULL, _MAX_PATH);
#endif
		if (!progdir)
			return "";

		std::string shdir(progdir);
		free(progdir);
		if (queryDir)
			shdir.append(queryDir);

		return shdir;
	}

	inline std::string getResourcesDir(const char *queryDir)
	{
#ifdef _WIN32
		char *progdir = _getcwd(NULL, _MAX_PATH);
#else
		char *progdir = getcwd(NULL, _MAX_PATH);
#endif
		if (!progdir)
			return "";

		std::string shdir(progdir);
		free(progdir);
#ifdef _WIN32
		shdir.append("\\resources\\");
#else
		shdir.append("/resources/");
#endif
		if (queryDir)
			shdir.append(queryDir);

		return shdir;
	}
};
#endif