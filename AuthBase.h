#pragma once

#include <cstddef>
#include <map>
#include <string>

/**
@brief База пользователей (строки формата логин:пароль)
*/
class AuthBase {
public:
    /**
    @brief Загружает базу из файла
    @param fileName путь к файлу
    @throws FileError если файл не открылся
    @throws AuthError если строка без двоеточия
    */
    void load(const std::string& fileName);

    /**
    @brief Ищет пароль по логину
    @param login логин пользователя
    @param password сюда записывается найденный пароль
    @return true если пользователь найден
    */
    bool getPassword(const std::string& login, std::string& password) const;

    /**
    @brief Возвращает количество пользователей
    @return количество пользователей в базе
    */
    std::size_t size() const;

private:
    std::map<std::string, std::string> base; /**< @brief хранилище логин-пароль */
};
