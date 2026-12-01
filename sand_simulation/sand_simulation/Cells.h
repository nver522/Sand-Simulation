#pragma once

#define ROWS 200
#define COLUMNS 200

enum CellTypes
{
	FREE = 0,
	SAND = 1,
	SETSAND = -1,
	WALL = 2,
	SETWALL = -2,
	WATER = 3,
	SETWATER = -3
};

struct Cell
{
	Vector2 point1;
	Vector2 point2;
	int type;
};

class Cells
{
public:
	void Init();
	void UnInit();
	bool Overlap(const Vector2& mousePos1, const Vector2& mousePos2, const Cell& r2);
	void CheckMouseClick();
	void CheckKeyPress();
	void Update(Cell** cells);
	void Draw(Cell** cells);
	void ClearScreen();
	int GetCurrentCellType();
	int GetCurrentPlaceSize();
	Cell** GetCells();
	int GetCellWidth();
	int GetCellHeight();
	int GetScreenWidth();
	int GetScreenHeight();
};