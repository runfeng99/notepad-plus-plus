#include <cstring>
#include <string>
#include "catch.hpp"

#include "sha1.h"

static std::string hashToHex(const UINT_8 hash[20])
{
	char hex[41];
	for (int i = 0; i < 20; ++i)
		snprintf(hex + i * 2, 3, "%02x", hash[i]);
	hex[40] = '\0';
	return std::string(hex);
}

static std::string sha1String(const char* input)
{
	CSHA1 sha1;
	sha1.Update(reinterpret_cast<const UINT_8*>(input), static_cast<UINT_32>(strlen(input)));
	sha1.Final();
	UINT_8 hash[20];
	sha1.GetHash(hash);
	return hashToHex(hash);
}

TEST_CASE("SHA-1 'abc'", "[sha1]")
{
	REQUIRE(sha1String("abc") == "a9993e364706816aba3e25717850c26c9cd0d89d");
}

TEST_CASE("SHA-1 empty string", "[sha1]")
{
	REQUIRE(sha1String("") == "da39a3ee5e6b4b0d3255bfef95601890afd80709");
}

TEST_CASE("SHA-1 'abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq'", "[sha1]")
{
	REQUIRE(sha1String("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq") ==
		"84983e441c3bd26ebaae4aa1f95129e5e54670f1");
}

TEST_CASE("SHA-1 single character 'a'", "[sha1]")
{
	REQUIRE(sha1String("a") == "86f7e437faa5a7fce15d1ddcb9eaeaea377667b8");
}

TEST_CASE("SHA-1 'hello'", "[sha1]")
{
	REQUIRE(sha1String("hello") == "aaf4c61ddcc5e8a2dabede0f3b482cd9aea9434d");
}

TEST_CASE("SHA-1 incremental update", "[sha1]")
{
	CSHA1 sha1;
	sha1.Update(reinterpret_cast<const UINT_8*>("abc"), 3);
	sha1.Update(reinterpret_cast<const UINT_8*>("def"), 3);
	sha1.Final();
	UINT_8 hash[20];
	sha1.GetHash(hash);
	std::string result = hashToHex(hash);

	REQUIRE(result == sha1String("abcdef"));
}

TEST_CASE("SHA-1 multiple incremental updates", "[sha1]")
{
	CSHA1 sha1;
	const char* parts[] = {"The ", "quick ", "brown ", "fox"};
	for (const char* part : parts)
		sha1.Update(reinterpret_cast<const UINT_8*>(part), static_cast<UINT_32>(strlen(part)));
	sha1.Final();
	UINT_8 hash[20];
	sha1.GetHash(hash);
	std::string result = hashToHex(hash);

	REQUIRE(result == sha1String("The quick brown fox"));
}

TEST_CASE("SHA-1 Reset works", "[sha1]")
{
	CSHA1 sha1;
	sha1.Update(reinterpret_cast<const UINT_8*>("garbage"), 7);
	sha1.Reset();
	sha1.Update(reinterpret_cast<const UINT_8*>("abc"), 3);
	sha1.Final();
	UINT_8 hash[20];
	sha1.GetHash(hash);
	std::string result = hashToHex(hash);

	REQUIRE(result == "a9993e364706816aba3e25717850c26c9cd0d89d");
}

TEST_CASE("SHA-1 GetHash with null returns false", "[sha1]")
{
	CSHA1 sha1;
	sha1.Update(reinterpret_cast<const UINT_8*>("abc"), 3);
	sha1.Final();
	REQUIRE(sha1.GetHash(nullptr) == false);
}

TEST_CASE("SHA-1 consistency", "[sha1]")
{
	std::string hash1 = sha1String("consistency test");
	std::string hash2 = sha1String("consistency test");
	REQUIRE(hash1 == hash2);
}

TEST_CASE("SHA-1 different inputs produce different hashes", "[sha1]")
{
	std::string hash1 = sha1String("input1");
	std::string hash2 = sha1String("input2");
	REQUIRE(hash1 != hash2);
}

TEST_CASE("SHA-1 output is always 40 hex characters", "[sha1]")
{
	const char* inputs[] = {"", "a", "abc", "a longer string for testing purposes"};
	for (const char* input : inputs)
	{
		std::string hash = sha1String(input);
		REQUIRE(hash.length() == 40);
		for (char c : hash)
		{
			bool isHexDigit = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'f');
			REQUIRE(isHexDigit);
		}
	}
}
