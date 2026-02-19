#include "Enemy.h"
#include "DxLib.h"

#include <cstdlib>  // ランダム
#include <ctime>    // time()

const float CENTER_Y = 300.0f;

// コンストラクタ
Enemy::Enemy()
{
    is_alive = false;
}

// 初期化
void Enemy::Initialize()
{
}


// 出現処理
void Enemy::Spawn(Route routeType)
{
    route = routeType;
    phase = 0;
    speed = 0.5f;
    is_alive = true;

    // 右端から出現
    location.x = 950;

    if (route == Route::Top)    location.y = 150;
    if (route == Route::Center) location.y = 300;
    if (route == Route::Bottom) location.y = 450;
}

// ランダム出現
void Enemy::SpawnRandom()
{
    // 初回なら乱数の種を初期化
    static bool first = true;
    if (first)
    {
        std::srand((unsigned int)std::time(nullptr));
        first = false;
    }

    // ランダムでレーンを決定
    int lane = std::rand() % 3; // 0 = Top, 1 = Center, 2 = Bottom

    Route routeType;
    switch (lane)
    {
    case 0: routeType = Route::Top; break;
    case 1: routeType = Route::Center; break;
    case 2: routeType = Route::Bottom; break;
    }

    // 既存のSpawnを使って出現
    Spawn(routeType);
}



// 更新処理
void Enemy::Update()
{
    if (!is_alive) return;

    // フェーズ0：左へ移動
    if (phase == 0)
    {
        location.x -= speed;

        if (location.x < 600 && route != Route::Center)
            phase = 1;
    }
    // フェーズ1：中央へ縦移動
    else if (phase == 1)
    {
        if (location.y < CENTER_Y) location.y += speed;
        else if (location.y > CENTER_Y) location.y -= speed;
        else phase = 2;
    }
    // フェーズ2：中央レーン直進
    else if (phase == 2)
    {
        location.x -= speed;
    }

    // 基地に到達したら消える
    if (location.x < 160)
    {
        is_alive = false;
        SetDeleteFlag(true); // SceneBaseに削除させる
    }
}

// 描画処理
void Enemy::Draw() const
{
    if (!is_alive) return;

    DrawCircle((int)location.x, (int)location.y,
        15, GetColor(255, 0, 0), TRUE);
}
