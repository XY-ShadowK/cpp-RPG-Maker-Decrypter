#pragma once

#ifndef _DETECTKEY_HPP_
#define _DETECTKEY_HPP_

#include "include/config.h"

#include <string>
#include <cinttypes>

#include "include/types.hpp"
#include "include/crypt.hpp"

constexpr const char* defaultEncryptionKeyName = "encryptionKey";

std::string detectKeyFromJson(const std::string& filename);
std::string detectKeyFromEncryptedImage(const std::string& filename, bool ignoreFakeHeader = true, const byte* const fakeHeader = defaultFakeHeaderBytes.data()
, const TypeFileLength lengthEncryptionByte = defaultLengthEncryptionByte, const TypeFileLength lengthFakeHeader = defaultLengthFakeHeader);
std::string detectKeyFromFile(const std::string& filename, bool ignoreFakeHeader = true, const byte* const fakeHeader = defaultFakeHeaderBytes.data()
, const TypeFileLength lengthEncryptionByte = defaultLengthEncryptionByte, const TypeFileLength lengthFakeHeader = defaultLengthFakeHeader);

#endif