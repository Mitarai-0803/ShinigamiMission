#pragma once
#include "Function.h"
//---------------------------------------------------------------------------------
//	’è”
//---------------------------------------------------------------------------------
const float BG_SPEED = 0.5f;//”wŒi‚Ì‘¬“x
const int   BG_MAX   = 2;	//”wŒi‚Ì”
const int   BG_W     = 1920;//”wŒi‚Ì•
const int   BG_H     = 1080;//”wŒi‚Ì‚‚³

//---------------------------------------------------------------------------------
//	ŠÖ”
//---------------------------------------------------------------------------------
void Bg_ImageLoad();//”wŒi‚Ì‰æ‘œ‚Ì“Ç‚İ‚İˆ—
void Bg_Init();		//”wŒi‚Ì‰Šú‰»ˆ—
void Bg_Update();	//”wŒi‚ÌXVˆ—
void Bg_Render();	//”wŒi‚Ì•`‰æˆ—
void Bg_Exit();		//”wŒi‚ÌI—¹ˆ—
//’l‚ğ‘ã“ü‚·‚éŠÖ”
void Bg_Set_Pos(float x, float y);	//À•W‚ğİ’è‚·‚éŠÖ”

//’l‚ğ•Ô‚·ƒƒ“ƒoŠÖ”
Float_Pos Bg_Pos();
float Bg_Pos_Y();
float Bg_Pos_X();
float Bg_W();
float Bg_H();

//---------------------------------------------------------------------------------
//	class
//---------------------------------------------------------------------------------
class Background
{
public:
	void Init(const char* path_str);	//”wŒi‚Ì‰Šú‰»ˆ—
	void Update();						//”wŒi‚ÌXVˆ—
	void Render(float size, bool center, bool camera_mode, float camera);//”wŒi‚Ì•`‰æˆ—

	//ƒfƒXƒgƒ‰ƒNƒ^
	~Background();

	//’l‚ğ‘ã“ü‚·‚éŠÖ”
	void Set_Pos(float x, float y);	//À•W‚ğİ’è‚·‚éŠÖ”

	//’l‚ğ•Ô‚·ƒƒ“ƒoŠÖ”
	Float_Pos Pos() const;
	float Pos_Y() const;
	float Pos_X() const;
	float W() const;
	float H() const;

private:
	//ƒƒ“ƒo•Ï”
	Float_Pos pos_;	//”wŒi
	int	image_;		//‰æ‘œ
	float	w_;		//•
	float	h_;		//‚‚³
	float rot_;		//Šp“x(“x)
};