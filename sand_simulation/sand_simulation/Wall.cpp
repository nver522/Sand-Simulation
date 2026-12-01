#include <raylib.h>
#include "Wall.h"

void Wall::DrawWall(Cell** cells)
{
	for (int x = 0; x < ROWS; x++)
	{
		for (int y = COLUMNS - 1; y >= 0; y--)
		{
			if (cells[x][y].type == WALL)
			{
				DrawRectangle(cells[x][y].point1.x, cells[x][y].point1.y,
					cells[x][y].point2.x - cells[x][y].point1.x,
					cells[x][y].point2.y - cells[x][y].point1.y,
					RAYWHITE);
			}
		}
	}
}