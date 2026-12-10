#pragma once
#include "Struct.h"
#include "Image.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const float SHOT_SPEED		= 10.0f;	//弾の移動スピード
const int   SHOT_MAX		= 50;		//弾の数
const int   SHOT_IMAGE_MAX	= 10;		//弾の画像数

//弾のモード
enum
{
	MODE_WAIT,		//	0：飛んでいない（待ち状態）
	MODE_MOVE,		//	1：飛んでいる　（移動状態）
};

//---------------------------------------------------------------------------------
//	class
//---------------------------------------------------------------------------------
class Shot_Base
{
public://パブリック
	//メンバ関数
	void Init(float x, float y);//初期化処理
	void Update(float pos_x, float pos_y, float size_x, float size_y, const float speed); //更新処理
	void Render(int image_index_); //描画処理
	void Image_Load(const char* path, const int path_max); //描画処理

	//デストラクタ
	~Shot_Base();

	//値を代入するメンバ関数
	void Set_Pos_Rot(float x, float y, float rot);	//座標と角度
	void Set_Scale(float scale);					//座標と角度
	
	//値を返すメンバ関数
	float Pos_X();//X座標
	float Pos_Y();//Y座標
	float W();//幅
	float H();//高さ

	//モード
	int   mode_;

private://プライベート
	//メンバ変数
	int image_[SHOT_IMAGE_MAX];	//画像のハンドル

protected://プロテクデッド
	Float_Pos pos_;				//座標
	Float_Pos size_;			//画像の幅と高さ
	float rot_;					//角度
	float scale_;				//拡大率
	int image_max_;				//画像の最大数
};
