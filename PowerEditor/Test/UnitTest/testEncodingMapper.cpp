#include <cstring>
#include <string>
#include "catch.hpp"

// Provide platform compatibility for _stricmp
#ifndef _MSC_VER
#include <strings.h>
#define _stricmp strcasecmp
#endif

// We need SC_CP_UTF8 from Scintilla
#ifndef SC_CP_UTF8
#define SC_CP_UTF8 65001
#endif

#include "EncodingMapper.h"

// Include the implementation directly to avoid linking issues
// (the static encodings array and isInListA are defined in the .cpp)
#include "EncodingMapper.cpp"

TEST_CASE("EncodingMapper getEncodingFromIndex valid indices", "[encoding]")
{
	const EncodingMapper& mapper = EncodingMapper::getInstance();

	SECTION("First entry is Windows-1250 (codepage 1250)")
	{
		REQUIRE(mapper.getEncodingFromIndex(0) == 1250);
	}

	SECTION("Second entry is Windows-1251 (codepage 1251)")
	{
		REQUIRE(mapper.getEncodingFromIndex(1) == 1251);
	}

	SECTION("Index for Big5 (codepage 950)")
	{
		REQUIRE(mapper.getEncodingFromIndex(40) == 950);
	}
}

TEST_CASE("EncodingMapper getEncodingFromIndex invalid indices", "[encoding]")
{
	const EncodingMapper& mapper = EncodingMapper::getInstance();

	SECTION("Negative index returns -1")
	{
		REQUIRE(mapper.getEncodingFromIndex(-1) == -1);
	}

	SECTION("Out-of-range index returns -1")
	{
		REQUIRE(mapper.getEncodingFromIndex(1000) == -1);
	}
}

TEST_CASE("EncodingMapper getIndexFromEncoding valid encodings", "[encoding]")
{
	const EncodingMapper& mapper = EncodingMapper::getInstance();

	SECTION("Windows-1252 is at index 2")
	{
		REQUIRE(mapper.getIndexFromEncoding(1252) == 2);
	}

	SECTION("UTF-8 codepage 28591 (ISO-8859-1) is at index 9")
	{
		REQUIRE(mapper.getIndexFromEncoding(28591) == 9);
	}

	SECTION("Big5 (950) is at correct index")
	{
		REQUIRE(mapper.getIndexFromEncoding(950) == 40);
	}
}

TEST_CASE("EncodingMapper getIndexFromEncoding invalid encodings", "[encoding]")
{
	const EncodingMapper& mapper = EncodingMapper::getInstance();

	SECTION("-1 encoding returns -1")
	{
		REQUIRE(mapper.getIndexFromEncoding(-1) == -1);
	}

	SECTION("Non-existent encoding returns -1")
	{
		REQUIRE(mapper.getIndexFromEncoding(99999) == -1);
	}
}

TEST_CASE("EncodingMapper getEncodingFromString UTF-8 aliases", "[encoding]")
{
	const EncodingMapper& mapper = EncodingMapper::getInstance();

	SECTION("'utf-8' returns SC_CP_UTF8")
	{
		REQUIRE(mapper.getEncodingFromString("utf-8") == SC_CP_UTF8);
	}

	SECTION("'utf8' returns SC_CP_UTF8")
	{
		REQUIRE(mapper.getEncodingFromString("utf8") == SC_CP_UTF8);
	}

	SECTION("'UTF-8' returns SC_CP_UTF8 (case insensitive)")
	{
		REQUIRE(mapper.getEncodingFromString("UTF-8") == SC_CP_UTF8);
	}
}

TEST_CASE("EncodingMapper getEncodingFromString encoding aliases", "[encoding]")
{
	const EncodingMapper& mapper = EncodingMapper::getInstance();

	SECTION("'windows-1252' returns 1252")
	{
		REQUIRE(mapper.getEncodingFromString("windows-1252") == 1252);
	}

	SECTION("'big5' returns 950")
	{
		REQUIRE(mapper.getEncodingFromString("big5") == 950);
	}

	SECTION("'gb2312' returns 936")
	{
		REQUIRE(mapper.getEncodingFromString("gb2312") == 936);
	}

	SECTION("'Shift_JIS' returns 932")
	{
		REQUIRE(mapper.getEncodingFromString("Shift_JIS") == 932);
	}

	SECTION("'ISO-8859-1' returns 28591")
	{
		REQUIRE(mapper.getEncodingFromString("ISO-8859-1") == 28591);
	}

	SECTION("'koi8_r' returns 20866")
	{
		REQUIRE(mapper.getEncodingFromString("koi8_r") == 20866);
	}

	SECTION("'euc-kr' returns 51949")
	{
		REQUIRE(mapper.getEncodingFromString("euc-kr") == 51949);
	}
}

TEST_CASE("EncodingMapper getEncodingFromString unknown encoding", "[encoding]")
{
	const EncodingMapper& mapper = EncodingMapper::getInstance();

	SECTION("Unknown encoding returns -1")
	{
		REQUIRE(mapper.getEncodingFromString("nonexistent-encoding") == -1);
	}

	SECTION("Empty string returns -1")
	{
		REQUIRE(mapper.getEncodingFromString("") == -1);
	}

	SECTION("nullptr returns -1 for isInListA")
	{
		REQUIRE(mapper.getEncodingFromString(nullptr) == -1);
	}
}

TEST_CASE("EncodingMapper roundtrip index-encoding", "[encoding]")
{
	const EncodingMapper& mapper = EncodingMapper::getInstance();

	// For any valid index, getting the encoding and then the index back should give original
	int encoding = mapper.getEncodingFromIndex(0);
	if (encoding != -1)
	{
		int index = mapper.getIndexFromEncoding(encoding);
		REQUIRE(index == 0);
	}

	encoding = mapper.getEncodingFromIndex(5);
	if (encoding != -1)
	{
		int index = mapper.getIndexFromEncoding(encoding);
		REQUIRE(index == 5);
	}
}

TEST_CASE("isInListA helper function", "[encoding]")
{
	SECTION("Token found in space-separated list")
	{
		REQUIRE(isInListA("utf-8", "utf-8 utf8") == true);
	}

	SECTION("Token found (second item)")
	{
		REQUIRE(isInListA("utf8", "utf-8 utf8") == true);
	}

	SECTION("Token not found")
	{
		REQUIRE(isInListA("ascii", "utf-8 utf8") == false);
	}

	SECTION("Case insensitive comparison")
	{
		REQUIRE(isInListA("UTF-8", "utf-8 utf8") == true);
	}

	SECTION("Null token returns false")
	{
		REQUIRE(isInListA(nullptr, "utf-8 utf8") == false);
	}

	SECTION("Null list returns false")
	{
		REQUIRE(isInListA("utf-8", nullptr) == false);
	}

	SECTION("Both null returns false")
	{
		REQUIRE(isInListA(nullptr, nullptr) == false);
	}

	SECTION("Empty list returns false")
	{
		REQUIRE(isInListA("utf-8", "") == false);
	}

	SECTION("Single-item list")
	{
		REQUIRE(isInListA("latin1", "latin1") == true);
	}
}
