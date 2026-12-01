#pragma once

#include "AuthBase.h"
#include "Logger.h"
#include "Params.h"

/**
@brief TCP-сервер
*/
class Server {
public:
    /**
    @brief Конструктор сервера
    @param logger журнал
    @param auth база пользователей
    */
    Server(Logger& logger, const AuthBase& auth);

    /**
    @brief Принимает соединения и запускает обработчики
    @param params параметры запуска
    */
    void run(const Params& params);

private:
    Logger& logger;       /**< @brief журнал */
    const AuthBase& auth; /**< @brief база пользователей */
};
