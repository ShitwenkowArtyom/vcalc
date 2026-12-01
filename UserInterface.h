#pragma once

#include <string>

#include "Params.h"

/**
@brief Разбор параметров командной строки
*/
class UserInterface {
public:
    UserInterface();

    /**
    @brief Разбирает аргументы и запускает сервер
    @param argc количество аргументов
    @param argv массив аргументов
    */
    void run(int argc, const char** argv);

    /**
    @brief Возвращает текст справки
    @return текст справки
    */
    std::string getDescription() const;

    /**
    @brief Разбирает аргументы командной строки
    @param argc количество аргументов
    @param argv массив аргументов
    @return true если нужно запустить сервер, false для справки
    @throws ServerError при неизвестном параметре или некорректном порте
    */
    bool parse(int argc, const char** argv);

private:
    Params params; /**< @brief параметры запуска */
};
