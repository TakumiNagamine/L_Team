#include "EndScene.h"
#include "../../Fade/Fade.h"
#include "DxLib.h"

//--------------------------------------
// コンストラクタ
//--------------------------------------
EndScene::EndScene()
    : fade(nullptr)
    , display_time(0)
    , is_fade_out(false)
{
}

//--------------------------------------
// デストラクタ
//--------------------------------------
EndScene::~EndScene()
{
}

//--------------------------------------
// 初期化処理
//--------------------------------------
void EndScene::Initialize()
{
    // 基底クラス初期化（GameObject管理など）
    SceneBase::Initialize();

    // フェードクラス生成
    fade = new Fade();

    // フェードイン開始
    fade->Initialize(true);

    // 表示時間リセット
    display_time = 0;

    // フェードアウト状態リセット
    is_fade_out = false;
}

//--------------------------------------
// 更新処理
//--------------------------------------
eSceneType EndScene::Update()
{
    // GameObject更新
    SceneBase::Update();

    // フェード更新（毎フレーム必須）
    fade->Update();

    // フェードアウト中でなければ時間をカウント
    if (!is_fade_out)
    {
        // フェードイン完了後からカウント開始
        if (fade->GetEndFlag())
        {
            display_time++;

            // 約5秒表示（60fps想定）
            if (display_time >= 300)
            {
                // フェードアウト開始
                fade->Initialize(false);
                is_fade_out = true;
            }
        }
    }

    // フェードアウト完了後にアプリ終了
    if (is_fade_out && fade->GetEndFlag())
    {
        DxLib_End();   // DxLib終了処理
        exit(0);       // アプリ終了
    }

    // Endは遷移しないため常に自分を返す
    return eSceneType::eEnd;
}

//--------------------------------------
// 描画処理
//--------------------------------------
void EndScene::Draw() const
{
    // 画面クリア
    ClearDrawScreen();

    unsigned int white = GetColor(255, 255, 255);

    // エンドメッセージ表示
    DrawFormatString(0, 20, white, "エンド画面です。");

    // GameObject描画（使用していれば）
    SceneBase::Draw();

    // フェード描画（最後に描く）
    fade->Draw();
}

//--------------------------------------
// 終了処理
//--------------------------------------
void EndScene::Finalize()
{
    // フェード解放
    delete fade;
    fade = nullptr;

    // 基底クラス終了処理
    SceneBase::Finalize();
}

//--------------------------------------
// 現在のシーンを返す
//--------------------------------------
eSceneType EndScene::GetNowSceneType() const
{
    return eSceneType::eEnd;
}
