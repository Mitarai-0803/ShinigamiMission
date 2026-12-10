#pragma once
#include "Enemy.h"
#include "Struct.h"
#include "MoveEffect.h"
#include "Shot_Base.h"
#include "Item.h"
#include "Boss_Base.h"

//---------------------------------------------------------------------------------
//	定数
//---------------------------------------------------------------------------------
const int SHIELD_TIME = 60 * 2; //無敵時間の終了時間
const int ENEMY_KINDS = 3;		//敵の種類

//---------------------------------------------------------------------------------
//	関数
//---------------------------------------------------------------------------------
void HitInit();//初期化処理
void HitUpdate();//更新処理

//プレイヤーと敵の当たり判定
void Player_Enemy_Hit(Enemy_Base& enemy);//処理
bool Player_Enemu_Hit(Enemy_Base& enemy);//条件式

//プレイヤーの攻撃と敵の当たり判定
void Player_Attack_Enemy_Hit(Shot_Base& shot, Enemy_Base& enemy, Info_E& e, int& count, int& sum_count, MoveEffect& effect, Float_Pos& vanish_pos);
bool Player_Attack_Enemy_Hit(Shot_Base& shot, Enemy_Base& enemy);

//ボスの攻撃とプレイヤーの当たり判定
void Boss_Attack_Player_Hit(Shot_Base& shot);
bool Boss_Attack_Player_Hit_Bool(Shot_Base& shot);

//ボスとプレイヤー攻撃の当たり判定
void Player_Attack_Boss_Hit(Shot_Base& shot, Boss_Base& boss);
bool Player_Attack_Boss_Hit_Bool(Shot_Base& shot, Boss_Base& boss);

//プレイヤーとゲートの当たり判定
void Player_Gate_Hit(Enemy_Base& enemy, int& count);
bool Player_Gate_Hit();

//プレイヤーとアイテムの当たり判定
void Player_Item_Hit(Item_Base& item);
bool Player_Item_Hit_Bool(Item_Base& item);

//アイテムの処理
void Item_Process(Float_Pos& enemy_pos, Item_Base* item);