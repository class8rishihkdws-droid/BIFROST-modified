#include "utilities.hpp"

Bytes cppIntToBytes(cpp_int num)
{
    Bytes bytes;

    if(num == 0)
    {
        bytes.push_back(0);
        return bytes;
    }

    while(num > 0)
    {
        Byte byte = static_cast<Byte>(num & 0xFF);
        bytes.insert(bytes.begin(), byte);
        num >>= 8;
    }

    return bytes;
}

cpp_int bytesToCppInt(const Bytes& bytes)
{
    cpp_int num = 0;

    for(Byte byte : bytes)
    {
        num <<= 8;
        num += byte;
    }

    return num;
}

std::string bytesToHex(const Bytes& bytes)
{
    const char* hexChars = "0123456789abcdef";

    std::string hex;

    for(Byte byte : bytes)
    {
        hex += hexChars[(byte >> 4) & 0x0F];
        hex += hexChars[byte & 0x0F];
    }

    return hex;
}

Bytes hexToBytes(const std::string& hex)
{
    Bytes bytes;

    std::string cleanHex = hex;

    if(cleanHex.length() % 2 != 0)
    {
        cleanHex = "0" + cleanHex;
    }

    for(std::size_t i = 0; i < cleanHex.length(); i += 2)
    {
        std::string part = cleanHex.substr(i, 2);

        Byte byte = static_cast<Byte>(
            std::strtol(part.c_str(), nullptr, 16)
        );

        bytes.push_back(byte);
    }

    return bytes;
}

Bytes stringToBytes(const std::string& str)
{
    return Bytes(str.begin(), str.end());
}

std::string bytesToString(const Bytes& bytes)
{
    return std::string(bytes.begin(), bytes.end());
}

Bytes resizeBytes(const Bytes& bytes, std::size_t nBytes)
{
    if(bytes.size() >= nBytes)
    {
        return Bytes(bytes.end() - nBytes, bytes.end());
    }

    Bytes padded(nBytes, 0);

    std::size_t start = nBytes - bytes.size();

    for(std::size_t i = 0; i < bytes.size(); i++)
    {
        padded[start + i] = bytes[i];
    }

    return padded;
}

void printBytes(const Bytes& bytes)
{
    for(Byte byte : bytes)
    {
        std::printf("%02x ", byte);
    }

    std::cout << std::endl;
}