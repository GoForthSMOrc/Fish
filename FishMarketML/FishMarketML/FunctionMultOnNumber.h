#pragma once

double** FunctionMultOnNumber(double **Matrix, int Rows, int Cols, double Number)
{
	double** array = new double* [Rows]; //Создали номера строк
	for (int i = 0; i < Rows; i++)
	{
		array[i] = new double[Cols]; //Создали колонки для номеров строк
	}

	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols; j++)
		{
			array[i][j] = Matrix[i][j]*Number; //Домножение на число
		}
	}

	return array;

	FunctionDeleteMatrix(array, Rows);
}
