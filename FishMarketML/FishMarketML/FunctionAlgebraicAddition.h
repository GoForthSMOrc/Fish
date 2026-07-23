#pragma once

double** FunctionAlgebraicAddition(double** Matrix, int Rows, int Cols)
{
	double** MatrixForAlgebraicAddition = new double* [Rows]; //Матрица алгебраических дополнений
	double** array = new double* [Rows]; //Создали основной массив для матрицы
	for (int i = 0; i < Rows; i++)
	{
		array[i] = new double[Cols]; //Создали колонки для номеров строк
		MatrixForAlgebraicAddition[i] = new double[Cols];
	}

	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols; j++)
		{
			array[i][j] = Matrix[i][j]; //Массив получает свои значения от входной матрицы
		}
	}

	double** arraymini = new double* [Rows - 1]; //Создали массив для определителя матрицы размерности на 1 меньше основной. Нужен для разложения по строчке.
	for (int i = 0; i < Rows - 1; i++)
	{
		arraymini[i] = new double[Cols - 1]; //Создали колонки для номеров строк
	}

	for (int i = 0; i < Rows - 1; i++)
	{
		for (int j = 0; j < Cols - 1; j++)
		{
			arraymini[i][j] = 0; //Матрица меньшей размерности на 1 заполняется нулями
		}
	}

	if (Rows == 2 && Cols == 2)
	{
		for (int i = 0; i < Rows; i++)
		{
			for (int j = 0; j < Cols; j++)
			{
				MatrixForAlgebraicAddition[i][j] = FunctionPow(-1, ((i + 1) + (j + 1))) * array[1 - i][1 - j]; //Влияет ли на расчет элементов матрицы, то, что i и j начинаются с нуля?
			}
		}
	}
	else
	{
		for (int i = 0; i < Rows; i++) //Тут много сложнее
		{
			for (int j = 0; j < Cols; j++)
			{
				for (int k = 0, r = 0; k < Rows; ++k)
				{
					if (k != i)
					{
						for (int g = 0, c = 0; g < Cols; ++g)
						{
							if (g != j)
							{
								arraymini[r][c++] = array[k][g];
							}
						}
						r++;
					}
				}
				MatrixForAlgebraicAddition[i][j] = FunctionPow(-1, ((i + 1) + (j + 1))) * FunctionDeterminantMatrix(arraymini, Rows - 1, Cols - 1);
			}
		}
	}

	return MatrixForAlgebraicAddition;

	FunctionDeleteMatrix(array, Rows);
	FunctionDeleteMatrix(arraymini, Rows - 1);
	FunctionDeleteMatrix(MatrixForAlgebraicAddition, Rows);
}
