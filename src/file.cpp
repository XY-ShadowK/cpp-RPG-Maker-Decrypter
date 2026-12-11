#include "include/file.hpp"

#include <cstdio>
#include <filesystem>
#include <system_error>

#include "File_Utils.hpp"
#include "Error_Utils.hpp"
#include "Stream_Utils.hpp"

using std::vector;
using std::string;
using std::ifstream;
using std::ofstream;
using std::ios;
using std::streamsize;
using std::streamoff;
using WindowsRub::File::FilePath;
using WindowsRub::File::getFilePathU8;
using WindowsRub::File::getPathFiles;
using WindowsRub::File::getU8StringFilePath;
using WindowsRub::ErrorUtils::errorCode2String;
using WindowsRub::StreamUtils::getInStreamDirectLength;

vector<FilePath> getFiles(const string& pathStr, const vector<string>& patterns
, const bool needSubDir, const bool isVerbose) {
	FilePath path = getFilePathU8(pathStr);
	if(!std::filesystem::exists(path)) {
		fprintf(stderr, "\"%s\" not exists.\n", pathStr.c_str());
		return {};
	}
    vector<FilePath> filesMatched, filesUnmatched;
	const std::error_code& errorCode = getPathFiles(path, patterns, filesMatched, filesUnmatched, needSubDir);
	if(errorCode) {
		fprintf(stderr, "scanning \"%s\", %s\n", pathStr.c_str(), errorCode2String(errorCode).c_str());
		return {};
	}
	if(isVerbose) {
		printf("scanned files:\n");
		for(const FilePath& filePath : filesUnmatched)
			printf("\"%s\"\n", getU8StringFilePath(filePath).c_str());
		for(const FilePath& filePath : filesMatched)
			printf("\"%s\"\n", getU8StringFilePath(filePath).c_str());
	}
    return filesMatched;
}

int modifyFileHeader(ifstream& fin, const FilePath& filePathOutput, const byte* const header, const TypeFileLength lengthHeader, const streamoff offsetContent) {
    std::filesystem::create_directories(filePathOutput.parent_path());
    ofstream fout(filePathOutput, ios::out | ios::trunc | ios::binary);
    if(!fout.is_open()) {
        fprintf(stderr, "modify: open \"%s\" failed.\n", getU8StringFilePath(filePathOutput).c_str());
        return -1;
    }

    const streamsize lengthFIn = getInStreamDirectLength(fin);
    if(lengthFIn < 0) {
        fprintf(stderr, "modify: get source file length for \"%s\" failed.\n", getU8StringFilePath(filePathOutput).c_str());
        return -1;
    }
    const TypeFileLength lengthContent = lengthFIn - offsetContent;
    static vector<byte> bytesInFile;
    bytesInFile.clear();
    bytesInFile.resize(lengthContent);
    fin.seekg(offsetContent, ios::beg);
    fin.read((char*)bytesInFile.data(), lengthContent);
    if(fin.fail()) {
        fprintf(stderr, "modify: read source file for \"%s\" failed.\n", getU8StringFilePath(filePathOutput).c_str());
        return -1;
    }

    fout.write((const char* const)header, lengthHeader);
    fout.write((char*)bytesInFile.data(), lengthContent);
    if(fout.fail()) {
        fprintf(stderr, "modify: write \"%s\" failed.\n", getU8StringFilePath(filePathOutput).c_str());
        return -1;
    }
    fout.close();
    return 0;
}