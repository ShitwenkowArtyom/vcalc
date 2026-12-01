#pragma once

#include <cstdint>
#include <vector>

/** @brief Вектор целых чисел */
typedef std::vector<std::int32_t> Vector;

/**
@brief Калькулятор среднего арифметического
*/
class Calculator {
public:
    /**
    @brief Вычисляет среднее арифметическое вектора
    @param v вектор чисел
    @return среднее значение
    @throws ServerError если вектор пустой
    */
    std::int32_t average(const Vector& v) const;
};
