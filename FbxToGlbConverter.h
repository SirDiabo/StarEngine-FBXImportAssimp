#pragma once
#include <string>

namespace FbxToGlbConverter {
    bool Convert(const std::string& srcPath, const std::string& outputDir,
                 std::string& outConvertedPath, std::string& outError);
}
