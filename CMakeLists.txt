# StarEngine module fragment - FBXImportAssimp
set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_SAMPLES OFF CACHE BOOL "" FORCE)
set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)
set(ASSIMP_INSTALL_PDB OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_ALL_EXPORTERS_BY_DEFAULT OFF CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_FBX_IMPORTER ON CACHE BOOL "" FORCE)
set(ASSIMP_BUILD_GLTF_EXPORTER ON CACHE BOOL "" FORCE)

if(NOT TARGET assimp)
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/external/assimp" "${CMAKE_CURRENT_BINARY_DIR}/assimp")
endif()

if(MSVC)
    foreach(_assimp_target assimp zlibstatic)
        if(TARGET ${_assimp_target})
            target_compile_options(${_assimp_target} PRIVATE /FS)
        endif()
    endforeach()
endif()

file(GLOB FBXImportAssimpModule_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")

add_library(FBXImportAssimpModule STATIC ${FBXImportAssimpModule_SOURCES})

# propagate to whatever links this module (the engine target)
target_include_directories(FBXImportAssimpModule PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_include_directories(FBXImportAssimpModule PRIVATE "${STARENGINE_ENGINE_SRC_DIR}")

target_link_libraries(FBXImportAssimpModule PUBLIC raylib assimp)

# Registers this target's name in the engine's global module-library list
starengine_register_module(FBXImportAssimpModule)
