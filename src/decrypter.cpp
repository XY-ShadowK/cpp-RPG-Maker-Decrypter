#ifdef CMAKE_BUILD
#include "version.h"
#else
#include "compiler/version.h.in"
#endif

#include "include/config.h"

#include <cinttypes>
#include <cstdio>
#include <string>
#include <vector>
#include <unordered_map>
#include <array>

#include "Universe_Entry.hpp"
#include "File_Path.hpp"
#include "cxxopts.hpp"

#include "include/types.hpp"
#include "include/config.hpp"
#include "include/crypt.hpp"
#include "include/detectKey.hpp"
#include "include/JsonProcessor.hpp"
#include "include/file.hpp"

using std::string;
using std::vector;
using std::unordered_map;
using std::array;
using std::to_string;
using WindowsRub::File::FilePath;

cxxopts::Options options("cpp-RPG-Maker-Decrypter", "RPG Maker解码");
cxxopts::ParseResult settings;

unordered_map<string, vector<string>> decryptTransExtensions;
unordered_map<string, vector<string>> encryptTransExtensions;

bool mutuallyExclusiveCheck(const vector<string>& optionNames, void(*callback)(const string&) = nullptr) {
    bool isMutuallyExclusive = false;
    string listName = "";
    for(const string& optionName : optionNames) {
        if(settings.count(optionName)) {
            if(isMutuallyExclusive) {
                fprintf(stderr, "不可同时设置 %s 。\n", listName.c_str());
                return false;
            }
            if(callback)
                callback(optionName);
            isMutuallyExclusive = true;
        }
        listName += optionName;
    }
    return true;
}

int parseArgs(int argc, char* const* const argv) {
    try{
        options
        .set_width(150)
        .add_options()
            ("decrypt", "解密（与encrypt、detect-key冲突）")
            ("encrypt", "加密（与decrypt、detect-key冲突）")
            ("detect-key", "获取密钥（与encrypt、decrypt冲突）")
            ("file", "输入文件（当且仅当detect-key时必须指定）", cxxopts::value<string>(), "FILE")
            ("input-path", "扫描路径", cxxopts::value<string>(), "PATH")
            ("output-path", "输出路径（未指定时，若有输出，则在当前路径输出）", cxxopts::value<string>()->default_value("."), "PATH")
            ("pattern", "扫描匹配模式（JSON数组格式）", cxxopts::value<string>()->default_value("[\"*.rpgmvp\", \"*.rpgmvm\", \"*.rpgmvo\", \"*.png_\", \"*.m4a_\", \"*.ogg_\"]"), "PATTERNS")
            ("subdirectory", "扫描子目录", cxxopts::value<bool>()->default_value("true"), "BOOL")
            ("with-key", "密钥", cxxopts::value<string>(), "STRING")
            ("key-length", "自定义密钥长度（<=32）", cxxopts::value<TypeFileLength>()->default_value(to_string(defaultLengthEncryptionByte * NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(byte))), "NUM")
            ("check-fake-header", "检查伪装文件头")
            ("custom-signature", "自定义header签名（自定义header总长度 <= 32）", cxxopts::value<string>()->default_value(defaultSignature), "STRING")
            ("custom-version", "自定义header版本（自定义header总长度 <= 32）", cxxopts::value<string>()->default_value(defaultVersion), "STRING")
            ("custom-remain", "自定义header保留（自定义header总长度 <= 32）", cxxopts::value<string>()->default_value(defaultRemain), "STRING")
            ("header-length", "自定义header长度", cxxopts::value<TypeFileLength>()->default_value(to_string(defaultLengthFakeHeader * NUM_HEX_DIGIT_FOR_BIN_BYTE * sizeof(byte))), "NUM")
            ("config", "指定config文件路径", cxxopts::value<string>()->default_value("config.json"), "CONFIG_FILE")
            ("verbose", "显示详细信息")
            ("v,version", "打印当前版本")
            ("h,help", "打印帮助信息");
        settings = options.parse(argc, argv);
        if(argc == 1 || settings.count("help")) {
            printf("%s", options.help().c_str());
            return 1;
        }
        if(settings.count("version"))
            printf("%s " APP_VERSION "\n", options.program().c_str());
        mutuallyExclusiveCheck({
            "decrypt",
            "encrypt",
            "detect-key"
        });
        if((settings.count("decrypt") || settings.count("encrypt"))
        && !settings.count("input-path")) {
            fprintf(stderr, "缺少选项 input-path。\n");
            return -1;
        }
        if(settings.count("encrypt") && !settings.count("with-key")) {
            fprintf(stderr, "缺少选项 with-key。\n");
            return -1;
        }
        if(settings.count("detect-key") && !settings.count("file")) {
            fprintf(stderr, "缺少选项 file。\n");
            return -1;
        }
        if(settings.unmatched().size()) {
            fprintf(stderr, "%s 不是可识别的选项或参数。\n", settings.unmatched()[0].c_str());
            return -1;
        }
    } catch (const cxxopts::exceptions::exception& e)
    {
        fprintf(stderr, "error parsing options: %s\n", e.what());
        return -1;
    }
    return 0;
}

