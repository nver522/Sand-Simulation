#include <malloc.h>
#include <raylib.h>
#include "Cells.h"
#include "Sand.h"
#include "Wall.h"
#include "Water.h"

Cell** cells = nullptr;

int CurrentCellType = SAND;
int CurrentPlaceSize = 1;

const int screenWidth = 1400;
const int screenHeight = 1400;

const int cellWidth = screenWidth / ROWS;
const int cellHeight = screenHeight / COLUMNS;

void Cells::Init()
{
	cells = (Cell**)malloc(sizeof(Cell*) * ROWS);

	for (int i = 0; i < ROWS; i++)
	{
		cells[i] = (Cell*)malloc(sizeof(Cell) * COLUMNS);
	}

	Vector2* temp = new Vector2();

	for (int x = 0; x < ROWS; x++)
	{
		for (int y = 0; y < COLUMNS; y++)
		{
			temp->x = x * cellWidth;
			temp->y = y * cellHeight;
			cells[x][y].point1 = *temp;

			temp->x = (x + 1) * cellWidth;
			temp->y = (y + 1) * cellHeight;
			cells[x][y].point2 = *temp;

			cells[x][y].type = FREE;
		}
	}

	delete temp;
}

void Cells::UnInit()
{
	for (int i = 0; i < ROWS; i++)
	{
		free(cells[i]);
	}
	free(cells);
}

bool Cells::Overlap(const Vector2& mousePos1, const Vector2& mousePos2, const Cell& r2)
{
	bool noOverlap = mousePos1.x > r2.point2.x ||
		r2.point1.x > mousePos2.x ||
		mousePos1.y > r2.point2.y ||
		r2.point1.y > mousePos2.y;

	return !noOverlap;
}

void Cells::CheckMouseClick()
{
	Vector2 mousePos = GetMousePosition();

	for (int x = 0; x < ROWS; x++)
	{
		for (int y = 0; y < COLUMNS; y++)
		{
			mousePos = GetMousePosition();

			if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
			{
				if (Cells::Overlap(mousePos, mousePos, cells[x][y]))
				{
					if (CurrentPlaceSize == 1)
					{
						cells[x][y].type = CurrentCellType;
					}
					else if (CurrentPlaceSize == 2)
					{
						if (x > 0 && x + 1 < ROWS && y > 0 && y < COLUMNS)
						{
							cells[x][y].type =         CurrentCellType; // mid
							cells[x - 1][y].type =     CurrentCellType; // mid left
							cells[x + 1][y].type =     CurrentCellType; // mid right
							cells[x][y - 1].type =     CurrentCellType; // top mid
							cells[x - 1][y - 1].type = CurrentCellType; // top left
							cells[x + 1][y - 1].type = CurrentCellType; // top right
							cells[x][y + 1].type =     CurrentCellType; // bottom mid
							cells[x - 1][y - 1].type = CurrentCellType; // bottom left
							cells[x + 1][y - 1].type = CurrentCellType; // bottom right
						}
					}
				}
			}
			else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT) || IsKeyDown(KEY_Q))
			{
				if (Cells::Overlap(mousePos, mousePos, cells[x][y]))
				{
					if (CurrentPlaceSize == 1)
					{
						if (cells[x][y].type != FREE)
						{
							cells[x][y].type = FREE;
						}
					}
					else if (CurrentPlaceSize == 2)
					{
						if (x > 0 && x < ROWS && y > 0 && y < COLUMNS)
						{
							cells[x][y].type =         FREE; // mid
							cells[x - 1][y].type =     FREE; // mid left
							cells[x + 1][y].type =     FREE; // mid right
							cells[x][y - 1].type =     FREE; // top mid
							cells[x - 1][y - 1].type = FREE; // top left
							cells[x + 1][y - 1].type = FREE; // top right
							cells[x][y + 1].type =     FREE; // bottom mid
							cells[x - 1][y - 1].type = FREE; // bottom left
							cells[x + 1][y - 1].type = FREE; // bottom right
						}
					}
				}
			}
		}
	}
}

void Cells::CheckKeyPress()
{
	if (IsKeyPressed(KEY_ONE))
	{
		CurrentCellType = SAND;
	}
	else if (IsKeyPressed(KEY_TWO))
	{
		CurrentCellType = WALL;
	}
	else if (IsKeyPressed(KEY_THREE))
	{
		CurrentCellType = WATER;
	}

	if (IsKeyDown(KEY_C))
	{
		Cells::ClearScreen();
	}

	if (IsKeyPressed(KEY_I))
	{
		if (CurrentPlaceSize < 2)
		{
			CurrentPlaceSize += 1;
		}
	}
	else if (IsKeyPressed(KEY_O))
	{
		if (CurrentPlaceSize > 1)
		{
			CurrentPlaceSize -= 1;
		}
	}
}

void Cells::Update(Cell** cells)
{
	Cells::CheckMouseClick();
	Cells::CheckKeyPress();

	Sand::UpdateSand(cells);
	Water::FinalizeWater(cells); // water pushed up by sinking sand can move away this frame
	Water::UpdateWater(cells);

	Sand::FinalizeSand(cells);
	Water::FinalizeWater(cells);
}

void Cells::Draw(Cell** cells)
{
	if (CurrentCellType == SAND)
	{
		DrawText("Current Object: Sand", 0, 24, 24, YELLOW);
	}
	else if (CurrentCellType == WALL)
	{
		DrawText("Current Object: Wall", 0, 24, 24, RAYWHITE);
	}
	else if (CurrentCellType == WATER)
	{
		DrawText("Current Object: Water", 0, 24, 24, BLUE);
	}

	if (CurrentPlaceSize == 1)
	{
		DrawText("Current Place Size: 1x1", 0, 48, 24, WHITE);
	}
	else if (CurrentPlaceSize == 2)
	{
		DrawText("Current Place Size: 3x3", 0, 48, 24, WHITE);
	}

	Sand::DrawSand(cells);
	Wall::DrawWall(cells);
	Water::DrawWater(cells);
}

void Cells::ClearScreen()
{
	for (int x = 0; x < ROWS; x++)
	{
		for (int y = 0; y < COLUMNS; y++)
		{
			cells[x][y].type = FREE;
		}
	}
}

int Cells::GetCurrentCellType()
{
	return CurrentCellType;
}

int Cells::GetCurrentPlaceSize()
{
	return CurrentPlaceSize;
}

Cell** Cells::GetCells()
{
	return cells;
}

int Cells::GetCellWidth()
{
	return cellWidth;
}

int Cells::GetCellHeight()
{
	return cellHeight;
}

int Cells::GetScreenWidth()
{
	return screenWidth;
}

int Cells::GetScreenHeight()
{
	return screenHeight;
}