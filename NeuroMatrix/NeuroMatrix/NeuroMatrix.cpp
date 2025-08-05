#include <iostream>
#include "FunctionDeleteMatrix.h"
#include "FunctionPow.h"
#include "FunctionDeterminantMatrix.h"
#include "FunctionAlgebraicAddition.h"
#include "FunctionTransposition.h" //Соответсвующие заголовочные файлы с функциями
#include "FunctionMultOnNumber.h"
#include "FunctionSummOnNumber.h"
#include "FunctionQuotientOnNumber.h"
#include "FunctionDifferenceOnNumber.h"
#include "FunctionSummOnVector.h"
#include "FunctionAdamar.h"
#include "FunctionMatrixMult.h"
#include "FunctionInverseMatrix.h"
#include "FunctionWeightsOfRegression.h"
#include "FunctionRegression.h"
#include <string>
#include <fstream>
#include <sstream>
#include <vector>
#include <clocale> //Для русского языка

using namespace std; //Чтобы не писать std::cout

int convertSpecies(const string& speciesName) {
    if (speciesName == "Iris-setosa") return 1;
    else if (speciesName == "Iris-versicolor") return 2;
    else if (speciesName == "Iris-virginica") return 3;
    else return -1; // случай неизвестного вида
}

int main()
{
    setlocale(LC_CTYPE, "rus"); //Для русского языка

    

    int Rows;
    int Cols;
    double NumberForMult = 5; //Число на которое умножаем
    double NumberForSumm = 5; //Число с которым суммируем
    double NumberForQuot = 5; //Число на которое делим
    double NumberForDiff = 5; //Число, которое вычитаем
    double NumberForDegreeNumber = -1;
    double NumberForDegree = 5;
    double NumberForDeterminant;

    cout << "Enter Rows \n";
    cin >> Rows;
    cout << "Enter Cols \n";
    cin >> Cols;
    cout << endl;

    cout << "Функция возведения в целочисленную положительную степень числа: " << NumberForDegreeNumber << " в степень: " << NumberForDegree << "\n";
    cout << endl;
    NumberForDegreeNumber = FunctionPow(NumberForDegreeNumber, NumberForDegree);
    cout << NumberForDegreeNumber << "\n";
    cout << endl;

    double** Matrix = new double* [Rows]; //Создание массива для первой исходной матрицы
    double** Matrix2 = new double* [Rows]; //Создание массива для второй исходной матрицы
    double** MatrixIdentity = new double* [Rows]; //Создание массива для единичной матрицы

    double** MatrixForTransposition = new double* [Cols]; //Создание массива для матрицы транспонирования и выделение для него памяти
    double** MatrixForMultOnNumber = new double* [Rows]; //Создание массива для матрицы умножения на число и выделение для него памяти
    double** MatrixForSummOnNumber = new double* [Rows]; //Создание массива для матрицы суммы с числом и выделение для него памяти
    double** MatrixForQuotientOnNumber = new double* [Rows]; //Создание массива для матрицы деления на число и выделение для него памяти
    double** MatrixForDifferenceOnNumber = new double* [Rows]; //Создание массива для матрицы разности с числом и выделение для него памяти
    double** MatrixForSummOnVector = new double* [Rows]; //Создание массива для матрицы суммы с вектором и выделение для него памяти
    double* VectorForSumm = new double [Rows]; //Создание массива для вектора, который будет суммироваться
    double** MatrixForAdamar = new double* [Rows]; //Создание массива для матрицы поэлементного умножения с матрицей (Умножение Адамара)
    double** MatrixForMultOnMatrix = new double* [Rows]; //Создание массива для матрицы для перемножения матриц
    double** MatrixForInverseMatrix = new double* [Rows]; //Создание массива для обратной матрицы

    ifstream file("Iris.txt");
    if (!file.is_open()) {
        cerr << "Ошибка при открытии файла." << endl;
        return 1;
    }

    // Пропуск первой строки (заголовки)
    string headerLine;
    getline(file, headerLine); // Заголовочная строка игнорируется

    // Создаем двумерный массив размером 150 x 4
    double** data = new double* [150];
    for (int i = 0; i < 150; ++i)
        data[i] = new double[4];

    // Отдельный массив для видов цветов
    int* speciesArray = new int[150];

    string line;
    int row = 0;

    while (getline(file, line)) {
        istringstream iss(line);
        string token;
        vector<string> tokens;

        // Разбиваем строку на токены, используя ',' как разделитель
        while (getline(iss, token, ','))
            tokens.push_back(token);

        // Игнорируем первый и последний столбец, записываем остальные
        for (int col = 0; col < 4; ++col) {
            data[row][col] = stod(tokens[col + 1]);
        }

        // Преобразуем название вида цветка в соответствующий номер
        speciesArray[row] = convertSpecies(tokens.back()); // Последний элемент в списке - вид цветка

        row++;
    }

    file.close();

    // Проверка нескольких записей
    for (int i = 0; i < 150; ++i) {
        for (int j = 0; j < 4; ++j) {
            cout << data[i][j] << "\t"; // Основные данные
        }
        cout << speciesArray[i] << endl; // Вид цветка
    }

    //Для создания исходных матриц и матрицы перемножения
    for (int i = 0; i < Rows; i++)
    {
        Matrix[i] = new double[Cols];
        Matrix2[i] = new double[Cols];
        MatrixForMultOnMatrix[i] = new double[Cols];
        MatrixIdentity[i] = new double[Cols];
        MatrixForInverseMatrix[i] = new double[Cols];
    }

    for (int i = 0; i < Rows; i++) //Заполнение матрицы рандомными числами от 0 до 10
    {
        for (int j = 0; j < Cols; j++)
        {
            Matrix[i][j] = rand() % 10;
            Matrix2[i][j] = rand() % 10;
        }
    }

    for (int i = 0; i < Rows; i++) //Заполнение единичной матрицы, так, чтобы по главной диагонали были 1, а остальное 0
    {
        for (int j = 0; j < Cols; j++)
        {
            if (i == j)
            {
                MatrixIdentity[i][j] = 1;
            }
            else
            {
                MatrixIdentity[i][j] = 0;
            }
        }
    }

    cout << "Исходная матрица один:\n";
    cout << endl;
    for (int i = 0; i < Rows; i++) //Вывод исходной матрицы
    {
        for (int j = 0; j < Cols; j++)
        {
            cout << Matrix[i][j] << "\t";
        }
        
        cout << endl;
    }

    cout << endl;

    MatrixForInverseMatrix = FunctionInverseMatrix(Matrix, Rows, Cols);

    cout << "Обратная матрица для матрицы один  \n";
    cout << endl;
    for (int i = 0; i < Rows; i++) //Вывод матрицы обратной
    {
        for (int j = 0; j < Cols; j++)
        {
            cout << MatrixForInverseMatrix[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;

    cout << "Исходная матрица два:\n";
    cout << endl;
    for (int i = 0; i < Rows; i++) //Вывод исходной матрицы
    {
        for (int j = 0; j < Cols; j++)
        {
            cout << Matrix2[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;

    //Для создания матрицы для умножения Адамара
    for (int i = 0; i < Rows; i++)
    {
        MatrixForAdamar[i] = new double[Cols];
    }

    MatrixForAdamar = FunctionAdamar(Matrix, Matrix2, Rows, Cols); //Вызов функции для умножения Адамара

    cout << "Поэлементное умножение матриц (Умножение Адамара):\n";
    cout << endl;
    for (int i = 0; i < Rows; i++) //Вывод матрицы Адамара
    {
        for (int j = 0; j < Cols; j++)
        {
            cout << MatrixForAdamar[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;

    MatrixForMultOnMatrix = FunctionMatrixMult(Matrix, Matrix2, Rows, Cols); //Вызов функции для перемножения матриц

    cout << "Перемножение матриц:\n";
    cout << endl;
    for (int i = 0; i < Rows; i++) //Вывод результата перемножения матриц
    {
        for (int j = 0; j < Cols; j++)
        {
            cout << MatrixForMultOnMatrix[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;

    //Для создания матрицы транспонирования
    for (int i = 0; i < Cols; i++)
    {
        MatrixForTransposition[i] = new double[Rows];
    }

    MatrixForTransposition = FunctionTransposition(Matrix, Rows, Cols); //Вызов функции для транспонирования

    cout << "Транспонированная матрица:\n";
    cout << endl;
    for (int i = 0; i < Cols; i++) //Вывод транспонированной матрицы
    {
        for (int j = 0; j < Rows; j++)
        {
            cout << MatrixForTransposition[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;

    //Для создания матрицы умноженной на число
    for (int i = 0; i < Rows; i++)
    {
        MatrixForMultOnNumber[i] = new double[Cols];
    }

    MatrixForMultOnNumber = FunctionMultOnNumber(Matrix, Rows, Cols, NumberForMult); //Вызов функции для умножения на число

    cout << "Матрица умноженная на число: " << NumberForMult << "\n";
    cout << endl;
    for (int i = 0; i < Rows; i++) //Вывод, умноженной на число, матрицы
    {
        for (int j = 0; j < Cols; j++)
        {
            cout << MatrixForMultOnNumber[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;

    //Для создания матрицы суммирования на число
    for (int i = 0; i < Rows; i++)
    {
        MatrixForSummOnNumber[i] = new double[Cols];
    }

    MatrixForSummOnNumber = FunctionSummOnNumber(Matrix, Rows, Cols, NumberForSumm); //Вызов функции для суммирования матрицы с числом

    cout << "Матрица сложенная с числом: " << NumberForSumm << "\n";
    cout << endl;
    for (int i = 0; i < Rows; i++) //Вывод матрицы сложенной с числом
    {
        for (int j = 0; j < Cols; j++)
        {
            cout << MatrixForSummOnNumber[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;

    //Для создания матрицы вычитающей число
    for (int i = 0; i < Rows; i++)
    {
        MatrixForQuotientOnNumber[i] = new double[Cols];
    }

    MatrixForQuotientOnNumber = FunctionQuotientOnNumber(Matrix, Rows, Cols, NumberForQuot); //Вызов функции для разности матрицы с числом

    cout << "Матрица с делением на число: " << NumberForQuot << "\n";
    cout << endl;
    for (int i = 0; i < Rows; i++) //Вывод матрицы разности с числом
    {
        for (int j = 0; j < Cols; j++)
        {
            cout << MatrixForQuotientOnNumber[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;

    //Для создания матрицы с вычтенным числом
    for (int i = 0; i < Rows; i++)
    {
        MatrixForDifferenceOnNumber[i] = new double[Cols];
    }

    MatrixForDifferenceOnNumber = FunctionDifferenceOnNumber(Matrix, Rows, Cols, NumberForDiff); //Вызов функции для деления матрицы на число

    cout << "Матрица с вычтенным числом: " << NumberForDiff << "\n";
    cout << endl;
    for (int i = 0; i < Rows; i++) //Вывод матрицы деленной на число
    {
        for (int j = 0; j < Cols; j++)
        {
            cout << MatrixForDifferenceOnNumber[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;

    //Создание вектора для суммы, все значения 10
    for (int i = 0; i < Rows; i++)
    {
        VectorForSumm[i] = 10;
    }
    //Для создания матрицы сложения на вектор
    for (int i = 0; i < Rows; i++)
    {
        MatrixForSummOnVector[i] = new double[Cols];
    }

    MatrixForSummOnVector = FunctionSummOnVector(Matrix, Rows, Cols, VectorForSumm); //Вызов функции сложения матрицы и вектора

    cout << "Матрица сложенная с вектором к каждом столбце " << NumberForDiff << "\n";
    cout << endl;
    for (int i = 0; i < Rows; i++) //Вывод матрицы деленной на число
    {
        for (int j = 0; j < Cols; j++)
        {
            cout << MatrixForSummOnVector[i][j] << "\t";
        }

        cout << endl;
    }

    cout << endl;


    delete[] VectorForSumm; //Удаление вектора, который прибавляют к матрице

    FunctionDeleteMatrix(MatrixForTransposition, Rows); //Удаление матрицы для транспонирования и выделенной для него памяти
    FunctionDeleteMatrix(Matrix, Rows); //Удаление исходной матрицы и выделенной для нее памяти
    FunctionDeleteMatrix(Matrix2, Rows); //Удаление исходной матрицы2 и выделенной для нее памяти
    FunctionDeleteMatrix(MatrixForAdamar, Rows); //Удаление матрицы умножения Адамара и выделенной для нее памяти
    FunctionDeleteMatrix(MatrixForMultOnNumber, Rows); //Удаление матрицы для умножения на число и выделенной для него памяти
    FunctionDeleteMatrix(MatrixForSummOnNumber, Rows); //Удаление матрицы для суммы с числом
    FunctionDeleteMatrix(MatrixForQuotientOnNumber, Rows); //Удаление матрицы для деления на число
    FunctionDeleteMatrix(MatrixForDifferenceOnNumber, Rows); //Удаление матрицы для вычитания числа
    FunctionDeleteMatrix(MatrixForSummOnVector, Rows); //Удаление матрицы для суммы с вектором
    FunctionDeleteMatrix(MatrixIdentity, Rows); //Удаление единичной матрицы
    FunctionDeleteMatrix(MatrixForMultOnMatrix, Rows); //Удаление матрицы для перемножения матриц
    FunctionDeleteMatrix(MatrixForInverseMatrix, Rows); //Удаление обратной матрицы для матрицы один

    // Освобождение памяти
    for (int i = 0; i < 150; ++i) delete[] data[i];
    delete[] data;
    delete[] speciesArray;
}



