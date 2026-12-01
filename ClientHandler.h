#pragma once

#include <string>

#include "AuthBase.h"
#include "Calculator.h"
#include "Logger.h"

/**
@brief Обработчик одного клиентского соединения
*/
class ClientHandler {
public:
    /**
    @brief Конструктор обработчика
    @param socket сокет клиента
    @param peer адрес клиента
    @param logger журнал
    @param auth база пользователей
    */
    ClientHandler(
        int socket,
        const std::string& peer,
        Logger& logger,
        const AuthBase& auth
    );

    /**
    @brief Аутентификация и обработка векторов
    */
    void handle();

private:
    int clientSocket;      /**< @brief сокет клиента */
    std::string peer;      /**< @brief адрес клиента */
    Logger& logger;        /**< @brief журнал */
    const AuthBase& auth;  /**< @brief база пользователей */
    Calculator calculator; /**< @brief калькулятор */
    std::string login;     /**< @brief логин клиента */

    /**
    @brief Проверяет логин и хеш клиента
    @return true если аутентификация успешна
    */
    bool authenticate();

    /**
    @brief Принимает векторы и отправляет результаты
    */
    void processVectors();
};
