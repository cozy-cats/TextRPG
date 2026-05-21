#pragma once
#include <iostream>
#include <string>

using namespace std;

struct Potion
{
	string name;
	int price = 0;
	int number = 0;
	// 아이템 정보 출력
	void PrintInfo() const
	{
		cout << name << " (" << price << "G)\n";
	}
};