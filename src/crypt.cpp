#include "include/config.h"

#include <cstring>
#include <cstdio>

#include "File_Path.hpp"
#include "File_Utils.hpp"

#include "include/crypt.hpp"
#include "include/file.hpp"
#include "include/config.hpp"

using std::ifstream;
using std::ios;
using std::vector;
using std::string;
using std::unordered_map;
using std::array;
using WindowsRub::File::FilePath;
using WindowsRub::File::getFilePathU8;
using WindowsRub::File::concatFilePath;
using WindowsRub::File::getU8StringFilePath;

// fin get pointer move to lengthFakeHeader
bool checkFakeHeader(ifstream& fin, const byte* const rpgMakerHeader, const TypeFileLength lengthFakeHeader) {
    static array<byte, defaultLengthFakeHeader> fileHeader{};
    fin.seekg(0, ios::beg);
    fin.read((char*)fileHeader.data(), lengthFakeHeader);
    int ret = memcmp(fileHeader.data(), rpgMakerHeader, lengthFakeHeader);
    return ret == 0;
}

void xorBytes(const byte* const byte1, const byte* const byte2, byte* const byteResult, const TypeFileLength lengthBytes) {
    for(TypeFileLength i = 0;i < lengthBytes;i ++)
        byteResult[i] = byte1[i] ^ byte2[i];
}

string getTargetExtension(const unordered_map<string, vector<string>>& transExtensions, const string& extension2Match) {
    for(const auto& [targetExtension, extensions] : transExtensions)
        for(const string& extension : extensions)
            if(extension2Match == extension)
                return targetExtension;
    return "";
}

void encrypt(const vector<FilePath>& files, const unordered_map<string, vector<string>>& transExtensions, const string& pathInput, const string& pathOutput
, const byte* const key, const byte* const fakeHeader, const TypeFileLength lengthFakeHeader, const TypeFileLength lengthEncryptionByte
, const bool isVerbose) {
    const FilePath& filePathInput = getFilePathU8(pathInput);
    const FilePath& filePathOutput = getFilePathU8(pathOutput);
    static ifstream fin;
    static array<byte, defaultLengthEncryptionByte> headerIn{};
    static array<byte, defaultLengthFakeHeader + defaultLengthEncryptionByte> headerOut{};
    memcpy(headerOut.data(), fakeHeader, lengthFakeHeader);
    for(const FilePath& file : files) {
        const string& extension = file.has_extension() ? file.extension().u8string().substr(1) : "";
        const string& targetExtension = getTargetExtension(transExtensions, extension);
        if(targetExtension.empty()) {
            if(isVerbose)
                printf("encrypt: \"%s\" match target extension failed.\n", getU8StringFilePath(file).c_str());
            continue;
        }

        fin.open(concatFilePath(filePathInput, file), ios::in | ios::binary);
        if(!fin.is_open()) {
            fprintf(stderr, "encrypt: open \"%s\" failed.\n", getU8StringFilePath(file).c_str());
            continue;
        }

        const FilePath& filePathTarget = [&file, &targetExtension]() {
            FilePath pathTemp = file;
            pathTemp.replace_extension(getFilePathU8(targetExtension));
            return pathTemp;
        }();
        fin.seekg(0, ios::beg);
        fin.read((char*)headerIn.data(), lengthEncryptionByte);
        xorBytes(headerIn.data(), key, headerOut.data() + lengthFakeHeader, lengthEncryptionByte);
        modifyFileHeader(fin, concatFilePath(filePathOutput, filePathTarget), headerOut.data(), lengthFakeHeader + lengthEncryptionByte, lengthEncryptionByte);
        fin.close();
        if(isVerbose)
            printf("encrypt: \"%s\" => \"%s\"\n", getU8StringFilePath(file).c_str(), getU8StringFilePath(filePathTarget).c_str());
    }
}

