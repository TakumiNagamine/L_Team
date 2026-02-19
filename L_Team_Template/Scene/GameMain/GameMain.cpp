#include "GameMain.h"
#include "DxLib.h"
#include <stdlib.h>
#include <time.h>

// ===============================
// コンストラクタ
// ===============================
GameMain::GameMain()
    : spawnTimer(0)
    , fade(nullptr)
    , next_scene(eSceneType::eInGame)
    , enter_old(false)
{
}

// ===============================
// デストラクタ
// ===============================
GameMain::~GameMain()
{
}

// ===============================
// 初期化
// ===============================
void GameMain::Initialize()
{
    spawnTimer = 0;

    // フェード生成（フェードイン開始）
    fade = new Fade();
    fade->Initialize(true);

    next_scene = eSceneType::eInGame;
    enter_old = false;

    // 乱数初期化
    srand((unsigned int)time(NULL));

    // 基地生成
    CreateObject<Base>(Vector2D(80, 250));
}

// ===============================
// 更新
// ===============================
eSceneType GameMain::Update()
{
    InputControl* input = InputControl::GetInstance();

    // ==========================================
    // フェードアウト中なら更新のみ
    // ==========================================
    if (next_scene != eSceneType::eInGame)
    {
        fade->Update();

        if (fade->GetEndFlag())
        {
            return next_scene;
        }

        return eSceneType::eInGame;
    }

    // ==========================================
    // 敵生成処理
    // ==========================================
    spawnTimer++;

    if (spawnTimer > 120)
    {
        spawnTimer = 0;

        Enemy* enemy = CreateObject<Enemy>(Vector2D(0, 0));

        Enemy::Route route =
            static_cast<Enemy::Route>(rand() % 3);

        enemy->Spawn(route);
    }

    // ==========================================
    // Enterキー瞬間入力化（デバッグ用）
    // ==========================================
    bool enter_now = CheckHitKey(KEY_INPUT_RETURN);
    bool enter_press = (enter_now && !enter_old);
    enter_old = enter_now;

    // ==========================================
    // Aボタン or Enterでリザルトへ
    // ==========================================
    if (input->GetButtonInputState(XINPUT_BUTTON_A) == ePadInputState::ePress
        || enter_press)
    {
        fade->Initialize(false);          // フェードアウト開始
        next_scene = eSceneType::eResult; // 遷移先設定
    }

    // オブジェクト更新
    SceneBase::Update();

    // フェード更新
    fade->Update();

    return eSceneType::eInGame;
}

// ===============================
// 描画
// ===============================
void GameMain::Draw() const
{
    ClearDrawScreen();

    // レーン線
    DrawLine(0, 150, 1000, 150, GetColor(80, 80, 80));
    DrawLine(0, 300, 1000, 300, GetColor(80, 80, 80));
    DrawLine(0, 450, 1000, 450, GetColor(80, 80, 80));

    SceneBase::Draw();

    unsigned int white = GetColor(255, 255, 255);

    DrawString(10, 10, "Aボタン または Enterキーでリザルトへ", white);

    // フェード描画
    fade->Draw();
}

// ===============================
// 終了処理
// ===============================
void GameMain::Finalize()
{
    delete fade;
    fade = nullptr;
}

// ===============================
// 現在シーン
// ===============================
eSceneType GameMain::GetNowSceneType() const
{
    return eSceneType::eInGame;
}
