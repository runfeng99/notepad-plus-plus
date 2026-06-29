#include <cstdint>
#include <cstring>
#include <string>
#include "catch.hpp"

// Include the SHA-256 implementation header
#include "sha-256.h"

static std::string hashToHex(const uint8_t hash[32])
{
	char hex[65];
	for (int i = 0; i < 32; ++i)
		snprintf(hex + i * 2, 3, "%02x", hash[i]);
	hex[64] = '\0';
	return std::string(hex);
}

TEST_CASE("SHA-256 empty string", "[sha256]")
{
	uint8_t hash[32];
	calc_sha_256(hash, "", 0);
	REQUIRE(hashToHex(hash) == "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
}

TEST_CASE("SHA-256 single character 'a'", "[sha256]")
{
	uint8_t hash[32];
	const char* input = "a";
	calc_sha_256(hash, input, strlen(input));
	REQUIRE(hashToHex(hash) == "ca978112ca1bbdcafac231b39a23dc4da786eff8147c4e72b9807785afee48bb");
}

TEST_CASE("SHA-256 'abc'", "[sha256]")
{
	uint8_t hash[32];
	const char* input = "abc";
	calc_sha_256(hash, input, strlen(input));
	REQUIRE(hashToHex(hash) == "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
}

TEST_CASE("SHA-256 longer string", "[sha256]")
{
	uint8_t hash[32];
	const char* input = "abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq";
	calc_sha_256(hash, input, strlen(input));
	REQUIRE(hashToHex(hash) == "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
}

TEST_CASE("SHA-256 numeric string", "[sha256]")
{
	uint8_t hash[32];
	const char* input = "12345678901234567890123456789012345678901234567890123456789012345678901234567890";
	calc_sha_256(hash, input, strlen(input));
	REQUIRE(hashToHex(hash) == "f371bc4a311f2b009eef952dd83ca80e2b60026c8e935592d0f9c308453c813e");
}

TEST_CASE("SHA-256 exactly 64 bytes (one full block)", "[sha256]")
{
	uint8_t hash[32];
	const char* input = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
	REQUIRE(strlen(input) == 64);
	calc_sha_256(hash, input, strlen(input));
	// Just verify it produces a valid 32-byte hash without crashing
	std::string hex = hashToHex(hash);
	REQUIRE(hex.length() == 64);
}

TEST_CASE("SHA-256 consistency", "[sha256]")
{
	uint8_t hash1[32], hash2[32];
	const char* input = "consistency test";
	calc_sha_256(hash1, input, strlen(input));
	calc_sha_256(hash2, input, strlen(input));
	REQUIRE(memcmp(hash1, hash2, 32) == 0);
}

TEST_CASE("SHA-256 different inputs produce different hashes", "[sha256]")
{
	uint8_t hash1[32], hash2[32];
	const char* input1 = "hello";
	const char* input2 = "world";
	calc_sha_256(hash1, input1, strlen(input1));
	calc_sha_256(hash2, input2, strlen(input2));
	REQUIRE(memcmp(hash1, hash2, 32) != 0);
}
