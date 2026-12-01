#pragma once

#include <cstddef>
#include <string>

/**
@brief Ставит таймауты на сокет
@param socket дескриптор сокета
@param seconds таймаут в секундах
*/
void setSocketTimeouts(int socket, int seconds);

/**
@brief Отправляет все данные через сокет
@param socket дескриптор сокета
@param data данные для отправки
*/
void sendAll(int socket, const std::string& data);

/**
@brief Принимает сообщение из сокета
@param socket дескриптор сокета
@return принятая строка
*/
std::string recvMessage(int socket);

/**
@brief Принимает ровно size байт в буфер
@param socket дескриптор сокета
@param buffer буфер для приёма
@param size количество байт
*/
void recvExact(int socket, void* buffer, std::size_t size);
