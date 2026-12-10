#include "Game.h"
#include "Main.h"
#include "One_Line_Char_Draw.h"
#include "Story.h"
#include "Struct.h"

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void Story::Init(const char* str[LINE_MAX], int icon_image)//初期化処理
{
	//テキストボックス座標
	_text_box_pos_1 = { SCREEN_W / 2 - 500		, SCREEN_H / 2 + 200 };		//左上
	_text_box_pos_2 = { _text_box_pos_1.x + 800 ,_text_box_pos_1.y + 130 };	//右下
	_radias = 10;

	//アイコン
	_icon_image = icon_image;//画像
	_icon_pos = { _text_box_pos_2.x + 50,_text_box_pos_1.y - 70 };//座標

	//テキストボックスの三角
	_triangle_image = LoadGraph("Image/Ui/tex_tbox_triangle.png");	  //画像
	_triangle_pos = { _text_box_pos_2.x - 50,_text_box_pos_1.y + 85 };//座標

	//1文字ずつ描画するテキスト
	for (int i = 0; i < LINE_MAX; i++)
	{
		_text[i].Init(str[i]);
	}

	//描画テキストの行数(配列番号)
	_text_line_index = 0;

	//描画テキストが全て出たか
	_drwa_text_max = false;
}

void Story::Update()//更新処理
{
	//1行テキストが描画終わったら
	if (_text[_text_line_index].Draw_Text_Mode() == true)
	{
		//現在の行数が最大の行数以下なら
		if (_text_line_index < LINE_MAX-1)
		{
			//次の行数にする
			_text_line_index++;
		}
	}

	//1文字ずつ描画するテキストの更新処理
	_text[_text_line_index].Update();
}

void Story::Render(float y)//描画処理
{
	//テキストボックスの描画
	DrawFillBox(_text_box_pos_1.x, _text_box_pos_1.y, _text_box_pos_2.x, _text_box_pos_2.y, GetColor(255, 255, 255));//縦
	DrawFillBox(_text_box_pos_1.x - _radias, _text_box_pos_1.y + _radias, _text_box_pos_2.x + _radias, _text_box_pos_2.y - _radias, GetColor(255, 255, 255));//横

	//円の描画
	DrawCircleAA(_text_box_pos_1.x, _text_box_pos_1.y + _radias, _radias, 300, GetColor(255, 255, 255), true);//左上
	DrawCircleAA(_text_box_pos_2.x - 2, _text_box_pos_1.y + _radias, _radias, 300, GetColor(255, 255, 255), true);//右上
	DrawCircleAA(_text_box_pos_1.x, _text_box_pos_2.y - _radias - 2, _radias, 300, GetColor(255, 255, 255), true);//左下
	DrawCircleAA(_text_box_pos_2.x - 2, _text_box_pos_2.y - _radias - 2, _radias, 300, GetColor(255, 255, 255), true);//右下

	//アイコンの描画
	DrawFillBox(_icon_pos.x, _icon_pos.y, _icon_pos.x + 200, _icon_pos.y + 200, GetColor(255, 255, 255));
	DrawGraph(_icon_pos.x, _icon_pos.y, _icon_image, true);

	//テキストボックスの三角画像の描画
	DrawGraph(_triangle_pos.x, _triangle_pos.y + y, _triangle_image, true);

	//1文字ずつ描画するテキスト
	for (int i = 0; i < LINE_MAX; i++)
	{
		_text[i].Render(_text_box_pos_1.x, _text_box_pos_1.y + (40 * i));
	}
}

Story::~Story()//デストラクタ
{
	//アイコン画像の消去
	DeleteGraph(_icon_image);
	//テキストボックスの三角画像の消去
	DeleteGraph(_triangle_image);
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
void Story::Icon_Text_Change(const char* str[LINE_MAX], int icon_image)
{
	//現在の行数が最大の行数なら
	if (_text_line_index == LINE_MAX-1)
	{
		//描画テキストが全て出た状態にする
		_drwa_text_max = true;

		//クリックされたら
		if (PushMouseInput(MOUSE_INPUT_LEFT))
		{
			//アイコンの変更
			_icon_image = icon_image;//画像

			//1文字ずつ描画するテキストの変更
			for (int i = 0; i < LINE_MAX; i++)
			{
				//描画用文字列変数の初期化
				_text[i].Init_Draw_Text();

				//テキストを変えて初期化の呼び出し
				_text[i].Init(str[i]);
			}

			//描画テキストの行数(配列番号)
			_text_line_index = 0;
		}
	}
}

bool Story::Draw_Text_Max()//描画テキストが全て出たか
{
	return _drwa_text_max;
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
