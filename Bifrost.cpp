#include "typedefs.hpp"
#include "utilities.hpp"
#include "random.hpp"
#include "HMAC_SHA1.hpp"
#include "DiffieHellman.hpp"

#include <iostream>
#include <fstream>
#include <string>
#include <ctime>
#include <stdexcept>

#include <cpr/cpr.h>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

std::string generateTOTP(const Bytes& key)
{
    std::time_t timestamp = std::time(nullptr);

    cpp_int timestep = timestamp / 30;

    Bytes message = cppIntToBytes(timestep);

    Bytes hmac_bytes = hmac_sha1(key, message);

    int offset = hmac_bytes[hmac_bytes.size() - 1] & 0x0F;

    Bytes sample_bytes;

    for(int i = offset; i < offset + 4; i++)
    {
        sample_bytes.push_back(hmac_bytes[i]);
    }

    sample_bytes[0] &= 0x7F;

    cpp_int sample = bytesToCppInt(sample_bytes);

    int OTP = (sample % 1000000).convert_to<int>();

    std::string otp_string = std::to_string(OTP);

    while(otp_string.length() < 6)
    {
        otp_string = "0" + otp_string;
    }

    return otp_string;
}

int main()
{
    try
    {
        std::string registrationCode;

        std::cout << "Enter 6-digit registration code: ";
        std::cin >> registrationCode;

        if(registrationCode.length() != 6)
        {
            throw std::runtime_error(
                "Registration code must be 6 digits."
            );
        }

        Diffie_Hellman bifrostDH;

        Bytes bifrostPublicKeyBytes =
            bifrostDH.public_key;

        std::string bifrostPublicKeyHex =
            bytesToHex(bifrostPublicKeyBytes);

        json requestBody;

        requestBody["bifrost-public-key"] =
            bifrostPublicKeyHex;

        std::string url =
            "http://localhost:8080/signup/" +
            registrationCode;

        std::cout << "\nSending POST request to:\n";
        std::cout << url << std::endl;

        std::cout << "\nBifrost public key:\n";
        std::cout << bifrostPublicKeyHex << std::endl;

        cpr::Response response = cpr::Post(
            cpr::Url{url},
            cpr::Body{requestBody.dump()},
            cpr::Header{
                {"Content-Type", "application/json"}
            }
        );

        if(response.error)
        {
            throw std::runtime_error(
                response.error.message
            );
        }

        if(response.status_code != 200)
        {
            std::cout << "\nServer response:\n";
            std::cout << response.text << std::endl;

            throw std::runtime_error(
                "Server returned status code " +
                std::to_string(response.status_code)
            );
        }

        json responseJson =
            json::parse(response.text);

        if(!responseJson.contains("server-public-key"))
        {
            throw std::runtime_error(
                "Response JSON does not contain server-public-key."
            );
        }

        std::string serverPublicKeyHex =
            responseJson["server-public-key"];

        Bytes serverPublicKeyBytes =
            hexToBytes(serverPublicKeyHex);

        Bytes sharedSecretKey =
            bifrostDH.compute_shared_secret(serverPublicKeyBytes);

        std::string sharedSecretHex =
            bytesToHex(sharedSecretKey);

        std::ofstream file("shared_secret.txt");

        if(!file)
        {
            throw std::runtime_error(
                "Could not create shared_secret.txt"
            );
        }

        file << sharedSecretHex;
        file.close();

        std::string otp =
            generateTOTP(sharedSecretKey);

        std::cout << "\nServer public key:\n";
        std::cout << serverPublicKeyHex << std::endl;

        std::cout << "\nShared secret saved in shared_secret.txt as lowercase hex."
                  << std::endl;

        std::cout << "\nShared secret hex:\n";
        std::cout << sharedSecretHex << std::endl;

        std::cout << "\nGenerated OTP: "
                  << otp
                  << std::endl;
    }
    catch(const std::exception& e)
    {
        std::cerr << "\nError: "
                  << e.what()
                  << std::endl;

        return 1;
    }

    return 0;
}