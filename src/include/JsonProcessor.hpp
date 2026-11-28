#pragma once

#ifndef _JSONPROCESSOR_HPP_
#define _JSONPROCESSOR_HPP_

#include "include/config.h"

#include <string>
#include <sstream>
#include <fstream>

#include "json/json.h"

#include "File_Path.hpp"
#include "Error_Utils.hpp"

class JsonProcessor {
protected:
    Json::Value jsonObject;
    Json::CharReaderBuilder charReaderBuilder;
    Json::StreamWriterBuilder streamWriterBuilder;
    std::unique_ptr<Json::StreamWriter> streamWriter;
    mutable std::string err;
    mutable std::stringstream stringStream;
    mutable std::ifstream fin;
    mutable std::ofstream fout;
    void clearSS() const
    {
        stringStream.clear();
        stringStream.str("");
    }
public:
    JsonProcessor(const Json::Value& jsonV = Json::Value()) : jsonObject(jsonV) {
        setup();
    }
    void setup() noexcept {
        streamWriterBuilder["emitUTF8"] = true;
        streamWriter.reset(streamWriterBuilder.newStreamWriter());
    }
    bool operator << (std::istream& inStream) {
        if(!Json::parseFromStream(charReaderBuilder, inStream, &jsonObject, &err))
            return false;
        return true;
    }
    bool operator << (const std::string& str) {
        clearSS();
        stringStream<<str;
        return (*this)<<stringStream;
    }
    void operator >> (std::ostream& outStream) const {
        streamWriter->write(jsonObject, &outStream);
    }
    void operator >> (Json::Value& jsonV) const {
        jsonV = jsonObject;
    }
    void operator >> (std::string& str) const {
        clearSS();
        stringStream<<jsonObject;
        stringStream>>str;
    }
    Json::Value operator [] (const int& key) const {
        return jsonObject[key];
    }
    Json::Value operator [] (const Json::ArrayIndex& key) const {
        return jsonObject[key];
    }
    Json::Value operator [] (const std::string& key) const {
        return jsonObject[key];
    }
    bool isMember(const std::string& key) const {
        return jsonObject.isMember(key);
    }
    bool isArray() const {
        return jsonObject.isArray();
    }
    Json::ArrayIndex size() const {
        return jsonObject.size();
    }
    bool readFile(const std::string& filename) {
        fin.open(WindowsRub::File::getFilePathU8(filename));
        if(fin.is_open()) {
            bool result = (*this) << fin;
            if(!result)
                err = "Json parse error : " + err;
            fin.close();
            return result;
        }
        err = WindowsRub::ErrorUtils::errorCode2String(WindowsRub::ErrorUtils::SysGetLastError());
        return false;
    }
    bool writeFile(const std::string& filename) const {
        fout.open(filename);
        if(fout.is_open()) {
            (*this) >> fout;
            fout.close();
            return true;
        }
        err = WindowsRub::ErrorUtils::errorCode2String(WindowsRub::ErrorUtils::SysGetLastError());
        return false;
    }
    std::string getLastError() const {
        return err;
    }
};

#endif