void decrypt(const vector<FilePath>& files, const unordered_map<string, vector<string>>& transExtensions, const string& pathInput, const string& pathOutput
, const byte* const key, const byte* const fakeHeader, const TypeFileLength lengthFakeHeader, const TypeFileLength lengthEncryptionByte
, const bool ignoreFakeHeader, const bool isVerbose) {
    const FilePath& filePathInput = getFilePathU8(pathInput);
    const FilePath& filePathOutput = getFilePathU8(pathOutput);
    static ifstream fin;
    static array<byte, defaultLengthEncryptionByte> headerIn{};
    for(const FilePath& file : files) {
        const string& extension = file.has_extension() ? file.extension().u8string().substr(1) : "";
        const string& targetExtension = getTargetExtension(transExtensions, extension);
        if(targetExtension.empty()) {
            if(isVerbose)
                printf("decrypt: \"%s\" match target extension failed.\n", getU8StringFilePath(file).c_str());
            continue;
        }

        fin.open(concatFilePath(filePathInput, file), ios::in | ios::binary);
        if(!fin.is_open()) {
            fprintf(stderr, "decrypt: open \"%s\" failed.\n", getU8StringFilePath(file).c_str());
            continue;
        }
        if(!ignoreFakeHeader && !checkFakeHeader(fin, fakeHeader, lengthFakeHeader)) {
            fprintf(stderr, "decrypt: \"%s\" fake header not match.\n", getU8StringFilePath(file).c_str());
            fin.close();
            continue;
        }

        const FilePath& filePathTarget = [&file, &targetExtension]() {
            FilePath pathTemp = file;
            pathTemp.replace_extension(getFilePathU8(targetExtension));
            return pathTemp;
        }();
        fin.seekg(lengthFakeHeader, ios::beg);
        fin.read((char*)headerIn.data(), lengthEncryptionByte);
        xorBytes(headerIn.data(), key, headerIn.data(), lengthEncryptionByte);
        modifyFileHeader(fin, concatFilePath(filePathOutput, filePathTarget), headerIn.data(), lengthEncryptionByte, lengthFakeHeader + lengthEncryptionByte);
        fin.close();
        if(isVerbose)
            printf("decrypt: \"%s\" => \"%s\"\n", getU8StringFilePath(file).c_str(), getU8StringFilePath(filePathTarget).c_str());
    }
}

void restoreImage(const vector<FilePath>& files, const unordered_map<string, vector<string>>& transExtensions, const string& pathInput, const string& pathOutput
, const byte* const fakeHeader, const TypeFileLength lengthFakeHeader, const TypeFileLength lengthEncryptionByte
, const bool ignoreFakeHeader, const bool isVerbose) {
    const FilePath& filePathInput = getFilePathU8(pathInput);
    const FilePath& filePathOutput = getFilePathU8(pathOutput);
    static ifstream fin;
    for(const FilePath& file : files) {
        const string& extension = file.has_extension() ? file.extension().u8string().substr(1) : "";
        const string& targetExtension = getTargetExtension(transExtensions, extension);
        if(targetExtension.empty()) {
            if(isVerbose)
                printf("restore image: \"%s\" match target extension failed.\n", getU8StringFilePath(file).c_str());
            continue;
        }
        if(!matchTypeExtension("image", targetExtension)) {
            fprintf(stderr, "restore image: \"%s\" , only image can decrypt without key.\n", getU8StringFilePath(file).c_str());
            continue;
        }

        fin.open(concatFilePath(filePathInput, file), ios::in | ios::binary);
        if(!fin.is_open()) {
            fprintf(stderr, "restore image: open \"%s\" failed.\n", getU8StringFilePath(file).c_str());
            continue;
        }
        if(!ignoreFakeHeader && !checkFakeHeader(fin, fakeHeader, lengthFakeHeader)) {
            fprintf(stderr, "restore image: \"%s\" fake header not match.\n", getU8StringFilePath(file).c_str());
            fin.close();
            continue;
        }

        const FilePath& filePathTarget = [&file, &targetExtension]() {
            FilePath pathTemp = file;
            pathTemp.replace_extension(getFilePathU8(targetExtension));
            return pathTemp;
        }();
        modifyFileHeader(fin, concatFilePath(filePathOutput, filePathTarget), defaultPNGHeaderBytes.data(), lengthEncryptionByte, defaultLengthFakeHeader + lengthEncryptionByte);
        fin.close();
        if(isVerbose)
            printf("restore image: \"%s\" => \"%s\"\n", getU8StringFilePath(file).c_str(), getU8StringFilePath(filePathTarget).c_str());
    }
}