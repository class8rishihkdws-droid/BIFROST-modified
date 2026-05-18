#pragma once

#include "typedefs.hpp"

#include <string>
#include <iostream>
#include <cstdio>
#include <cstdlib>

Bytes cppIntToBytes(cpp_int num);
cpp_int bytesToCppInt(const Bytes& bytes);

std::string bytesToHex(const Bytes& bytes);
Bytes hexToBytes(const std::string& hex);

Bytes stringToBytes(const std::string& str);
std::string bytesToString(const Bytes& bytes);

Bytes resizeBytes(const Bytes& bytes, std::size_t nBytes);

void printBytes(const Bytes& bytes);