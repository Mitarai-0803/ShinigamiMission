#pragma once
#include "Boss.h"
#include "Game.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
//魂ゲージ
const float SOUL_MAX = 10;	//集められる最大数
//ボスのHP
const float BOSS_HP_SIZE  = 400.0f;											//ボスのHPの右に伸ばすサイズ
const float BOSS_HP_POS_1 = SCREEN_W / 4.0f - 30.0f;						//ボスのHPの座標1(X)
const float BOSS_HP_POS_2 = SCREEN_H / 2.0f + BOSS_HP_SIZE / 2.0f+100.0f;	//ボスのHPの座標2(Y)

//角度を動かすスピード
const float ROT_SPEED = 1.0f;

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void Ui_Init();			         //UIの初期化処理
void Ui_Update();		         //UIの更新処理
void Ui_Render();		         //UIの描画処理
void Ui_Exit();			         //UIの終了処理
void Ui_Load_Idmage();			 //UIの画像読み込み処理

void Soul_Gage_Init();	         //魂ゲージの初期化処理
void Soul_Gage_Update();         //魂ゲージの更新処理
void Soul_Gage_Render();         //魂ゲージの描画処理

//void Mini_Map_Init();	         //ミニマップの初期化処理
//void Mini_Map_Update();        //ミニマップの更新処理
//void Mini_Map_Render();        //ミニマップの描画処理

void Time_Init();		         //時間の初期化処理
void Time_Update();		         //時間の更新処理
void Time_Render();		         //時間の描画処理

void Score_Init();		         //スコアの初期化処理
//void Score_Update();	         //スコアの更新処理
void Score_Render();	         //スコアの描画処理

int Score();			         //スコアの値を返す関数

void Escape_Init();			     //魔女の脱走したお知らせの初期化処理
void Escape_Update();			 //魔女の脱走したお知らせの更新処理
void Escape_Render();			 //魔女の脱走したお知らせの描画処理

void Heal_Init();				 //回復落とす初期化処理
void Heal_Update();				 //回復落とす更新処理
void Heal_Render();				 //回復落とす描画処理

void Boss_Hp_Render();						//ボスのHPの描画処理

void Boss_Direction_Init();					//ボスのいる方向マークの初期化処理
void Boss_Direction_Update(Boss_Base& boss);//ボスのいる方向マークの更新処理
void Boss_Direction_Render();				//ボスのいる方向マークの描画処理

void Gate_Mark_Init();						//ゲートの方向を指す矢印の初期化処理
void Gate_Mark_Update();					//ゲートの方向を指す矢印の更新処理
void Gate_Mark_Render();					//ゲートの方向を指す矢印の描画処理