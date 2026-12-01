#include <raylib.h>
#include "Cells.h"
#include "Sand.h"

void Sand::DrawSand(Cell** cells)
{
	for (int x = 0; x < ROWS; x++)
	{
		for (int y = 0; y < COLUMNS; y++)
		{
			if (cells[x][y].type == SAND)
			{
				DrawRectangle(cells[x][y].point1.x, cells[x][y].point1.y,
					cells[x][y].point2.x - cells[x][y].point1.x,
					cells[x][y].point2.y - cells[x][y].point1.y,
					YELLOW);
			}
		}
	}
}

void Sand::UpdateSand(Cell** cells)
{
	for (int x = 0; x < ROWS; x++)
	{
		for (int y = COLUMNS - 1; y >= 0; y--)
		{
			if (cells[x][y].type == SAND)
			{
				if (y < COLUMNS)
				{
					if (cells[x][y + 1].type == FREE || cells[x][y + 1].type == WATER)
					{
						if (cells[x][y + 1].type == WATER)
						{
							cells[x][y].type = SETWATER;
						}
						else if (cells[x][y + 1].type == FREE)
						{
							cells[x][y].type = FREE;
						}

						cells[x][y + 1].type = SETSAND;
					}
					else
					{
						int direction = 1;

						if (GetRandomValue(0, 1) == 0)
						{
							direction = -1;
						}

						for (int i = 0; i < 2; i++)
						{
							if (x + direction >= 0 && x + direction < ROWS)
							{
								if ((cells[x + direction][y].type == FREE && cells[x + direction][y + 1].type == WATER) || (cells[x + direction][y].type == WATER && cells[x + direction][y + 1].type == WATER))
								{
									cells[x + direction][y + 1].type = SETSAND;
									cells[x][y].type = SETWATER;
									break;
								}
								else if (cells[x + direction][y].type == FREE && cells[x + direction][y + 1].type == FREE)
								{
									cells[x + direction][y + 1].type = SETSAND;
									cells[x][y].type = FREE;
									break;
								}
							}

							direction = -direction;
						}
					}
				}
			}
		}
	}
}

void Sand::FinalizeSand(Cell** cells)
{
	for (int x = 0; x < ROWS; x++)
	{
		for (int y = 0; y < COLUMNS; y++)
		{
			if (cells[x][y].type == SETSAND)
			{
				cells[x][y].type = SAND;
			}
		}
	}
}