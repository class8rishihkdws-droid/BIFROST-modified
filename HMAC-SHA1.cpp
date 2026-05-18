#include "HMAC_SHA1.hpp"

#include <openssl/hmac.h>
#include <openssl/evp.h>

Bytes hmac_sha1(
    const Bytes& key,
    const Bytes& message
)
{
    unsigned int len = 0;

    unsigned char digest[EVP_MAX_MD_SIZE];

    HMAC(
        EVP_sha1(),
        key.data(),
        static_cast<int>(key.size()),
        message.data(),
        message.size(),
        digest,
        &len
    );

    return Bytes(digest, digest + len);
}