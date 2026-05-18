#pragma once

#include "typedefs.hpp"

extern cpp_int prime;
extern cpp_int generator;

constexpr int nBytes = 8;

class Diffie_Hellman {
private:
    Bytes private_key;

public:
    Bytes public_key;

    Diffie_Hellman();

    cpp_int mod_exp(cpp_int base, cpp_int exp, cpp_int mod);

    Bytes generate_public_key();

    Bytes compute_shared_secret(const Bytes& other_public_key);

    Bytes resizeKey(const Bytes& key, const int nBytes);
};