bool initExtensionConfig() {
    JsonProcessor jsonProcessor;
    if(!jsonProcessor.readFile(settings["config"].as<string>())) {
        fprintf(stderr, "parse \"%s\" : %s\n", settings["config"].as<string>().c_str(), jsonProcessor.getLastError().c_str());
        return false;
    }

    if(!jsonProcessor.isMember("extension") ||
    !jsonProcessor["extension"].isMember("json") ||
    !jsonProcessor["extension"].isMember("image") ||
    !jsonProcessor["extension"].isMember("audio") ||
    !jsonProcessor["extension"]["json"].isMember("json"))
        return false;

    for(const string& type : jsonProcessor["extension"].getMemberNames()) {
        auto [itTypeExtensions, insertedTypeExtensions] = typeExtensions.try_emplace(type, jsonProcessor["extension"][type].getMemberNames());
        if(!insertedTypeExtensions)
            return false;
        for(const string& extension : itTypeExtensions->second) {
            auto [itExtensionMap, insertedExtensionMap] = extensionMap.try_emplace(extension);
            if(!insertedExtensionMap ||
            !jsonProcessor["extension"][type][extension].isArray())
                return false;
            itExtensionMap->second.reserve(jsonProcessor["extension"][type][extension].size());
            for(Json::ArrayIndex i = 0;i < jsonProcessor["extension"][type][extension].size();i ++)
                itExtensionMap->second.emplace_back(jsonProcessor["extension"][type][extension][i].asString());
        }
    }
    return true;
}

vector<string> parsePatterns() {
    vector<string> patterns{};
    JsonProcessor jsonProcessor;
    if(jsonProcessor << settings["pattern"].as<string>()) {
        if(jsonProcessor.isArray()) {
            patterns.reserve(jsonProcessor.size());
            bool mapAdd = true;
            for(Json::ArrayIndex i = 0;i < jsonProcessor.size();i ++) {
                const string& pattern = jsonProcessor[i].asString();
                if(mapAdd) {
                    const size_t pos = pattern.rfind(".");
                    if(pos == string::npos) {
                        decryptTransExtensions = unordered_map<string, vector<string>>(extensionMap);
                        encryptTransExtensions = []() {
                            unordered_map<string, vector<string>> transExtensions;
                            for(const auto& [normalExtension, encryptedExtensions] : extensionMap)
                                transExtensions.try_emplace(encryptedExtensions[0], 1, normalExtension);
                            return transExtensions;
                        }();
                        mapAdd = false;
                        patterns.emplace_back(pattern);
                        continue;
                    }
                    const string& extension = pattern.substr(pos + 1);
                    for(const auto& [normalExtension, encryptedExtensions] : extensionMap) {
                        if(extension == normalExtension)
                            encryptTransExtensions.try_emplace(encryptedExtensions[0], 1, normalExtension);
                        else
                            for(const string& encryptedExtension : encryptedExtensions)
                                if(extension == encryptedExtension) {
                                    const auto& [it, inserted] = decryptTransExtensions.try_emplace(normalExtension);
                                    it->second.emplace_back(encryptedExtension);
                                }
                    }
                }
                patterns.emplace_back(pattern);
            }
            return patterns;
        }
        else
            fprintf(stderr, "pattern is not a json array.\n");
    }
    else
        fprintf(stderr, "parse pattern : %s\n", jsonProcessor.getLastError().c_str());
    return {};
}

