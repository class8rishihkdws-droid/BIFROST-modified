#include "random.hpp"

Bytes Random::generateRandomBytes(std::size_t num_bytes)
{
    Bytes buffer(num_bytes);

    static std::random_device rd;
    static std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(0, 255);

    for(std::size_t i = 0; i < num_bytes; ++i)
    {
        buffer[i] = static_cast<Byte>(dist(gen));
    }

    return buffer;
}

cpp_int Random::generateRandomNumber(unsigned int bits)
{
    std::size_t num_bytes = (bits + 7) / 8;

    Bytes bytes = generateRandomBytes(num_bytes);

    cpp_int num = bytesToCppInt(bytes);

    return num % (cpp_int(1) << bits);
}

cpp_int Random::generateLargePrime(unsigned int bits)
{
    cpp_int candidate;

    while(true)
    {
        candidate = generateRandomNumber(bits);

        if(candidate % 2 == 0)
        {
            candidate++;
        }

        if(miller_rabin(candidate))
        {
            return candidate;
        }
    }
}

cpp_int Random::power_mod(cpp_int base, cpp_int exp, cpp_int mod)
{
    cpp_int result = 1;

    base = base % mod;

    while(exp > 0)
    {
        if(exp % 2 == 1)
        {
            result = (result * base) % mod;
        }

        exp >>= 1;
        base = (base * base) % mod;
    }

    return result;
}

bool Random::miller_rabin(cpp_int n, int k)
{
    if(n <= 1 || n == 4) return false;
    if(n <= 3) return true;
    if(n % 2 == 0) return false;

    cpp_int d = n - 1;
    int r = 0;

    while(d % 2 == 0)
    {
        d /= 2;
        r++;
    }

    for(int i = 0; i < k; i++)
    {
        cpp_int a = 2 + (generateRandomNumber(256) % (n - 4));

        cpp_int x = power_mod(a, d, n);

        if(x == 1 || x == n - 1)
        {
            continue;
        }

        bool composite = true;

        for(int j = 1; j < r; j++)
        {
            x = power_mod(x, 2, n);

            if(x == n - 1)
            {
                composite = false;
                break;
            }
        }

        if(composite)
        {
            return false;
        }
    }

    return true;
}