#pragma once

double** FunctionMatrixMult(double** Matrix, double** Matrix2, int Rows, int Cols, int Rows2, int Cols2)
{
	double** array = new double* [Rows]; //Создали номера строк
	for (int i = 0; i < Rows; i++)
	{
		array[i] = new double[Cols2]; //Создали колонки для номеров строк
	}

	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols2; j++)
		{
			array[i][j] = 0; //Без заполнения нулями, выдаст ошибку о неинициализированной памяти на операции +=
		}
	}

	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols2; j++)
		{
			for (int k = 0; k < Cols; k++)
			{
				array[i][j] += Matrix[i][k] * Matrix2[k][j]; //Умножение матриц
			}
		}
	}

	return array;

	FunctionDeleteMatrix(array, Rows);
}
