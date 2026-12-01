#include "CryptoAuth.h"

#include <cryptopp/filters.h>
#include <cryptopp/hex.h>
#include <cryptopp/sha.h>

#include <string>

bool CryptoAuth::isHexUpper(const std::string& s) {
    if (s.empty()) {
        return false;
    }

    for (char c : s) {
        bool digit = (c >= '0' && c <= '9');
        bool letter = (c >= 'A' && c <= 'F');

        if (!digit && !letter) {
            return false;
        }
    }

    return true;
}

bool CryptoAuth::verifyHashSha1(
    const std::string& hashHex,
    const std::string& saltHex,
    const std::string& password
) {
    try {
        std::string data = saltHex + password;
        std::string binary;

        CryptoPP::SHA1 sha1;
        CryptoPP::StringSource(
            data, true,
            new CryptoPP::HashFilter(sha1, new CryptoPP::StringSink(binary))
        );

        std::string hex;
        CryptoPP::StringSource(
            binary, true,
            new CryptoPP::HexEncoder(new CryptoPP::StringSink(hex))
        );

        return hex == hashHex;
    } catch (const CryptoPP::Exception&) {
        return false;
    }
}
