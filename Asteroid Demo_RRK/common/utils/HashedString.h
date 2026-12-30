#ifndef __HASHEDSTRING_H
#define __HASHEDSTRING_H

#include <cstdint>
#include <string>

/* Encapsulates both the string and it's hashed value */
class HashedString
{
public:
	HashedString() : m_Ident(0) {}

	explicit HashedString(const char * const pIdentStr)
		: m_Ident(hash_name(pIdentStr)), m_IdentStr(pIdentStr ? pIdentStr : "")
	{}

	unsigned long getHashValue() const
	{
		return static_cast<unsigned long>(reinterpret_cast<std::uintptr_t>(m_Ident));
	}

	const std::string & getStr() const { return m_IdentStr; }

	bool operator< (HashedString const &rhs) const
	{
		return (getHashValue() < rhs.getHashValue());
	}

	bool operator== (HashedString const &rhs) const
	{
		return (getHashValue() == rhs.getHashValue()) && (m_IdentStr == rhs.m_IdentStr);
	}

	static void * hash_name(char const * pIdentStr);

private:
	void * m_Ident;
	std::string m_IdentStr;
};

#endif
