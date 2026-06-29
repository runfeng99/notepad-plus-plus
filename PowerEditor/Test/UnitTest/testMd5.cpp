#include <climits>
#include <cstring>
#include <string>
#include "catch.hpp"

// MD5 header uses BYTE which we need to typedef for non-Windows
#ifndef BYTE
typedef unsigned char BYTE;
#endif

// On 64-bit Linux, unsigned long is 8 bytes but MD5 requires 4-byte words.
// The md5.h header uses "typedef unsigned long int UINT4" which is wrong on LP64.
// Temporarily #define long to nothing so it becomes "typedef unsigned int UINT4".
#if !defined(_MSC_VER) && (ULONG_MAX > 0xFFFFFFFFUL)
#define long
#include "md5.h"
#undef long
#else
#include "md5.h"
#endif

TEST_CASE("MD5 empty string", "[md5]")
{
	MD5 md5;
	char* result = md5.digestString("");
	REQUIRE(std::string(result) == "d41d8cd98f00b204e9800998ecf8427e");
}

TEST_CASE("MD5 single character 'a'", "[md5]")
{
	MD5 md5;
	char* result = md5.digestString("a");
	REQUIRE(std::string(result) == "0cc175b9c0f1b6a831c399e269772661");
}

TEST_CASE("MD5 'abc'", "[md5]")
{
	MD5 md5;
	char* result = md5.digestString("abc");
	REQUIRE(std::string(result) == "900150983cd24fb0d6963f7d28e17f72");
}

TEST_CASE("MD5 'message digest'", "[md5]")
{
	MD5 md5;
	char* result = md5.digestString("message digest");
	REQUIRE(std::string(result) == "f96b697d7cb7938d525a2f31aaf161d0");
}

TEST_CASE("MD5 'abcdefghijklmnopqrstuvwxyz'", "[md5]")
{
	MD5 md5;
	char* result = md5.digestString("abcdefghijklmnopqrstuvwxyz");
	REQUIRE(std::string(result) == "c3fcd3d76192e4007dfb496cca67e13b");
}

TEST_CASE("MD5 mixed case alphabet and digits", "[md5]")
{
	MD5 md5;
	char* result = md5.digestString("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
	REQUIRE(std::string(result) == "d174ab98d277d9f5a5611c2c9f419d9f");
}

TEST_CASE("MD5 numeric repetition", "[md5]")
{
	MD5 md5;
	char* result = md5.digestString("12345678901234567890123456789012345678901234567890123456789012345678901234567890");
	REQUIRE(std::string(result) == "57edf4a22be3c955ac49da2e2107b67a");
}

TEST_CASE("MD5 digestMemory", "[md5]")
{
	MD5 md5;
	const char* input = "hello";
	char* result = md5.digestMemory((BYTE*)input, static_cast<int>(strlen(input)));
	REQUIRE(std::string(result) == "5d41402abc4b2a76b9719d911017c592");
}

TEST_CASE("MD5 consistency", "[md5]")
{
	MD5 md5a, md5b;
	char* resultA = md5a.digestString("test input");
	std::string saved(resultA);
	char* resultB = md5b.digestString("test input");
	REQUIRE(saved == std::string(resultB));
}

TEST_CASE("MD5 different inputs produce different hashes", "[md5]")
{
	MD5 md5a, md5b;
	char* resultA = md5a.digestString("input1");
	std::string hashA(resultA);
	char* resultB = md5b.digestString("input2");
	std::string hashB(resultB);
	REQUIRE(hashA != hashB);
}

TEST_CASE("MD5 output is always 32 hex characters", "[md5]")
{
	MD5 md5;
	const char* inputs[] = {"", "a", "abc", "a longer string for testing"};
	for (const char* input : inputs)
	{
		char* result = md5.digestString(input);
		std::string hash(result);
		REQUIRE(hash.length() == 32);
		for (char c : hash)
		{
			bool isHexDigit = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
			REQUIRE(isHexDigit);
		}
	}
}
