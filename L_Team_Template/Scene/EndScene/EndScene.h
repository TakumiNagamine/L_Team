#pragma once
#include "../SceneBase/SceneBase.h"

// 前方宣言
class Fade;

/*
    エンドシーンクラス

    ・ゲーム終了演出を行う
    ・フェードイン → 一定時間表示 → フェードアウト
    ・フェードアウト完了後にアプリ終了
*/
class EndScene : public SceneBase
{
private:
    Fade* fade;            // フェード制御クラス

    int display_time;      // 表示時間カウント（フレーム単位）
    bool is_fade_out;      // フェードアウト中かどうか

public:
    EndScene();
    virtual ~EndScene();

    void Initialize() override;     // 初期化処理
    eSceneType Update() override;   // 更新処理
    void Draw() const override;     // 描画処理
    void Finalize() override;       // 終了処理

    eSceneType GetNowSceneType() const override;
};
