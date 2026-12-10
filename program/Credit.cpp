#include "Credit.h"
#include "Game.h"
#include "Main.h"
#include "Font.h"
#include "Load.h"
#include "Image_Button.h"

//---------------------------------------------------------------------------------
// 外部参照
//---------------------------------------------------------------------------------
extern Image_Botton title_scene_botton;	//タイトルに戻るボタン
extern int next_scene;					//次のシーン用変数

//---------------------------------------------------------------------------------
// ローカル変数
//---------------------------------------------------------------------------------
namespace
{
	int str_w;//文字幅
}

//---------------------------------------------------------------------------------
// 関数
//---------------------------------------------------------------------------------
void Credit_Init()//初期化処理
{
	//文字幅
	str_w = 0;
}

void Credit_Update()//更新処理
{
	//タイトルに戻るボタンの更新処理
	title_scene_botton.Update();

	//タイトルに戻るボタンが押されたら
	if (title_scene_botton.Push_Mode() == MODE_ON)
	{
		//シーンをタイトル画面にする
		next_scene = TITLE;
		transition_1.Move_On();
	}
}

void Credit_Render()//描画処理
{
	//四角の描画(左)
	DrawFillBox(0 + BOX_SIZE, 0 + BOX_SIZE, SCREEN_W - BOX_SIZE, SCREEN_H - BOX_SIZE, GetColor(255, 255, 255));

	//文字の横幅の取得(高さはフォントサイズ)
	str_w = GetDrawStringWidthToHandle("クレジット", -1, Font_Handle(0));
	//文字の描画
	DrawStringToHandle((SCREEN_W / 2) - (str_w / 2), 20, "クレジット", GetColor(255, 255, 255), Font_Handle(0));

	//文字の描画
	DrawStringToHandle(BGM_POS_X + 20, BGM_POS_Y, "BGM", GetColor(0, 0, 0), Font_Handle(0));

	//文字の描画
	DrawStringToHandle(BGM_POS_X, BGM_POS_Y + SPACE * 1, "zippy", GetColor(0, 0, 0), Font_Handle(1));
	//文字の描画
	DrawStringToHandle(BGM_POS_X, BGM_POS_Y + SPACE * 2, "Phalene", GetColor(0, 0, 0), Font_Handle(1));
	//文字の描画
	DrawStringToHandle(BGM_POS_X, BGM_POS_Y + SPACE * 3, "ねむいぬ", GetColor(0, 0, 0), Font_Handle(1));
	//文字の描画
	DrawStringToHandle(BGM_POS_X, BGM_POS_Y + SPACE * 4, "南雲莉翠", GetColor(0, 0, 0), Font_Handle(1));

	//文字の描画
	DrawStringToHandle(SE_POS_X + 50, BGM_POS_Y, "SE", GetColor(0, 0, 0), Font_Handle(0));

	//文字の描画
	DrawStringToHandle(SE_POS_X, SE_POS_Y + SPACE * 1, "OtoLogic", GetColor(0, 0, 0), Font_Handle(1));
	//文字の描画
	DrawStringToHandle(SE_POS_X, SE_POS_Y + SPACE * 2, "NaruIDEA", GetColor(0, 0, 0), Font_Handle(1));
	//文字の描画
	DrawStringToHandle(SE_POS_X, SE_POS_Y + SPACE * 3, "Chisato Kimura", GetColor(0, 0, 0), Font_Handle(1));
	//文字の描画
	DrawStringToHandle(SE_POS_X, SE_POS_Y + SPACE * 4, "Notzan ACT", GetColor(0, 0, 0), Font_Handle(1));


	//タイトルに戻るボタンの描画処理
	title_scene_botton.Render();
}

//---------------------------------------------------------------------------------
// メンバ関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
// 値を代入するメンバ関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
// 値を返すメンバ関数
//---------------------------------------------------------------------------------
