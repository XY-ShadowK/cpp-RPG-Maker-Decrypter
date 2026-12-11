#include "include/detectKey.hpp"

#include <fstream>
#include <cstdio>

#include "File_Path.hpp"
#include "Stream_Utils.hpp"
#include "include/config.hpp"
#include "include/JsonProcessor.hpp"
#include "include/file.hpp"

using std::string;
using std::to_string;
using std::array;
using std::ifstream;
using std::ios;
using std::streamsize;
using WindowsRub::File::getFilePathU8;
using WindowsRub::StreamUtils::getInStreamDirectLength;

string detectKeyFromJson(const string& filename) {
    JsonProcessor jsonProcessor;
    if(jsonProcessor.readFile(filename)) {
        if(jsonProcessor.isMember(defaultEncryptionKeyName))
            return jsonProcessor[defaultEncryptionKeyName].asString();
        return "encryption key not found.";
    }
    fprintf(stderr, "%s\n", jsonProcessor.getLastError().c_str());
    return "read json failed.";
}

string detectKeyFromEncryptedImage(const string& filename, bool ignoreFakeHeader, const byte* const fakeHeader
, const TypeFileLength lengthEncryptionByte, const TypeFileLength lengthFakeHeader) {
    ifstream fin(getFilePathU8(filename), ios::in | ios::binary);
    if(!fin.is_open())
        return "open " + filename + " failed.";
    const streamsize lengthImage = getInStreamDirectLength(fin);
    if(lengthImage < 0)
        return "get image length failed.";
    if((TypeFileLength)lengthImage < lengthEncryptionByte + lengthFakeHeader)
        return "image shorter than " + to_string(lengthEncryptionByte + lengthFakeHeader) + " bytes.";
    
    if(!ignoreFakeHeader)
        if(const int ret = checkFakeHeader(fin, fakeHeader, lengthFakeHeader);
        ret != 0) {
            if(ret < 0)
                return "read image fake header failed.";
            fin.close();
            return "image fake header not match.";
        }

    static array<byte, defaultLengthEncryptionByte> key{};
    fin.seekg(lengthFakeHeader, ios::beg);
    fin.read((char*)key.data(), lengthEncryptionByte);
    if(fin.fail())
        return "detect key: read \"" + filename + "\" failed.";
    fin.close();
    xorBytes(key.data(), defaultPNGHeaderBytes.data(), key.data(), lengthEncryptionByte);
    const array<char, defaultLengthEncryptionByte * NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(byte)>& keyStrArr = generateHeaderStr(key.data(), lengthEncryptionByte);
    string keyStr(keyStrArr.data(), lengthEncryptionByte * NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(byte));
    return keyStr;
}

std::string detectKeyFromFile(const std::string& filename, bool ignoreFakeHeader, const byte* const fakeHeader
, const TypeFileLength lengthEncryptionByte, const TypeFileLength lengthFakeHeader) {
    size_t pos = filename.rfind('.');
    if(pos == string::npos)
        return "can not judge type of file without extension.";
    pos ++;
    if(matchTypeExtension("json", filename.substr(pos)))
        return detectKeyFromJson(filename);
    if(matchTypeMappedExtension("image", filename.substr(pos)))
        return detectKeyFromEncryptedImage(filename, ignoreFakeHeader, fakeHeader, lengthEncryptionByte, lengthFakeHeader);
    return "can not detect key from this file.";
}