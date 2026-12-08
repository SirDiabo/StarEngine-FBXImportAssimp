#include "FbxToGlbConverter.h"
#include <assimp/Importer.hpp>
#include <assimp/Exporter.hpp>
#include <assimp/config.h>
#include <assimp/material.h>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <exception>
#include <filesystem>
#include <set>

namespace fs = std::filesystem;

namespace {

const size_t kMaxWarnings = 50;

void CollectMissingTextures(const aiScene* scene, std::vector<std::string>& outWarnings) {
    std::set<std::string> reported;
    for (unsigned int m = 0; m < scene->mNumMaterials; m++) {
        const aiMaterial* material = scene->mMaterials[m];
        if (!material) continue;

        aiString materialName;
        material->Get(AI_MATKEY_NAME, materialName);

        for (int t = aiTextureType_NONE + 1; t <= (int)AI_TEXTURE_TYPE_MAX; t++) {
            const aiTextureType type = (aiTextureType)t;
            const unsigned int count = material->GetTextureCount(type);
            for (unsigned int i = 0; i < count; i++) {
                aiString path;
                if (material->GetTexture(type, i, &path) != AI_SUCCESS) continue;
                if (path.length == 0 || path.data[0] == '*') continue;
                if (scene->GetEmbeddedTexture(path.C_Str())) continue;
                if (!reported.insert(path.C_Str()).second) continue;
                if (outWarnings.size() >= kMaxWarnings) return;
                outWarnings.push_back("Texture not found: \"" + std::string(path.C_Str()) + "\" (material \""
                                      + std::string(materialName.C_Str())
                                      + "\"). Import it separately and assign it to the material.");
            }
        }
    }
}

}

bool FbxToGlbConverter::Convert(const std::string& srcPath, const std::string& outputDir,
                                 std::string& outConvertedPath, std::string& outError,
                                 std::vector<std::string>& outWarnings) {
    try {
        Assimp::Importer importer;
        importer.SetPropertyBool(AI_CONFIG_FBX_CONVERT_TO_M, true);

        unsigned int flags = aiProcess_Triangulate
                            | aiProcess_JoinIdenticalVertices
                            | aiProcess_GenSmoothNormals
                            | aiProcess_LimitBoneWeights
                            | aiProcess_PopulateArmatureData
                            | aiProcess_EmbedTextures
                            | aiProcess_ValidateDataStructure;

        const aiScene* scene = importer.ReadFile(srcPath, flags);
        if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode) {
            outError = std::string("Could not read the FBX file: ") + importer.GetErrorString();
            return false;
        }

        CollectMissingTextures(scene, outWarnings);

        std::error_code ec;
        fs::create_directories(outputDir, ec);

        const fs::path srcFsPath(srcPath);
        const fs::path destPath = fs::path(outputDir) / (srcFsPath.stem().string() + ".glb");

        Assimp::Exporter exporter;
        const aiReturn result = exporter.Export(scene, "glb2", destPath.string());
        if (result != AI_SUCCESS) {
            outError = std::string("Could not write the converted .glb: ") + exporter.GetErrorString();
            return false;
        }

        outConvertedPath = destPath.string();
        return true;
    } catch (const std::exception& e) {
        outError = std::string("The FBX converter failed: ") + e.what();
        return false;
    } catch (...) {
        outError = "The FBX converter failed with an unknown error.";
        return false;
    }
}
