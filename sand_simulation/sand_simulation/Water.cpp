#include <raylib.h>
#include "Water.h"

void Water::DrawWater(Cell** cells)
{
	for (int x = 0; x < ROWS; x++)
	{
		for (int y = COLUMNS - 1; y >= 0; y--)
		{
			if (cells[x][y].type == WATER)
			{
				DrawRectangle(cells[x][y].point1.x, cells[x][y].point1.y,
					cells[x][y].point2.x - cells[x][y].point1.x,
					cells[x][y].point2.y - cells[x][y].point1.y,
					BLUE);
			}
		}
	}
}

void Water::UpdateWater(Cell** cells)
{
	for (int y = 0; y < COLUMNS; y++)
	{
		for (int x = 0; x < ROWS; x++)
		{
			if (cells[x][y].type == WATER)
			{
				if (y < COLUMNS - 1)
				{
					if (cells[x][y + 1].type == FREE)
					{
						cells[x][y].type = FREE;
						cells[x][y + 1].type = SETWATER;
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
								if (cells[x + direction][y].type == FREE)
								{
									cells[x][y].type = FREE;
									cells[x + direction][y].type = SETWATER;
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

void Water::FinalizeWater(Cell** cells)
{
	for (int x = 0; x < ROWS; x++)
	{
		for (int y = 0; y < COLUMNS; y++)
		{
			if (cells[x][y].type == SETWATER)
			{
				cells[x][y].type = WATER;
			}
		}
	}
}