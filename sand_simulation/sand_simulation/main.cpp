#include <iostream>
#include <raylib.h>
#include "Cells.h"

Cells cellMap;

void Draw(Cell** cells)
{
	cellMap.Draw(cells);
}

void Update(Cell** cells)
{
	cellMap.Update(cells);
}

int main()
{
	cellMap.Init();

	InitWindow(cellMap.GetScreenWidth(), cellMap.GetScreenHeight(), "sand simulation");
	SetTargetFPS(240);

	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(BLACK);

		DrawFPS(0, 0);

		Draw(cellMap.GetCells());

		EndDrawing();

		Update(cellMap.GetCells());
	}

	cellMap.UnInit();

	CloseWindow();

	return 0;
}