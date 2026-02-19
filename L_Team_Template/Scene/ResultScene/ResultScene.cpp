#include "ResultScene.h"
#include "DxLib.h"

// ===============================
ResultScene::ResultScene()
    : fade(nullptr)
    , next_scene(eSceneType::eResult)
    , enter_old(false)
{
}

ResultScene::~ResultScene()
{
}

// ===============================
void ResultScene::Initialize()
{
    fade = new Fade();
    fade->Initialize(true);

    next_scene = eSceneType::eResult;
    enter_old = false;
}

// ===============================
eSceneType ResultScene::Update()
{
    InputControl* input = InputControl::GetInstance();

    // フェードアウト中処理
    if (next_scene != eSceneType::eResult)
    {
        fade->Update();

        if (fade->GetEndFlag())
        {
            return next_scene;
        }

        return eSceneType::eResult;
    }

    // Enter瞬間入力
    bool enter_now = CheckHitKey(KEY_INPUT_RETURN);
    bool enter_press = (enter_now && !enter_old);
    enter_old = enter_now;

    // Aボタン or Enterでタイトルへ戻る
    if (input->GetButtonInputState(XINPUT_BUTTON_A) == ePadInputState::ePress
        || enter_press)
    {
        fade->Initialize(false);
        next_scene = eSceneType::eTitle;
    }

    fade->Update();

    return eSceneType::eResult;
}

// ===============================
void ResultScene::Draw() const
{
    ClearDrawScreen();

    unsigned int white = GetColor(255, 255, 255);

    DrawFormatString(20, 20, white, "リザルト画面です");
    DrawFormatString(20, 50, white, "Aボタン または Enterキーでタイトルへ戻る");

    fade->Draw();
}

// ===============================
void ResultScene::Finalize()
{
    delete fade;
    fade = nullptr;
}

// ===============================
eSceneType ResultScene::GetNowSceneType() const
{
    return eSceneType::eResult;
}
