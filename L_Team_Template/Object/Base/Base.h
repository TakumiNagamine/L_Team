#pragma once
#include "../GameObject/GameObject.h"

// ===============================
// Šî’nƒNƒ‰ƒX
// ===============================
class Base : public GameObject
{
public:
    void Initialize() override;
    void Draw() const override;
};
