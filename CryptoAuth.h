#pragma once

#include <cstddef>
#include <string>

/**
@brief Криптографическая проверка аутентификации
*/
class CryptoAuth {
public:
    static constexpr std::size_t SALT_HEX_LEN = 16; /**< @brief длина соли в hex-символах */
    static constexpr std::size_t HASH_HEX_LEN = 40; /**< @brief длина хеша SHA-1 в hex-символах */

    /**
    @brief Проверяет хеш SHA1(соль + пароль)
    @param hashHex ожидаемый хеш
    @param saltHex соль
    @param password пароль
    @return true если хеш совпал
    */
    static bool verifyHashSha1(
        const std::string& hashHex,
        const std::string& saltHex,
        const std::string& password
    );

    /**
    @brief Проверяет, что строка состоит из hex-символов в верхнем регистре
    @param s проверяемая строка
    @return true если строка корректная
    */
    static bool isHexUpper(const std::string& s);
};
