#pragma once
#include "Struct.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const int SE_MAX  = 10;  //複数回鳴る音の数

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Music_Init();		//音楽の初期化処理
void Music_Update();	//音楽の更新処理

//---------------------------------------------------------------------------------
//	class
//---------------------------------------------------------------------------------
class Music
{
public:
	//メンバ関数
	void Init      (const char* path);			  //音楽の読み込み
	void Play      (bool loop, bool start_center, int play_scene, int scene_mode);//音楽の再生
	void Se_Play   (bool loop, bool start_center);//音楽の再生
	void Stop	   ();							  //音楽の停止
	void Set_Volume(int volume);				  //音楽の音量設定

	//デストラクタ
	~Music();

private:
	//メンバ変数
	int music_ = 0;//音楽
};

//---------------------------------------------------------------------------------
//	外部参照
//---------------------------------------------------------------------------------
extern Music title_bgm;   //タイトル
extern Music game_bgm;	  //ゲーム
extern Music result_bgm;  //リザルト
extern Music ranking_bgm; //ランキング
//SE
extern Music botton_se;				//ボタン
extern Music click_se[SE_MAX];		//クリック
extern Music enemy_hit_se[SE_MAX];	//敵と弾が当たった時
extern Music enemy_kill_se[SE_MAX]; //敵を倒した時
