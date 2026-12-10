#include "One_Line_Char_Draw.h"
#include "Main.h"
#include "Struct.h"
#include "Font.h"

//---------------------------------------------------------------------------------
//	インスタンスの生成
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	メンバ関数
//---------------------------------------------------------------------------------
void One_Line_Char_Draw::Init(const char* str)//初期化処理
{
	//	１文字描画用の変数を初期化
	//	配列の中身を全部０にする
	memset(_draw_text, 0, sizeof(str));

	//	０文字目から開始
	_draw_count = 0;

	//	基準の文字列の長さを取得
	_base_length = strlen(str);

	//	フレームは０から始める
	_frame_count = 0;
	//	フレームを増やす値は１から始める
	_frame_count_up = 1;

	//文字が全て出ていない状態から始める	
	_text_mode = false;

	//文字列の取得
	for (int i = 0; i < STRING_CHAR_MAX; i++)
	{
		//基準の文字列の長さ以下なら
		if (i < _base_length)
		{
			//基準の文字列を取得
			_inpupt_text[i] = str[i];
		}
		else
		{
			//ヌル文字を入れる
			_inpupt_text[i] = '\0';
		}
	}

	//文字の数
	_draw_count = 0;
}

void One_Line_Char_Draw::Update()//更新処理
{
	//フレームのカウントを増やす
	_frame_count += _frame_count_up;

	//フレームのカウントが10以上になったら次の文字にする
	if (_frame_count >= 5)
	{
		//カウントを０にする
		_frame_count = 0;

		//	文字列の最後まで行ったら
		if (_draw_count >= _base_length) {

			//最後まで描画したモードに変更
			_text_mode = true;
		}

		//	２：描画用文字列入れに１文字ずつ入れていく（まだ最後まで行っていないとき）
		if (_draw_count < _base_length) {

			//	全角文字の場合は２回処理をする必要がる
			//	そのためにこの場所の文字列の値が全角の１個目かどうかを調べる
			if (IsDBCSLeadByte(_inpupt_text[_draw_count])) {
				//	全角の最初の方の時はこれをする
				_draw_text[_draw_count] = _inpupt_text[_draw_count];
				_draw_count++;
			}

			//	base_text の _draw_count 番目の値を draw_text に入れる
			_draw_text[_draw_count] = _inpupt_text[_draw_count];
			//	次の場所に進める
			_draw_count++;
		}
	}

	//右クリックしている時
	if (CheckMouseInput(MOUSE_INPUT_RIGHT))
	{
		_frame_count_up += 2;
	}
	else
	{
		_frame_count_up = 1;
	}
}

void One_Line_Char_Draw::Render(int pos_x, int pos_y)//描画処理
{
	//	３：描画用の文字列の描画
	DrawStringToHandle(pos_x, pos_y + 10, _draw_text, GetColor(0, 0, 0), Font_Handle(3));
}

//---------------------------------------------------------------------------------
//	値を代入するメンバ関数
//---------------------------------------------------------------------------------
void One_Line_Char_Draw::Init_Draw_Text()//描画用文字列の初期化
{
	//描画文字列の初期化
	for (int i = 0; i < STRING_CHAR_MAX; i++)
	{
		//ヌル文字を入れる
		_draw_text[i] = NULL;
	}
}

//---------------------------------------------------------------------------------
//	値を返すメンバ関数
//---------------------------------------------------------------------------------
bool One_Line_Char_Draw::Draw_Text_Mode()//すべての文字列を描画し終わったか
{
	return _text_mode;
}