#include "HashedString.h"
#include <cctype>
#include <cstring>

void * HashedString::hash_name( char const * pIdentStr )
{
	// This code lossely based upon the adler32 checksum by Mark
	// Adler and published as part of the zlib compression
	// library sources.

	// largest prime smaller than 65536
	unsigned long BASE = 65521L;

	// NMAX is the largest n such that 255n(n+1)/2 +
	// (n+1)(BASE-1) <= 2^32-1
	unsigned long NMAX = 5552;

#define DO1(buf,i)  {s1 += static_cast<unsigned char>(std::tolower(static_cast<unsigned char>((buf)[i]))); s2 += s1;}
#define DO2(buf,i)  DO1(buf,i); DO1(buf,i+1);
#define DO4(buf,i)  DO2(buf,i); DO2(buf,i+2);
#define DO8(buf,i)  DO4(buf,i); DO4(buf,i+4);
#define DO16(buf)   DO8(buf,0); DO8(buf,8);

    if (pIdentStr == NULL)
		return NULL;

    unsigned long s1 = 1;
    unsigned long s2 = 0;

	for ( size_t len = std::strlen( pIdentStr ); len > 0 ; )
	{
        unsigned long k = len < NMAX ? len : NMAX;

		len -= k;

		while (k >= 16)
		{
            DO16(pIdentStr);
			pIdentStr += 16;
            k -= 16;
        }
		
        if (k != 0) do
		{
			s1 += static_cast<unsigned char>(std::tolower(static_cast<unsigned char>(*pIdentStr++)));
			s2 += s1;
        } while (--k);
		
        s1 %= BASE;
        s2 %= BASE;
    }

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4312)
#endif

    return reinterpret_cast<void *>( static_cast<std::uintptr_t>( (s2 << 16) | s1 ) );

#ifdef _MSC_VER
#pragma warning(pop)
#endif
#undef DO1
#undef DO2
#undef DO4
#undef DO8
#undef DO16
}
