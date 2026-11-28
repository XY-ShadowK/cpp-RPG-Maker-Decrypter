#include <fstream>
#include <cstdio>

#include "File_Path.hpp"

#include "include/detectKey.hpp"
#include "include/config.hpp"
#include "include/JsonProcessor.hpp"
#include "include/file.hpp"

using std::string;
using std::to_string;
using std::array;
using std::ifstream;
using std::ios;
using WindowsRub::File::getFilePathU8;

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

string detectKeyFromEncryptedImage(const string& filename, bool ignoreFakeHeader, const byte* const fakeHeader, const uint32_t lengthHeader) {
    ifstream fin(getFilePathU8(filename), ios::in | ios::binary);
    if(!fin.is_open())
        return "open " + filename + " failed.";
    if(getFileLength(fin) < lengthHeader * 2)
        return "image shorter than " + to_string(lengthHeader * 2) + " bytes.";
    
    if(!ignoreFakeHeader && !checkFakeHeader(fin, fakeHeader, lengthHeader))
        return "image fake header not match.";

    static array<byte, defaultLengthHeader> key{};
    fin.seekg(lengthHeader, ios::beg);
    fin.read((char*)key.data(), lengthHeader);
    fin.close();
    xorBytes(key.data(), defaultPNGHeaderBytes.data(), key.data(), lengthHeader);
    const array<char, defaultLengthHeader * NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(byte)>& keyStrArr = generateHeaderStr(key.data(), lengthHeader);
    string keyStr(keyStrArr.data(), lengthHeader * NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(byte));
    return keyStr;
}

std::string detectKeyFromFile(const std::string& filename, bool ignoreFakeHeader, const byte* const fakeHeader, const uint32_t lengthHeader) {
    size_t pos = filename.rfind('.');
    if(pos == string::npos)
        return "can not judge type of file without extension.";
    pos ++;
    if(matchTypeExtension("json", filename.substr(pos)))
        return detectKeyFromJson(filename);
    if(matchTypeMappedExtension("image", filename.substr(pos)))
        return detectKeyFromEncryptedImage(filename, ignoreFakeHeader, fakeHeader, lengthHeader);
    return "can not detect key from this file.";
}