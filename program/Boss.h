#pragma once
#include"Boss_Base.h"
//---------------------------------------------------------------------------------
//	’è”
//---------------------------------------------------------------------------------
const int BOSS_MAX = 3;//ƒ{ƒX‚Ìí—Ş

//ƒ{ƒX‚Ì”
enum
{
	STAR,		//=0
	LOVE,		//=1
	CIRCLE,		//=2
	KING,		//=3
	PENALTY,	//=4
};

//---------------------------------------------------------------------------------
//	ŠÖ”
//---------------------------------------------------------------------------------
void Boss_Init();				//‰Šú‰»ˆ—
void Boss_Update();				//XVˆ—
void Boss_Render();				//•`‰æˆ—
void Boss_Exit();				//I—¹ˆ—
void Boss_Image_Load();			//‰æ‘œ‚Ì“Ç‚İ‚İˆ—
void Set_Boss_Num(int num);		//ƒ{ƒX”Ô†‚ğİ’è‚·‚é
int  Boss_Num();				//ƒ{ƒX”Ô†‚ğ•Ô‚·
int Boss_Handle(int image_num); //ƒ{ƒX‚Ì‰æ‘œ”Ô†‚ğ•Ô‚·

//---------------------------------------------------------------------------------
//	class(”h¶ƒNƒ‰ƒX=>Šî’êƒNƒ‰ƒX:Boss_Base)
//---------------------------------------------------------------------------------
class Boss_Star:
	public Boss_Base
{
public:
	//ƒƒ“ƒoŠÖ”
	void Atttack()override;			  //UŒ‚ˆ—
	void Atttack_Render()override;    //UŒ‚‚Ì•`‰æˆ—
};

class Boss_Love:
	public Boss_Base
{
public:
	//ƒƒ“ƒoŠÖ”
	void Atttack()override;			  //UŒ‚ˆ—
	void Atttack_Render()override;    //UŒ‚‚Ì•`‰æˆ—
};

class Boss_Circle :
	public Boss_Base
{
public:
	//ƒƒ“ƒoŠÖ”
	void Atttack()override;			  //UŒ‚ˆ—
	void Atttack_Render()override;    //UŒ‚‚Ì•`‰æˆ—
};

class Boss_King :
	public Boss_Base
{
public:
	//ƒƒ“ƒoŠÖ”
	void Atttack()override;			  //UŒ‚ˆ—
	void Atttack_Render()override;    //UŒ‚‚Ì•`‰æˆ—
};

class Boss_Penalty :
	public Boss_Base
{
public:
	//ƒƒ“ƒoŠÖ”
	void Atttack()override;			  //UŒ‚ˆ—
	void Atttack_Render()override;    //UŒ‚‚Ì•`‰æˆ—
};