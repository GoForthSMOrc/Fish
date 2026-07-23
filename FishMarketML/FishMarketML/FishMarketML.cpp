#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <clocale> //Для русского языка

#include "FunctionDeleteMatrix.h"
#include "FunctionPow.h"
#include "FunctionDeterminantMatrix.h"
#include "FunctionAlgebraicAddition.h"
#include "FunctionMultOnNumber.h"
#include "FunctionTransposition.h"
#include "FunctionMatrixMult.h"
#include "FunctionInverseMatrix.h"

using namespace std;

int main()
{
	setlocale(LC_CTYPE, "rus"); //Для русского языка

//------------------------------------------------------------------------------------------------------
    ifstream file("Fish.txt"); //Открываем файл рыбов
    if (!file.is_open()) {
        cerr << "Ошибка при открытии файла." << endl;
        return 1;
    }

    // Пропуск первой строки (заголовки)
    string headerLine;
    getline(file, headerLine); // Заголовочная строка игнорируется

    // Создаем двумерный массив размером 159 x 6
    double** data = new double* [159];
    for (int i = 0; i < 159; ++i)
    {
        data[i] = new double[6];
    }
    // Отдельный массив для истинного веса рыбов
    double* fishArray = new double [159] {};

    string line;
    int row = 0;

    while (getline(file, line)) 
    {
        istringstream iss(line);
        string token;
        vector<string> tokens;

        // Разбиваем строку на токены, используя ',' как разделитель
        while (getline(iss, token, ','))
            tokens.push_back(token);

        if (tokens.size() < 7)
        {
            continue;
        }

        // Игнорируем первый и записываем остальные
        for (int col = 0; col < 6; ++col)
        {
            if (col + 1 == 1)
            {
                data[row][col] = 1;
            }
            else
            {
                data[row][col] = stod(tokens[col + 1]);
            }
        }

        fishArray[row] = stod(tokens[1]);
        
        row++;
    }

    /*
    for (int i = 0; i < 159; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            cout << data[i][j] << "\t";
        }
        cout << endl;
    }

    cout << endl;
    */
    
    /*
    for (int i = 0; i < 159; i++)
    {
        cout << fishArray[i] << "\n";
    }
    
    cout << endl;
    */

    file.close();
//------------------------------------------------------------------------------------------------------

    double** MatrixForTransposition = new double* [6];
    for (int i = 0; i < 6; i++)
    {
        MatrixForTransposition[i] = new double[159];
    }

    double** MatrixForMultOnMatrix = new double* [6];
    for (int i = 0; i < 6; i++)
    {
        MatrixForMultOnMatrix[i] = new double[6];
    }

    double** MatrixForInverseMatrix = new double* [6];
    for (int i = 0; i < 6; i++)
    {
        MatrixForInverseMatrix[i] = new double[6];
    }

    double** MatrixForMultOnMatrix2 = new double* [6];
    for (int i = 0; i < 6; i++)
    {
        MatrixForMultOnMatrix2[i] = new double[159];
    }

    double** MatrixForMultOnMatrix3 = new double* [6];
    for (int i = 0; i < 6; i++)
    {
        MatrixForMultOnMatrix3[i] = new double[1];
    }

    double** MatrixForTrueResults = new double* [159];
    for (int i = 0; i < 159; i++)
    {
        MatrixForTrueResults[i] = new double[1];
    }

    double** MatrixForPrediction = new double* [6];
    for (int i = 0; i < 6; i++)
    {
        MatrixForPrediction[i] = new double[1];
    }

    double** MatrixForMultOnMatrix4 = new double* [1];
    for (int i = 0; i < 1; i++)
    {
        MatrixForMultOnMatrix4[i] = new double[1];
    }
    
    double** MatrixForPredictionSheet = new double* [1];
    for (int i = 0; i < 1; i++)
    {
        MatrixForPredictionSheet[i] = new double[159];
    }

    MatrixForPrediction[0][0] = 1;
    MatrixForPrediction[1][0] = 23.2;
    MatrixForPrediction[2][0] = 25.4;
    MatrixForPrediction[3][0] = 30;
    MatrixForPrediction[4][0] = 11.52;
    MatrixForPrediction[5][0] = 4.02;

    for (int i = 0; i < 159; i++)
    {
        MatrixForTrueResults[i][0] = fishArray[i];
    }
    
    double** MatrixForTransposition2 = new double* [1];
    for (int i = 0; i < 1; i++)
    {
        MatrixForTransposition2[i] = new double[6];
    }

    MatrixForTransposition = FunctionTransposition(data, 159, 6);

    /*
    cout << "X^(Trans)";
    cout << endl;
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 159; j++)
        {
            cout << MatrixForTransposition[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
    */

    MatrixForMultOnMatrix = FunctionMatrixMult(MatrixForTransposition, data, 6, 159, 159, 6);
     
    /*
    cout << "X^(Trans)*X";
    cout << endl;
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            cout << MatrixForMultOnMatrix[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
    */

    MatrixForInverseMatrix = FunctionInverseMatrix(MatrixForMultOnMatrix, 6, 6);

    /*
    cout << "(X^(Trans)*X)^(-1)";
    cout << endl;
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            cout << MatrixForInverseMatrix[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
    */

    MatrixForMultOnMatrix2 = FunctionMatrixMult(MatrixForInverseMatrix, MatrixForTransposition, 6, 6, 6, 159);

    /*
    cout << "((X^(Trans)*X)^(-1))*X^(T)";
    cout << endl;
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 159; j++)
        {
            cout << MatrixForMultOnMatrix2[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
    */

    MatrixForMultOnMatrix3 = FunctionMatrixMult(MatrixForMultOnMatrix2, MatrixForTrueResults, 6, 159, 159, 1);

    //Веса
    /*
    for (int i = 0; i < 6; i++)
    {
        for (int j = 0; j < 1; j++)
        {
            cout << MatrixForMultOnMatrix3[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
    */

    MatrixForTransposition2 = FunctionTransposition(MatrixForMultOnMatrix3, 6, 1);

    /*
    * Транспонированные веса
    for (int i = 0; i < 1; i++)
    {
        for (int j = 0; j < 6; j++)
        {
            cout << MatrixForTransposition2[i][j] << "\t";
        }
        cout << endl;
    }
    cout << endl;
    */

    cout << "Полученные веса:\n";
    for (int i = 0; i < 6; i++)
    {
        cout << MatrixForMultOnMatrix3[i][0] << "\n";
    }
    cout << endl;

    MatrixForMultOnMatrix4 = FunctionMatrixMult(MatrixForTransposition2, MatrixForPrediction, 1,6,6,1);
    
    MatrixForPredictionSheet = FunctionMatrixMult(MatrixForTransposition2, MatrixForTransposition, 1, 6, 6, 159);

    /*
    double MatrixPred[1][159];

    for (int i = 0; i < 1; i++)
    {
        for (int j = 0; j < 159; j++)
        {
            MatrixPred[i][j] = MatrixForPredictionSheet[i][j];
        }
    }
    */

    ofstream file2("outputFish.txt");

    if (file2.is_open()) 
    {
        // Пишем каждый элемент массива в строку файла
        for (int j = 0; j < 159; ++j)
        {
            file2 << MatrixForPredictionSheet[0][j] << endl;
        }

        cout << "Запись выполнена успешно." << endl;
        file2.close();
    }
    else {
        cerr << "Ошибка открытия файла." << endl;
    }

    cout << "Полученное предсказание:\n";
    cout << MatrixForMultOnMatrix4[0][0];

    FunctionDeleteMatrix(MatrixForTransposition, 6);
    FunctionDeleteMatrix(MatrixForMultOnMatrix, 6);
    FunctionDeleteMatrix(MatrixForInverseMatrix, 6);
    FunctionDeleteMatrix(MatrixForMultOnMatrix2, 6);
    FunctionDeleteMatrix(MatrixForMultOnMatrix3, 6);
    FunctionDeleteMatrix(MatrixForTrueResults, 159);
    FunctionDeleteMatrix(MatrixForMultOnMatrix4, 1);
    FunctionDeleteMatrix(MatrixForTransposition2, 1);
    // Освобождение памяти матрицы, которая получает данные с файла Рыбов
    for (int i = 0; i < 159; i++)
    {
        delete[] data[i];
    }
    delete[] data;
    delete[] fishArray;
}