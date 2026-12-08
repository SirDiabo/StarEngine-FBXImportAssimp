#pragma once
#include <string>
#include <vector>

namespace FbxToGlbConverter {

bool Convert(const std::string& srcPath, const std::string& outputDir,
             std::string& outConvertedPath, std::string& outError,
             std::vector<std::string>& outWarnings);

}
