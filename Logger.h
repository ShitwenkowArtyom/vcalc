#pragma once

#include <fstream>
#include <string>

/**
@brief Журнал событий сервера
*/
class Logger {
public:
    Logger() = delete;

    /**
    @brief Открывает файл журнала
    @param fileName путь к файлу
    */
    Logger(const std::string& fileName);

    /**
    @brief Записывает сообщение об ошибке
    @param msg текст сообщения
    */
    void logError(const std::string& msg);

    /**
    @brief Записывает предупреждение
    @param msg текст сообщения
    */
    void logWarning(const std::string& msg);

    /**
    @brief Записывает информационное сообщение
    @param msg текст сообщения
    */
    void logInfo(const std::string& msg);

private:
    std::ofstream file; /**< @brief поток записи в файл */

    /**
    @brief Записывает строку с уровнем и временем
    @param level уровень сообщения
    @param msg текст сообщения
    */
    void write(const std::string& level, const std::string& msg);
};
