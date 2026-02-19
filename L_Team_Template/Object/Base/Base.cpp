#include "Base.h"
#include "DxLib.h"

void Base::Initialize()
{
    location.x = 80;
    location.y = 250;
}

void Base::Draw() const
{
    DrawBox((int)location.x, (int)location.y,
        (int)location.x + 80,
        (int)location.y + 100,
        GetColor(0, 200, 0), TRUE);
}
