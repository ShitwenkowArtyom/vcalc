#pragma once

#include <stdexcept>
#include <string>

/**
@brief Базовое исключение сервера
*/
class ServerError : public std::runtime_error {
public:
    /**
    @brief Конструктор исключения
    @param msg текст ошибки
    */
    explicit ServerError(const std::string& msg) : std::runtime_error(msg) {}
};

/**
@brief Ошибка работы с файлами
*/
class FileError : public ServerError {
public:
    /**
    @brief Конструктор исключения
    @param msg текст ошибки
    */
    explicit FileError(const std::string& msg) : ServerError(msg) {}
};

/**
@brief Ошибка аутентификации или формата базы
*/
class AuthError : public ServerError {
public:
    /**
    @brief Конструктор исключения
    @param msg текст ошибки
    */
    explicit AuthError(const std::string& msg) : ServerError(msg) {}
};

/**
@brief Сетевая ошибка
*/
class NetworkError : public ServerError {
public:
    /**
    @brief Конструктор исключения
    @param msg текст ошибки
    */
    explicit NetworkError(const std::string& msg) : ServerError(msg) {}
};
