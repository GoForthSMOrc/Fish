#pragma once

double FunctionPow(double Number, double Degree)
{
	double NumberForDegreeNumber = Number;
	for (int i = 1; i < Degree; i++)
	{
		NumberForDegreeNumber *= Number;
	}

	return NumberForDegreeNumber;
}
