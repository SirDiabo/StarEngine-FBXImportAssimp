#include "FbxToGlbConverter.h"
#include <assimp/Importer.hpp>
#include <assimp/Exporter.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <filesystem>

namespace fs = std::filesystem;

bool FbxToGlbConverter::Convert(const std::string& srcPath, const std::string& outputDir,
                                 std::string& outConvertedPath, std::string& outError) {
    Assimp::Importer importer;
    unsigned int flags = aiProcess_Triangulate
                        | aiProcess_JoinIdenticalVertices
                        | aiProcess_GenSmoothNormals
                        | aiProcess_LimitBoneWeights
                        | aiProcess_PopulateArmatureData
                        | aiProcess_ValidateDataStructure;

    const aiScene* scene = importer.ReadFile(srcPath, flags);
    if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode) {
        outError = std::string("Could not read the FBX file: ") + importer.GetErrorString();
        return false;
    }

    std::error_code ec;
    fs::create_directories(outputDir, ec);

    fs::path srcFsPath(srcPath);
    fs::path destPath = fs::path(outputDir) / (srcFsPath.stem().string() + ".glb");

    Assimp::Exporter exporter;
    aiReturn result = exporter.Export(scene, "glb2", destPath.string());
    if (result != AI_SUCCESS) {
        outError = std::string("Could not write the converted .glb: ") + exporter.GetErrorString();
        return false;
    }

    outConvertedPath = destPath.string();
    return true;
}
