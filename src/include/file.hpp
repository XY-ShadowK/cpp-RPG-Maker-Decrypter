#pragma once

#ifndef _FILE_HPP_
#define _FILE_HPP_

#include "include/config.h"

#include <cinttypes>
#include <fstream>
#include <vector>
#include <string>

#include "File_Path.hpp"

#include "include/types.hpp"

inline std::streampos getFileLength(std::ifstream& fin) {
    std::streampos nowPos = fin.tellg();
    fin.seekg(0, std::ios::end);
    std::streampos lengthFile = fin.tellg();
    fin.seekg(nowPos, std::ios::beg);
    return lengthFile;
}

std::vector<WindowsRub::File::FilePath> getFiles(const std::string& pathStr, const std::vector<std::string>& patterns
, const bool needSubDir = true, const bool isVerbose = false);

int modifyFileHeader(std::ifstream& fin, const WindowsRub::File::FilePath& filePathOutput, const byte* const header, const uint32_t lengthHeader, const std::streampos offsetContent);

#endif