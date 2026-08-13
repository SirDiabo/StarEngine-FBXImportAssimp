#pragma once
#include "Core/Module.h"

class FBXImportAssimpModule : public Module {
public:
    FBXImportAssimpModule();

    bool Initialize() override;
    void Shutdown() override;
    void Update(float deltaTime) override;
};
