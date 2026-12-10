#pragma once
#include "Struct.h"


class MoveEffect
{
public:

	//メンバー関数
	//引数:
	// アニメーション画像の枚数
	// ファイルのパス
	void Load(const char* path_str, int sheet_nam,bool play);//アニメーションを読み込む
	void Update();							//更新処理	
	void Play();							//再生
	void Draw(const int rate=1);			//描画　引数:拡大率
	void Exit();							//終了処理
	void Pos_Set(float x, float y);			//座標の設定

private:

	int       effect1_img_      = -1;			// 画像
	Float_Pos effect1_pos_      = { 0, 0 };	    // 描画座標
	int		  effect1_src_x_    = 0;			// 画像の描画切り取り位置
	Float_Pos effect1_size_     = { 0, 0 };	    // 画像全体の大きさ
	Float_Pos effect1_div_size_ = { 0, 0 };	    // 画像1つの大きさ
	int       effect1_speed_    = 5;			// 再生速度
	int       effect1_frame_    = 0;			// 再生フレーム
	bool      effect1_is_play_  = false;		// エフェクトの再生が開始したかどうか
	bool      effect1_is_loop_  = false;		// エフェクトをループ再生するかしないか
};