#pragma once
#include "../SceneBase/SceneBase.h"
#include "../../Fade/Fade.h"
#include "../../InputControl/InputControl.h"

// ===============================
// チュートリアルシーン
// ===============================
class TutorialScene : public SceneBase
{
private:
    Fade* fade;
    eSceneType next_scene;
    bool enter_old;

public:
    TutorialScene();
    ~TutorialScene();

    void Initialize() override;
    eSceneType Update() override;
    void Draw() const override;
    void Finalize() override;

    eSceneType GetNowSceneType() const override;
};
