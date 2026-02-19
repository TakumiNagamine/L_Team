#include "../TitleScene/TitleScene.h"
#include "../../Fade/Fade.h"
#include "../../InputControl/InputControl.h"
#include "DxLib.h"

//--------------------------------------------
// コンストラクタ
//--------------------------------------------
TitleScene::TitleScene()
	: background_image(-1)
	, cursor_image(-1)
	, menu_cursor(0)
	, title_bgm(-1)
	, cursor_move_se(-1)
	, cursor_push_se(-1)
	, stick_up_old(false)
	, stick_down_old(false)
	, enter_old(false)
	, next_scene(eSceneType::eTitle)
{
}

TitleScene::~TitleScene()
{
}

//--------------------------------------------
// 初期化処理
//--------------------------------------------
void TitleScene::Initialize()
{
	fade = new Fade();
	fade->Initialize(true);   // フェードイン開始

	menu_cursor = 0;
	next_scene = eSceneType::eTitle;

	background_image = LoadGraph("Resource/image/title.png");
	cursor_image = LoadGraph("Resource/image/cursor.png");

	title_bgm = LoadSoundMem("Resource/sounds/titleBGM.mp3");
	cursor_move_se = LoadSoundMem("Resource/sounds/cursol_move.mp3");
	cursor_push_se = LoadSoundMem("Resource/sounds/cursol_push.mp3");

	PlaySoundMem(title_bgm, DX_PLAYTYPE_LOOP);
}

//--------------------------------------------
// 更新処理
//--------------------------------------------
eSceneType TitleScene::Update()
{
	InputControl* pad = InputControl::GetInstance();

	// フェードアウト中処理
	if (next_scene != eSceneType::eTitle)
	{
		fade->Update();

		if (fade->GetEndFlag())
			return next_scene;

		return eSceneType::eTitle;
	}



	// ===============================
	// スティック瞬間入力化
	// ===============================
	Vector2D stick = pad->GetLeftStickTiltPercentage();

	bool stick_up_now = (stick.y > 0.5f);
	bool stick_down_now = (stick.y < -0.5f);

	bool stick_up_press = (stick_up_now && !stick_up_old);
	bool stick_down_press = (stick_down_now && !stick_down_old);

	stick_up_old = stick_up_now;
	stick_down_old = stick_down_now;

	// ===============================
	// 上入力
	// ===============================
	if (pad->GetButtonInputState(XINPUT_BUTTON_DPAD_UP) == ePadInputState::ePress
		|| stick_up_press)
	{
		menu_cursor--;
		if (menu_cursor < 0)
			menu_cursor = 2;

		PlaySoundMem(cursor_move_se, DX_PLAYTYPE_BACK);
	}

	// ===============================
	// 下入力
	// ===============================
	if (pad->GetButtonInputState(XINPUT_BUTTON_DPAD_DOWN) == ePadInputState::ePress
		|| stick_down_press)
	{
		menu_cursor++;

		if (menu_cursor > 2)
			menu_cursor = 0;

		PlaySoundMem(cursor_move_se, DX_PLAYTYPE_BACK);
	}

	// ===============================
	// Enter瞬間入力化
	// ===============================
	bool enter_now = CheckHitKey(KEY_INPUT_RETURN);
	bool enter_press = (enter_now && !enter_old);
	enter_old = enter_now;

	// ===============================
	// 決定処理
	// ===============================
	if (pad->GetButtonInputState(XINPUT_BUTTON_A) == ePadInputState::ePress
		|| enter_press)
	{
		PlaySoundMem(cursor_push_se, DX_PLAYTYPE_BACK);
		StopSoundMem(title_bgm);

		fade->Initialize(false);

		switch (menu_cursor)
		{
		case 0: next_scene = eSceneType::eInGame; break;
		case 1: next_scene = eSceneType::eTutorial; break;
		case 2: next_scene = eSceneType::eEnd; break;
		}
	}

	fade->Update();
	return eSceneType::eTitle;
}

//--------------------------------------------
// 描画処理
//--------------------------------------------
void TitleScene::Draw() const
{
	DrawExtendGraph(0, 0, 1280, 720, background_image, FALSE);

	unsigned int white = GetColor(255, 255, 255);

	DrawFormatString(20, 20, white, "タイトル画面です");

	DrawFormatString(20, 50, white, "Aボタン、もしくはEnterキーで遷移");

	DrawFormatString(20, 100, white, "現在のカーソル番号 : %d", menu_cursor);


	// カーソル位置
	int cursor_y = 400 + menu_cursor * 80;
	DrawRotaGraph(300, cursor_y, 0.5, 0.0, cursor_image, TRUE);

	fade->Draw();
}

//--------------------------------------------
// 終了処理
//--------------------------------------------
void TitleScene::Finalize()
{
	DeleteGraph(background_image);
	DeleteGraph(cursor_image);

	DeleteSoundMem(title_bgm);
	DeleteSoundMem(cursor_move_se);
	DeleteSoundMem(cursor_push_se);

	delete fade;
}

//--------------------------------------------
eSceneType TitleScene::GetNowSceneType() const
{
	return eSceneType::eTitle;
}
