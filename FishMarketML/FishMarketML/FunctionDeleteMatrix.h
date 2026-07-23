#pragma once

void FunctionDeleteMatrix(double** Matrix, int Rows)
{
	for (int i = 0; i < Rows; i++)
	{
		delete Matrix[i];
	}

	delete[] Matrix;
}