int resolve() {
    const string& fakeHeaderStr = []() -> const string {
        if(settings.count("custom-signature") || settings.count("custom-version") || settings.count("custom-remain"))
            return settings["custom-signature"].as<string>() + settings["custom-version"].as<string>() + settings["custom-remain"].as<string>();
        return "";
    }();
    const TypeFileLength lengthFakeHeader = ((settings.count("header-length") || fakeHeaderStr.empty() ? settings["header-length"].as<TypeFileLength>() : fakeHeaderStr.size()) + 1) >> 1;
    const byte* const fakeHeader = [&fakeHeaderStr, &lengthFakeHeader]() -> const byte* const {
        static array<byte, defaultLengthFakeHeader> fakeHeaderBytes{};
        if(fakeHeaderStr.empty())
            return defaultFakeHeaderBytes.data();
        fakeHeaderBytes = generateHeader(fakeHeaderStr.c_str(), lengthFakeHeader);
        return fakeHeaderBytes.data();
    }();
    
    if(settings.count("detect-key")) {
        printf("%s\n", detectKeyFromFile(settings["file"].as<string>(), !settings["check-fake-header"].as<bool>(), fakeHeader, lengthFakeHeader).c_str());
        return 0;
    }

    const vector<string>& patterns = parsePatterns();
    if(patterns.empty()) {
        fprintf(stderr, "null pattern! (use \"*\" if you want to match all)\n");
        return -1;
    }
    const bool isVerbose = settings["verbose"].as<bool>();
    const string& pathInput = settings["input-path"].as<string>();
    const vector<FilePath>& files = getFiles(pathInput, patterns, settings["subdirectory"].as<bool>(), isVerbose);

    const string& keyStr = []() -> const string {
        if(settings.count("with-key"))
            return settings["with-key"].as<string>();
        return "";
    }();
    const TypeFileLength lengthEncryptionByte = ((settings.count("key-length") || keyStr.empty() ? settings["key-length"].as<TypeFileLength>() : keyStr.size()) + 1) >> 1;
    const byte* const key = [&keyStr, &lengthEncryptionByte]() -> const byte* {
        static array<byte, defaultLengthEncryptionByte> keyBytes{};
        if(keyStr.empty())
            return nullptr;
        keyBytes = generateHeader(keyStr.c_str(), lengthEncryptionByte);
        return keyBytes.data();
    }();

    if(settings.count("decrypt")) {
        int ret = 0;
        if(settings.count("with-key")) {
            if((ret = decrypt(files, decryptTransExtensions, pathInput, settings["output-path"].as<string>(), key, fakeHeader, lengthFakeHeader, lengthEncryptionByte, !settings["check-fake-header"].as<bool>(), isVerbose)) != 0)
                fprintf(stderr, "decrypt failed: %d\n", ret);
        }
        else {
            if((ret = restoreImage(files, decryptTransExtensions, pathInput, settings["output-path"].as<string>(), fakeHeader, lengthFakeHeader, lengthEncryptionByte, !settings["check-fake-header"].as<bool>(), isVerbose)) != 0)
                fprintf(stderr, "restore image failed: %d\n", ret);
        }
        return ret;
    }
    
    if(settings.count("encrypt")) {
        const int ret = encrypt(files, encryptTransExtensions, pathInput, settings["output-path"].as<string>(), key, fakeHeader, lengthFakeHeader, lengthEncryptionByte, isVerbose);
        if(ret != 0)
            fprintf(stderr, "encrypt failed: %d\n", ret);
        return 0;
    }

    fprintf(stderr, "do nothing?\n");
    return -1;
}

UNIVERSE_MAIN
    int ret = 0;
    if((ret = parseArgs(argc, argv)) == 0) {
        if(!(settings.count("decrypt") || settings.count("encrypt") || settings.count("detect-key"))) {
            if(settings.count("version"))
                UNIVERSE_MAIN_RETURN(0);
            UNIVERSE_MAIN_RETURN(-1);
        }
        printf("\n");
        if(!initExtensionConfig()) {
            fprintf(stderr, "load config failed.\n");
            UNIVERSE_MAIN_RETURN(-1);
        }
        UNIVERSE_MAIN_RETURN(resolve());
    }
    if(ret < 0) {
        UNIVERSE_MAIN_RETURN(ret);
    }
    UNIVERSE_MAIN_RETURN(0);
UNIVERSE_MAINEND