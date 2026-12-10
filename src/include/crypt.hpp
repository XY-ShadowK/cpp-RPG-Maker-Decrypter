#pragma once

#ifndef _CRYPT_HPP_
#define _CRYPT_HPP_

#include "include/config.h"

#include <cinttypes>
#include <fstream>
#include <array>
#include <vector>
#include <unordered_map>

#include "File_Path.hpp"

#include "include/types.hpp"
#include "include/utils.hpp"

constexpr TypeFileLength defaultLengthHeader = 16U;
constexpr TypeFileLength defaultLengthFakeHeader = defaultLengthHeader;
constexpr TypeFileLength defaultLengthEncryptionByte = defaultLengthHeader;
constexpr const char* defaultSignature = "5250474d56000000";
constexpr const char* defaultVersion = "000301";
constexpr const char* defaultRemain = "0000000000";
constexpr const char* defaultHeaderStr = "5250474d56000000" "000301" "0000000000";
constexpr const char* defaultPNGHeaderStr = "89504E470D0A1A0A0000000D49484452";

constexpr std::array<byte, defaultLengthHeader> generateHeader(const char* const headerStr, const TypeFileLength lengthHeader = defaultLengthHeader) noexcept {
    std::array<byte, defaultLengthHeader> header{};
    for(TypeFileLength i = 0;i < lengthHeader;i ++)
        if(checkHex<byte>(headerStr + i * NUM_HEX_DIGIT_FOR_BIN_BYTE, NUM_HEX_DIGIT_FOR_BIN_BYTE))
            header[i] = hex2Dec<byte>(headerStr + i * NUM_HEX_DIGIT_FOR_BIN_BYTE, NUM_HEX_DIGIT_FOR_BIN_BYTE);
    return header;
}

constexpr std::array<char, defaultLengthHeader * NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(byte)> generateHeaderStr(const byte* const header, const TypeFileLength lengthHeader = defaultLengthHeader) {
    std::array<char, defaultLengthHeader * NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(byte)> headerStr{};
    for(TypeFileLength i = 0;i < lengthHeader;i ++) {
        const std::array<char, NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(byte)>& headerByteStr = dec2Hex(header[i]);
        std::copy(headerByteStr.begin(), headerByteStr.end(), headerStr.begin() + i * NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(byte));
    }
    return headerStr;
}

constexpr std::array<byte, defaultLengthFakeHeader> defaultFakeHeaderBytes = generateHeader(defaultHeaderStr);
constexpr std::array<byte, defaultLengthEncryptionByte> defaultPNGHeaderBytes = generateHeader(defaultPNGHeaderStr);

bool checkFakeHeader(std::ifstream& fin, const byte* const RPGMakerHeader, const TypeFileLength lengthFakeHeader);
void xorBytes(const byte* const byte1, const byte* const byte2, byte* const byteResult, const TypeFileLength lengthBytes);

void encrypt(const std::vector<WindowsRub::File::FilePath>& files, const std::unordered_map<std::string, std::vector<std::string>>& transExtensions, const std::string& pathInput, const std::string& pathOutput
, const byte* const key, const byte* const fakeHeader = defaultFakeHeaderBytes.data(), const TypeFileLength lengthFakeHeader = defaultLengthFakeHeader, const TypeFileLength lengthEncryptionByte = defaultLengthEncryptionByte
, const bool isVerbose = false);
void decrypt(const std::vector<WindowsRub::File::FilePath>& files, const std::unordered_map<std::string, std::vector<std::string>>& transExtensions, const std::string& pathInput, const std::string& pathOutput
, const byte* const key, const byte* const fakeHeader = defaultFakeHeaderBytes.data(), const TypeFileLength lengthFakeHeader = defaultLengthFakeHeader, const TypeFileLength lengthEncryptionByte = defaultLengthEncryptionByte
, const bool ignoreFakeHeader = true, const bool isVerbose = false);
void restoreImage(const std::vector<WindowsRub::File::FilePath>& files, const std::unordered_map<std::string, std::vector<std::string>>& transExtensions, const std::string& pathInput, const std::string& pathOutput
, const byte* const fakeHeader = defaultFakeHeaderBytes.data(), const TypeFileLength lengthFakeHeader = defaultLengthFakeHeader, const TypeFileLength lengthEncryptionByte = defaultLengthEncryptionByte
, const bool ignoreFakeHeader = true, const bool isVerbose = false);

#endif