#pragma once

#include "Cells.h"

namespace Water
{
	void DrawWater(Cell** cells);
	void UpdateWater(Cell** cells);
	void FinalizeWater(Cell** cells);
}