#include "Main.h"
#include "Game.h"
#include "Enemy.h"
#include "Random.h"
#include "Background.h"

//---------------------------------------------------------------------------------
//	ŠO•”QÆ
//---------------------------------------------------------------------------------

//---------------------------------------------------------------------------------
//	ƒ[ƒJƒ‹•Ï”‚ÌéŒ¾
//---------------------------------------------------------------------------------
namespace
{
	//ƒpƒX‚Ì•¶š—ñ
	const char* path = { "Image/animation/enemy (%d).png" };
}

//---------------------------------------------------------------------------------
//	ƒCƒ“ƒXƒ^ƒ“ƒX‚Ì¶¬
//---------------------------------------------------------------------------------
Enemy_1 enemy_1[ENEMY_MAX_1];//“G‚P
Enemy_2 enemy_2[ENEMY_MAX_2];//“G‚Q
Enemy_3 enemy_3[ENEMY_MAX_3];//“G‚R

//---------------------------------------------------------------------------------
//	\‘¢‘Ì‚Ì¶¬
//---------------------------------------------------------------------------------
//‰Šúİ’è—p\‘¢‘Ì
Info_E enemy_1_info;//“G‚P
Info_E enemy_2_info;//“G‚Q
Info_E enemy_3_info;//“G‚R

//---------------------------------------------------------------------------------
//	Enemy_2ŠÖ”
//---------------------------------------------------------------------------------
void Enemy_2::Pos_Init()//À•W‚Ì‰Šú‰»
{
	//À•W‚ğƒ‰ƒ“ƒ_ƒ€‚É
	pos_.x = GetRandomF(Bg_W());
	pos_.y = GetRandomF(Bg_H()) - Bg_H();

	//À•W‚Ìæ“¾
	Get_Pos_X();

	//“®‚©‚·‚Ó‚è•‚Ì’l‚ğ‘ã“ü
	dir_x_ = 20.0f;
}

void Enemy_2::Get_Pos_X()//“G‚ÌÀ•W‚ğæ“¾‚·‚é
{
	center_pos_x = pos_.x;
}

void Enemy_2::Update()//“G‚ÌXVˆ—
{
	//Šp“x‚ğ‘«‚µ‚Ä‚¢‚­
	rot_ += GetRandomF(2.0f, 4.0f);

	//¶‰E‚É—h‚ç‚·ˆ—
	pos_.x = center_pos_x + dir_x_ * GetLength_RotSotte(TO_RADIAN(rot_));
}

//---------------------------------------------------------------------------------
//	ŠÖ”
//---------------------------------------------------------------------------------
void EnemyInit()//“G‚Ì‰Šú‰»ˆ—
{
	//“G1
	for (int i = 0; i < ENEMY_MAX_1; i++)
	{
		//‰Šúİ’è
		enemy_1_info.point = ENEMY_POINT;		//“¾“_
		enemy_1_info.scale = ENEMY_SIZE;		//ƒTƒCƒY
		enemy_1_info.speed = ENEMY_SPEED * 0.7f;//‘¬“x
		//‰Šú‰»
		enemy_1[i].Init(enemy_1_info);
	}
	//“G2
	for (int i = 0; i < ENEMY_MAX_2; i++)
	{
		//‰Šúİ’è
		enemy_2_info.hp = 10;						//HP
		enemy_2_info.index_max = ENEMY_MAX_2;		//”
		enemy_2_info.point = ENEMY_POINT * 2;		//“¾“_
		enemy_2_info.scale = ENEMY_SIZE;			//ƒTƒCƒY
		enemy_2_info.speed = ENEMY_SPEED * 0.5f;	//‘¬“x
		//‰Šú‰»
		enemy_2[i].Init(enemy_2_info);
	}
	//“G3
	for (int i = 0; i < ENEMY_MAX_3; i++)
	{
		//‰Šúİ’è
		enemy_3_info.hp = 15;					//HP
		enemy_3_info.index_max = ENEMY_MAX_3;	//”
		enemy_3_info.point = ENEMY_POINT * 3;	//“¾“_
		enemy_3_info.scale = ENEMY_SIZE;		//ƒTƒCƒY
		enemy_3_info.speed = ENEMY_SPEED;		//‘¬“x
		//‰Šú‰»
		enemy_3[i].Init(enemy_3_info);
	}
}

void EnemyUpdate()//“G‚ÌXVˆ—
{
	//“G1
	for (int i = 0; i < ENEMY_MAX_1; i++)
	{
		enemy_1[i].Same_Update();
	}
	//“G2
	for (int i = 0; i < ENEMY_MAX_2; i++)
	{
		enemy_2[i].Same_Update();
	}
	//“G3
	for (int i = 0; i < ENEMY_MAX_3; i++)
	{
		enemy_3[i].Same_Update();
	}
}

void EnemyRender() //“G‚Ì•`‰æˆ—
{
	//“G1
	for (int i = 0; i < ENEMY_MAX_1; i++)
	{
		//“G1‚Ì•`‰æ
		enemy_1[i].Render(100, 100, 255);
		//HP‚Ì•`‰æ
		enemy_1[i].Hp_Render();
	}
	//“G2
	for (int i = 0; i < ENEMY_MAX_2; i++)
	{
		//“G2‚Ì•`‰æ
		enemy_2[i].Render(255, 100, 100);
		//HP‚Ì•`‰æ
		enemy_2[i].Hp_Render();
	}
	//“G3
	for (int i = 0; i < ENEMY_MAX_3; i++)
	{
		//“G3‚Ì•`‰æ
		enemy_3[i].Render(0, 255, 0);
		//HP‚Ì•`‰æ
		enemy_3[i].Hp_Render();
	}
}

void EnemyExit()//“G‚ÌI—¹ˆ—
{
	//“G1
	for (int i = 0; i < ENEMY_MAX_1; i++)
	{
		enemy_1[i].~Enemy_1();
	}
	//“G2
	for (int i = 0; i < ENEMY_MAX_2; i++)
	{
		enemy_2[i].~Enemy_2();
	}
	//“G3
	for (int i = 0; i < ENEMY_MAX_3; i++)
	{
		enemy_3[i].~Enemy_3();
	}
}

void Enemy_Image_Load()//“G‚Ì“Ç‚İ‚İˆ—
{
	//“G1
	for (int i = 0; i < ENEMY_MAX_1; i++)
	{
		enemy_1[i].Image_Load(path);
	}
	//“G2
	for (int i = 0; i < ENEMY_MAX_2; i++)
	{
		enemy_2[i].Image_Load(path);
	}
	//“G3
	for (int i = 0; i < ENEMY_MAX_3; i++)
	{
		enemy_3[i].Image_Load(path);
	}
}

