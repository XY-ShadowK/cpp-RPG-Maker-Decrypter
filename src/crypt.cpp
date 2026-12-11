#include "include/crypt.hpp"

#include <cstring>
#include <cstdio>

#include "File_Path.hpp"
#include "File_Utils.hpp"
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
int checkFakeHeader(ifstream& fin, const byte* const rpgMakerHeader, const TypeFileLength lengthFakeHeader) {
    static array<byte, defaultLengthFakeHeader> fileHeader{};
    fin.seekg(0, ios::beg);
    fin.read((char*)fileHeader.data(), lengthFakeHeader);
    if(fin.fail()) {
        fprintf(stderr, "check fake header: read file failed.\n");
        return -1;
    }

    if(const int ret = memcmp(fileHeader.data(), rpgMakerHeader, lengthFakeHeader);
    ret != 0)
        return 1;
    return 0;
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

int encrypt(const vector<FilePath>& files, const unordered_map<string, vector<string>>& transExtensions, const string& pathInput, const string& pathOutput
, const byte* const key, const byte* const fakeHeader, const TypeFileLength lengthFakeHeader, const TypeFileLength lengthEncryptionByte
, const bool isVerbose) {
    const FilePath& filePathInput = getFilePathU8(pathInput);
    const FilePath& filePathOutput = getFilePathU8(pathOutput);
    static ifstream fin;
    static array<byte, defaultLengthEncryptionByte> headerIn{};
    static array<byte, defaultLengthFakeHeader + defaultLengthEncryptionByte> headerOut{};

    size_t numTargetExtensionNotMatch = 0, numFileError = 0;
    memcpy(headerOut.data(), fakeHeader, lengthFakeHeader);
    for(const FilePath& file : files) {
        const string& extension = file.has_extension() ? file.extension().u8string().substr(1) : "";
        const string& targetExtension = getTargetExtension(transExtensions, extension);
        if(targetExtension.empty()) {
            if(isVerbose)
                printf("encrypt: \"%s\" can not match any target extension.\n", getU8StringFilePath(file).c_str());
            numTargetExtensionNotMatch ++;
            continue;
        }

        fin.open(concatFilePath(filePathInput, file), ios::in | ios::binary);
        if(!fin.is_open()) {
            fprintf(stderr, "encrypt: open \"%s\" failed.\n", getU8StringFilePath(file).c_str());
            numFileError ++;
            continue;
        }

        const FilePath& filePathTarget = [&file, &targetExtension]() {
            FilePath pathTemp = file;
            pathTemp.replace_extension(getFilePathU8(targetExtension));
            return pathTemp;
        }();
        fin.seekg(0, ios::beg);
        fin.read((char*)headerIn.data(), lengthEncryptionByte);
        if(fin.fail()) {
            fprintf(stderr, "encrypt: read \"%s\" failed.\n", getU8StringFilePath(file).c_str());
            numFileError ++;
            continue;
        }

        xorBytes(headerIn.data(), key, headerOut.data() + lengthFakeHeader, lengthEncryptionByte);
        modifyFileHeader(fin, concatFilePath(filePathOutput, filePathTarget), headerOut.data(), lengthFakeHeader + lengthEncryptionByte, lengthEncryptionByte);
        fin.close();
        if(isVerbose)
            printf("encrypt: \"%s\" => \"%s\"\n", getU8StringFilePath(file).c_str(), getU8StringFilePath(filePathTarget).c_str());
    }

    const size_t numAllFailure = numTargetExtensionNotMatch + numFileError;
    printf("encrypt: 共处理 %zu 个文件，成功: %zu ，失败: %zu\n         其中，无法匹配目标扩展名: %zu ，文件错误: %zu\n"
    , files.size(), files.size() - numAllFailure, numAllFailure, numTargetExtensionNotMatch, numFileError);
    return 0;
}

int decrypt(const vector<FilePath>& files, const unordered_map<string, vector<string>>& transExtensions, const string& pathInput, const string& pathOutput
, const byte* const key, const byte* const fakeHeader, const TypeFileLength lengthFakeHeader, const TypeFileLength lengthEncryptionByte
, const bool ignoreFakeHeader, const bool isVerbose) {
    const FilePath& filePathInput = getFilePathU8(pathInput);
    const FilePath& filePathOutput = getFilePathU8(pathOutput);
    static ifstream fin;
    static array<byte, defaultLengthEncryptionByte> headerIn{};

    size_t numTargetExtensionNotMatch = 0, numFakeHeaderNotMatch = 0, numFileError = 0;
    for(const FilePath& file : files) {
        const string& extension = file.has_extension() ? file.extension().u8string().substr(1) : "";
        const string& targetExtension = getTargetExtension(transExtensions, extension);
        if(targetExtension.empty()) {
            if(isVerbose)
                printf("decrypt: \"%s\" can not match any target extension.\n", getU8StringFilePath(file).c_str());
            numTargetExtensionNotMatch ++;
            continue;
        }

        fin.open(concatFilePath(filePathInput, file), ios::in | ios::binary);
        if(!fin.is_open()) {
            fprintf(stderr, "decrypt: open \"%s\" failed.\n", getU8StringFilePath(file).c_str());
            numFileError ++;
            continue;
        }
        if(!ignoreFakeHeader)
            if(const int ret = checkFakeHeader(fin, fakeHeader, lengthFakeHeader);
            ret != 0) {
                if(ret < 0)
                    return -1;
                fprintf(stderr, "decrypt: \"%s\" fake header not match.\n", getU8StringFilePath(file).c_str());
                fin.close();
                numFakeHeaderNotMatch ++;
                continue;
            }

        const FilePath& filePathTarget = [&file, &targetExtension]() {
            FilePath pathTemp = file;
            pathTemp.replace_extension(getFilePathU8(targetExtension));
            return pathTemp;
        }();
        fin.seekg(lengthFakeHeader, ios::beg);
        fin.read((char*)headerIn.data(), lengthEncryptionByte);
        if(fin.fail()) {
            fprintf(stderr, "decrypt: read \"%s\" failed.\n", getU8StringFilePath(file).c_str());
            numFileError ++;
            continue;
        }

        xorBytes(headerIn.data(), key, headerIn.data(), lengthEncryptionByte);
        modifyFileHeader(fin, concatFilePath(filePathOutput, filePathTarget), headerIn.data(), lengthEncryptionByte, lengthFakeHeader + lengthEncryptionByte);
        fin.close();
        if(isVerbose)
            printf("decrypt: \"%s\" => \"%s\"\n", getU8StringFilePath(file).c_str(), getU8StringFilePath(filePathTarget).c_str());
    }

    const size_t numAllFailure = numTargetExtensionNotMatch + numFakeHeaderNotMatch + numFileError;
    if(!ignoreFakeHeader)
        printf("decrypt: 共处理 %zu 个文件，成功: %zu ，失败: %zu\n         其中，无法匹配目标扩展名: %zu ，伪装文件头不匹配: %zu ，文件错误: %zu\n"
        , files.size(), files.size() - numAllFailure, numAllFailure, numTargetExtensionNotMatch, numFakeHeaderNotMatch, numFileError);
    else
        printf("decrypt: 共处理 %zu 个文件，成功: %zu ，失败: %zu\n         其中，无法匹配目标扩展名: %zu ，文件错误: %zu\n"
        , files.size(), files.size() - numAllFailure, numAllFailure, numTargetExtensionNotMatch, numFileError);
    return 0;
}

int restoreImage(const vector<FilePath>& files, const unordered_map<string, vector<string>>& transExtensions, const string& pathInput, const string& pathOutput
, const byte* const fakeHeader, const TypeFileLength lengthFakeHeader, const TypeFileLength lengthEncryptionByte
, const bool ignoreFakeHeader, const bool isVerbose) {
    const FilePath& filePathInput = getFilePathU8(pathInput);
    const FilePath& filePathOutput = getFilePathU8(pathOutput);
    static ifstream fin;
    
    size_t numTargetExtensionNotMatch = 0, numNotImage = 0, numFakeHeaderNotMatch = 0, numFileError = 0;
    for(const FilePath& file : files) {
        const string& extension = file.has_extension() ? file.extension().u8string().substr(1) : "";
        const string& targetExtension = getTargetExtension(transExtensions, extension);
        if(targetExtension.empty()) {
            if(isVerbose)
                printf("restore image: \"%s\" can not match any target extension.\n", getU8StringFilePath(file).c_str());
            numTargetExtensionNotMatch ++;
            continue;
        }
        if(!matchTypeExtension("image", targetExtension)) {
            fprintf(stderr, "restore image: \"%s\" , only image can decrypt without key.\n", getU8StringFilePath(file).c_str());
            numNotImage ++;
            continue;
        }

        fin.open(concatFilePath(filePathInput, file), ios::in | ios::binary);
        if(!fin.is_open()) {
            fprintf(stderr, "restore image: open \"%s\" failed.\n", getU8StringFilePath(file).c_str());
            numFileError ++;
            continue;
        }
        if(!ignoreFakeHeader)
            if(const int ret = checkFakeHeader(fin, fakeHeader, lengthFakeHeader);
            ret != 0) {
                if(ret < 0)
                    return -1;
                fprintf(stderr, "restore image: \"%s\" fake header not match.\n", getU8StringFilePath(file).c_str());
                fin.close();
                numFakeHeaderNotMatch ++;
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

    const size_t numAllFailure = numTargetExtensionNotMatch + numNotImage + numFakeHeaderNotMatch + numFileError;
    if(!ignoreFakeHeader)
        printf("decrypt: 共处理 %zu 个文件，成功: %zu ，失败: %zu\n         其中，无法匹配目标扩展名: %zu ，不是图片: %zu ，伪装文件头不匹配: %zu ，文件错误: %zu\n"
        , files.size(), files.size() - numAllFailure, numAllFailure, numTargetExtensionNotMatch, numNotImage, numFakeHeaderNotMatch, numFileError);
    else
        printf("decrypt: 共处理 %zu 个文件，成功: %zu ，失败: %zu\n         其中，无法匹配目标扩展名: %zu ，不是图片: %zu ，文件错误: %zu\n"
        , files.size(), files.size() - numAllFailure, numAllFailure, numTargetExtensionNotMatch, numNotImage, numFileError);
    return 0;
}