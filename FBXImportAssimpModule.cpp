#include "FBXImportAssimpModule.h"
#include "Core/SourceFormatConverterRegistry.h"
#include "FbxToGlbConverter.h"

FBXImportAssimpModule::FBXImportAssimpModule() {
    name = "FBXImportAssimp";
}

bool FBXImportAssimpModule::Initialize() {
    SourceFormatConverter converter;
    converter.extension = ".fbx";
    converter.moduleName = "FBXImportAssimp";
    converter.label = "FBX (via Assimp)";
    converter.convertWithReport = [](const std::string& srcPath, const std::string& outputDir,
                                      std::string& outConvertedPath, std::string& outError,
                                      std::vector<std::string>& outWarnings) {
        return FbxToGlbConverter::Convert(srcPath, outputDir, outConvertedPath, outError, outWarnings);
    };
    SourceFormatConverterRegistry::Get().Register(converter);
    return true;
}

void FBXImportAssimpModule::Shutdown() {}
void FBXImportAssimpModule::Update(float deltaTime) {}
