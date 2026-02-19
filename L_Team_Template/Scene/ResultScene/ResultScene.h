#pragma once
#include "../SceneBase/SceneBase.h"
#include "../../Fade/Fade.h"
#include "../../InputControl/InputControl.h"

// ===============================
// リザルトシーン
// ===============================
class ResultScene : public SceneBase
{
private:
    Fade* fade;                  // フェード制御
    eSceneType next_scene;       // 次に遷移するシーン
    bool enter_old;              // Enter瞬間入力用

public:
    ResultScene();
    ~ResultScene();

    void Initialize() override;
    eSceneType Update() override;
    void Draw() const override;
    void Finalize() override;

    eSceneType GetNowSceneType() const override;
};
