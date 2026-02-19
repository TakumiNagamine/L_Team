#include "TutorialScene.h"
#include "DxLib.h"

// ===============================
TutorialScene::TutorialScene()
    : fade(nullptr)
    , next_scene(eSceneType::eTutorial)
    , enter_old(false)
{
}

TutorialScene::~TutorialScene()
{
}

// ===============================
void TutorialScene::Initialize()
{
    fade = new Fade();
    fade->Initialize(true);

    next_scene = eSceneType::eTutorial;
    enter_old = false;
}

// ===============================
eSceneType TutorialScene::Update()
{
    InputControl* input = InputControl::GetInstance();

    // フェードアウト中
    if (next_scene != eSceneType::eTutorial)
    {
        fade->Update();

        if (fade->GetEndFlag())
        {
            return next_scene;
        }

        return eSceneType::eTutorial;
    }

    // Enter瞬間入力
    bool enter_now = CheckHitKey(KEY_INPUT_RETURN);
    bool enter_press = (enter_now && !enter_old);
    enter_old = enter_now;

    // Aボタン or Enterでゲームへ
    if (input->GetButtonInputState(XINPUT_BUTTON_A) == ePadInputState::ePress
        || enter_press)
    {
        fade->Initialize(false);
        next_scene = eSceneType::eTitle;
    }

    fade->Update();

    return eSceneType::eTutorial;
}

// ===============================
void TutorialScene::Draw() const
{
    ClearDrawScreen();

    unsigned int white = GetColor(255, 255, 255);

    DrawFormatString(20, 20, white, "チュートリアル画面です");
    DrawFormatString(20, 50, white, "Aボタン または Enterキーでゲーム開始");

    fade->Draw();
}

// ===============================
void TutorialScene::Finalize()
{
    delete fade;
    fade = nullptr;
}

// ===============================
eSceneType TutorialScene::GetNowSceneType() const
{
    return eSceneType::eTutorial;
}
