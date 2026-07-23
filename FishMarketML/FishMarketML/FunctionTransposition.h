#pragma once

double **FunctionTransposition(double **Matrix, int Rows, int Cols) //Функция транспонирования матрицы
{
	double **array = new double* [Cols]; //Создали номера строк
	for (int i = 0; i < Cols; i++)
	{
		array[i] = new double[Rows]; //Создали колонки для номеров строк
	}

	for ( int i = 0; i < Cols ; i++)
	{
		for (int j = 0; j < Rows; j++)
		{
			array[i][j] = Matrix[j][i]; //Транспонирование
		}
	}
	
	return array;

	FunctionDeleteMatrix(array, Rows);
}
