#pragma once
#include "../SceneBase/SceneBase.h"

// タイトルシーン
class TitleScene : public SceneBase
{
private:
	class Fade* fade;            // フェードクラス

	int background_image;        // 背景画像
	int cursor_image;            // カーソル画像

	int menu_cursor;             // 現在選択中メニュー番号
	/*
		0 : GameMain
		1 : Tutorial
		2 : End
	*/

	int title_bgm;               // タイトルBGM
	int cursor_move_se;          // カーソル移動SE
	int cursor_push_se;          // 決定SE

	// 入力補助用
	bool stick_up_old;           // 前フレームのスティック上状態
	bool stick_down_old;         // 前フレームのスティック下状態
	bool enter_old;              // 前フレームのEnter状態

private:
	eSceneType next_scene;       // フェード後の遷移先

public:
	TitleScene();
	virtual ~TitleScene();

	virtual void Initialize() override;
	virtual eSceneType Update() override;
	virtual void Draw() const override;
	virtual void Finalize() override;

	virtual eSceneType GetNowSceneType() const override;
};
