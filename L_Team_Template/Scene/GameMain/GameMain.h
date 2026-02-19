#pragma once
#include "../SceneBase/SceneBase.h"
#include "../../Object/Enemy/Enemy.h"
#include "../../Object/Base/Base.h"
#include "../../Fade/Fade.h"
#include "../../InputControl/InputControl.h"

// ===============================
// メインゲームシーン
// ===============================
class GameMain : public SceneBase
{
private:
    // 敵出現管理タイマー
    int spawnTimer;

    // フェード制御クラス
    Fade* fade;

    // 次に遷移するシーン
    eSceneType next_scene;

    // Enterキー瞬間入力管理用
    bool enter_old;

public:
    GameMain();
    ~GameMain();

    void Initialize() override;
    eSceneType Update() override;
    void Draw() const override;
    void Finalize() override;

    eSceneType GetNowSceneType() const override;
};
