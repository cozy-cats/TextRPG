#pragma once
#include <iostream>
#include <string>

using namespace std;

struct Item
{
	string name;
	int price = 0;
	// 아이템 정보 출력
	void PrintInfo() const
	{
		cout << name << " (" << price << "G)\n";
	}

	static bool compareByPrice(const Item& a, const Item& b)
	{
		return a.price < b.price;
	}
};