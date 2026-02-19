#pragma once
#include "../GameObject/GameObject.h"

// ===============================
// 敵クラス
// GameObjectを継承してシーン管理できるようにする
// ===============================
class Enemy : public GameObject
{
public:
    // 出現ルート
    enum class Route
    {
        Top,
        Center,
        Bottom
    };

private:
    Route route;      // どのレーンから来たか
    int phase;        // 移動段階
    float speed;      // 移動速度
    bool is_alive;    // 生存フラグ

public:
    Enemy();

    void Initialize() override;
    void Update() override;
    void Draw() const override;

    // 出現処理
    void Spawn(Route routeType);

    // ランダム出現
    void SpawnRandom();

    // 状態取得（← GameMainから直接変数を触らせない）
    bool IsAlive() const { return is_alive; }
};
