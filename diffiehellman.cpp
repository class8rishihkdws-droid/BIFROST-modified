#include "DiffieHellman.hpp"
#include "random.hpp"
#include "utilities.hpp"

cpp_int prime = 775145549137931;
cpp_int generator = 23;

Diffie_Hellman::Diffie_Hellman()
{
    private_key = Random::generateRandomBytes(nBytes);
    public_key = generate_public_key();
}

cpp_int Diffie_Hellman::mod_exp(cpp_int base, cpp_int exp, cpp_int mod)
{
    cpp_int ans = 1;

    while(exp != 0)
    {
        if(exp & 1)
        {
            ans = (ans * base) % mod;
        }

        base = (base * base) % mod;
        exp >>= 1;
    }

    return ans;
}

Bytes Diffie_Hellman::generate_public_key()
{
    cpp_int private_key_int = bytesToCppInt(private_key);

    cpp_int public_key_int =
        mod_exp(generator, private_key_int, prime);

    return cppIntToBytes(public_key_int);
}

Bytes Diffie_Hellman::compute_shared_secret(
    const Bytes& other_public_key
)
{
    cpp_int other_public_key_int =
        bytesToCppInt(other_public_key);

    cpp_int private_key_int =
        bytesToCppInt(private_key);

    cpp_int shared_secret_int =
        mod_exp(other_public_key_int, private_key_int, prime);

    Bytes shared_secret =
        cppIntToBytes(shared_secret_int);

    return resizeKey(shared_secret, nBytes);
}

Bytes Diffie_Hellman::resizeKey(const Bytes& key, const int nBytes)
{
    return resizeBytes(key, nBytes);
}