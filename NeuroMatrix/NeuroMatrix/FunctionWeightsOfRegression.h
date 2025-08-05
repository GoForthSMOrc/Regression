double** FunctionWeightsOfRegression(double** Xarray, double** Yarray, int Rows, int Cols)
{	
	double** FirstMultMatrix = new double* [Rows];
	double** SecondMultMatrix = new double* [Rows];
	double** ThirdMultMatrix = new double* [Rows];
	double** InverseMatrix = new double* [Rows];
	double** XtrainMatrix = new double* [Rows]; //Создали номера строк
	for (int i = 0; i < Rows; i++)
	{
		XtrainMatrix[i] = new double[Cols]; //Создали колонки для номеров строк
		FirstMultMatrix[i] = new double[Cols];
		InverseMatrix[i] = new double[Cols];
		SecondMultMatrix[i] = new double[Cols];
		ThirdMultMatrix[i] = new double[Cols];
	}

	double** YtrainMatrix = new double* [Rows]; //Создали номера строк
	for (int i = 0; i < Rows; i++)
	{
		YtrainMatrix[i] = new double[Cols]; //Создали колонки для номеров строк
	}

	double** XtrainMatrixForTransposition = new double* [Rows]; //Создали номера строк
	for (int i = 0; i < Rows; i++)
	{
		XtrainMatrixForTransposition[i] = new double[Cols]; //Создали колонки для номеров строк
	}

	for (int i = 0; i < Rows; i++)
	{
		for (int j = 0; j < Cols; j++)
		{
			XtrainMatrix[i][j] = Xarray[i][j];
			YtrainMatrix[i][j] = Yarray[i][j];
		}
	}

	XtrainMatrixForTransposition = FunctionTransposition(XtrainMatrix,Rows,Cols);
	FirstMultMatrix = FunctionMatrixMult(XtrainMatrixForTransposition, XtrainMatrix, Rows, Cols);
	InverseMatrix = FunctionInverseMatrix(FirstMultMatrix, Rows, Cols);
	SecondMultMatrix = FunctionMatrixMult(InverseMatrix, XtrainMatrixForTransposition, Rows, Cols);
	ThirdMultMatrix = FunctionMatrixMult(SecondMultMatrix, YtrainMatrix, Rows, Cols);

	return ThirdMultMatrix;

	FunctionDeleteMatrix(FirstMultMatrix,Rows);
	FunctionDeleteMatrix(SecondMultMatrix, Rows);
	FunctionDeleteMatrix(ThirdMultMatrix, Rows);
	FunctionDeleteMatrix(InverseMatrix, Rows);
	FunctionDeleteMatrix(XtrainMatrix, Rows);
	FunctionDeleteMatrix(YtrainMatrix, Rows);
	FunctionDeleteMatrix(XtrainMatrixForTransposition, Rows);
}
