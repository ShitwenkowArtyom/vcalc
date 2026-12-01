#pragma once

#include <string>

/**
@brief Параметры запуска сервера
*/
struct Params {
    std::string authFile = "~/base/vcalc.conf"; /**< @brief файл базы пользователей */
    std::string logFile = "~/log/vcalc.log";    /**< @brief файл журнала */
    int port = 33333;                           /**< @brief порт сервера */
};
