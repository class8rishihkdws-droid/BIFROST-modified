#pragma once

#include "utilities.hpp"

#include <random>
#include <cstddef>

class Random {
public:
    static Bytes generateRandomBytes(std::size_t num_bytes);

    static cpp_int generateRandomNumber(unsigned int bits);

    static cpp_int generateLargePrime(unsigned int bits);

private:
    static cpp_int power_mod(cpp_int base, cpp_int exp, cpp_int mod);

    static bool miller_rabin(cpp_int n, int k = 40);
};