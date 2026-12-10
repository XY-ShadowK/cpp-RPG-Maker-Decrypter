#pragma once

#ifndef _UTILS_HPP_
#define _UTILS_HPP_

#include "include/config.h"

#include <cinttypes>
#include <type_traits>
#include <array>

#include "include/types.hpp"

template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr TypeVariableLength numDigit2NBased(T num, const TypeVariableLength base) noexcept {
    if(num == 0)
        return 1;
    TypeVariableLength numDigit = 0;
    do {
        num /= base;
        numDigit ++;
    }
    while(num);
    return numDigit;
}

constexpr TypeVariableLength NUM_HEX_DIGIT_FOR_BIN_BYTE = numDigit2NBased(0b11111111U, 16U);
constexpr TypeVariableLength NUM_BIT_FOR_HEX_DIGIT = numDigit2NBased(0xFU, 2U);
constexpr byte BASE_HEX_A = 'A' - 10U;
constexpr byte BASE_HEX_LOWERCASE_A = 'a' - 10U;
constexpr byte BASE_HEX_BIT = 0xFU;
constexpr const char* HEX_DIGITS_LOWERCASE = "0123456789abcdef";

template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr bool checkHex(const char* const hexStr, const TypeVariableLength length) noexcept {
    if(NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(T) < length)
        return false;
    for(TypeVariableLength i = 0;i < length;i ++)
        if(hexStr[i] < '0' || (hexStr[i] > '9' && hexStr[i] < 'A') || (hexStr[i] > 'F' && hexStr[i] < 'a') || hexStr[i] > 'f')
            return false;
    return true;
}

template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr T hex2Dec(const char* const hexStr, const TypeVariableLength length) noexcept {
    T res = 0;
    byte temp = 0;
    for(TypeVariableLength i = 0;i < length;i ++) {
        if(hexStr[i] >= '0' && hexStr[i] <= '9')
            temp = hexStr[i] - '0';
        else if(hexStr[i] >= 'A' && hexStr[i] <= 'F')
            temp = hexStr[i] - BASE_HEX_A;
        else if(hexStr[i] >= 'a' && hexStr[i] <= 'f')
            temp = hexStr[i] - BASE_HEX_LOWERCASE_A;
        res <<= NUM_BIT_FOR_HEX_DIGIT;
        res ^= temp;
    }
    return res;
}

template<typename T, typename = std::enable_if_t<std::is_integral_v<T>>>
constexpr std::array<char, NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(T)> dec2Hex(T dec) noexcept {
    std::array<char, NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(T)> hexStr{};
    // 无符号溢出是标准定义行为
    for(TypeVariableLength i = NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(T) - 1;i < NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(T);i --) {
        hexStr[i] = HEX_DIGITS_LOWERCASE[dec & BASE_HEX_BIT];
        dec >>= NUM_BIT_FOR_HEX_DIGIT;
    }
    return hexStr;
}

#endif