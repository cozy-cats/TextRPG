#pragma once
#include <iostream>
#include <string>

using namespace std;

struct PotionRecipe
{
	string name;
	string ingredient1;
	int ingredient1Num;
	string ingredient2;
	int ingredient2Num;

	void PrintInfo() const
	{
		cout << "-> " << name << " (" << ingredient1  << " x" << ingredient1Num << ", " << ingredient2 << " x" << ingredient2Num << ")\n";
	}
};