#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "AlchemyWorkshop.h"

using namespace std;

AlchemyWorkshop::AlchemyWorkshop()
{
	// 레시피 생성
	recipe.push_back({ "HP포션", "허브" ,1 , "맑은 물", 1 });
	recipe.push_back({ "MP포션", "블루베리" ,1 , "맑은 물", 1 });
	recipe.push_back({ "스태미나포션", "허브" ,1 , "베리", 1 });
	InitialStock(potionStock_, "HP포션", 3);
	InitialStock(potionStock_, "MP포션", 3);
	InitialStock(potionStock_, "스태미나포션", 3);
};
AlchemyWorkshop::~AlchemyWorkshop() {};

// 전체 레시피 출력
void AlchemyWorkshop::ShowAllRecipes()
{
	cout << "\n전체 레시피\n";
	for (auto& recipes : recipe)
	{
		recipes.PrintInfo();
	}
}

// 이름으로 찾기
void AlchemyWorkshop::SearchByName(string name)
{
	bool isFound = false;
	for (const auto& r : recipe)
	{
		if (r.name.find(name) != string::npos)
		{
			r.PrintInfo(); // 조건이 맞으면 출력
			isFound = true;
		}
	}
	if(isFound == false)
		cout << "찾을 수 없습니다.\n";
}

// 재료로 찾기
void AlchemyWorkshop::SearchByIngredient(string ingredient)
{
	int findNum = 0;

	for (const auto& r : recipe)
	{
		if (r.ingredient1.find(ingredient) != string::npos || r.ingredient2.find(ingredient) != string::npos)
		{
			r.PrintInfo(); // 조건이 맞으면 출력
			findNum++;     // 찾은 개수 1 증가
		}
	}

	if (findNum == 0)
		cout << "찾을 수 없습니다.\n";
	else
		cout << "총 " << findNum << "개의 레시피를 찾았습니다.\n";
}

void AlchemyWorkshop::ShowPotionStock()
{
	int index = 1;
	for (auto it = potionStock_.begin(); it != potionStock_.end(); it++)
	{
		cout << index << ". " << it->first << " ( 재고 : " << it->second << " )\n";
		index++;
	}
}

// 포션 제작소 메뉴 출력
void AlchemyWorkshop::printPotionMenu(int& choice)
{
	while (choice != 0)
	{
		cout << "\n=== 포션 제작소 ===\n";
		cout << "1. 전체 레시피 보기\n";
		cout << "2. 포션 이름으로 검색\n";
		cout << "3. 재료로 검색\n";
		cout << "4. 포션 지급\n";
		cout << "5. 공병 반환\n";
		cout << "0. 돌아가기\n";
		cout << "선택 : ";
		cin >> choice;

		if (cin.fail())
		{
			cin.clear();
			cin.ignore(10000, '\n');
			choice = -1;
		}

		string name;
		string ingredient;

		switch (choice)
		{
		case 1:
			ShowAllRecipes();
			break;
		case 2:
			cout << "검색할 포션 이름 : ";
			cin.ignore();
			getline(cin, name);
			SearchByName(name);
			break;
		case 3:
			cout << "검색할 재료 : ";
			cin.ignore();
			getline(cin, ingredient);
			SearchByIngredient(ingredient);
			break;
		case 4:
			cout << "\n포션 재고 목록\n";
			ShowPotionStock();
			GetPotion(potionStock_);
			break;
		case 5:
			cout << "\n반환 포션 목록\n";
			ShowPotionStock();
			Return(potionStock_);
			break;
		case 0:
			cout << "메인 화면으로 돌아갑니다.\n";
			break;
		default:
			cout << "번호를 잘못선택했습니다. 다시 선택해 주세요\n\n";
			break;
		}
	}
}

void AlchemyWorkshop::InitialStock(map <string, int>& potion, string name, int num)
{
	potion.insert({ name, num });
}

int AlchemyWorkshop::GetStock(string name)
{
	auto it = potionStock_.find(name);
	return it->second;
}

void AlchemyWorkshop::GetPotion(map <string, int>& potion)
{
	int choice;
	cout << "번호 선택 : ";
	cin >> choice;

	switch (choice)
	{
	case 1:
		DispensePotion("HP포션");
		break;
	case 2:
		DispensePotion("MP포션");
		break;
	case 3:
		DispensePotion("스태미나포션");
		break;
	default:
		break;
	}
}

void AlchemyWorkshop::DispensePotion(string name)
{
	auto it = potionStock_.find(name);
	cout << it->first << " 재고 : " << it->second << "\n";
	if (it->second == 0)
	{

		cout << "  -> " << it->first << " 지급 실패 : 재고 없음!\n";
		return;
	}
	else
	{
		it->second--;
		cout << "  -> " << it->first << " 지급 (재고 : " << it->second <<")\n";
	}

}

void AlchemyWorkshop::Return(map <string, int>& potion)
{
	int choice;
	cout << "번호 선택 : ";
	cin >> choice;

	switch (choice)
	{
	case 1:
		ReturnPotion("HP포션");
		break;
	case 2:
		ReturnPotion("MP포션");
		break;
	case 3:
		ReturnPotion("스태미나포션");
		break;
	default:
		break;
	}
}

void AlchemyWorkshop::ReturnPotion(string name)
{
	auto it = potionStock_.find(name);
	if(it->second < MAX_STOCK)
		it->second++;
	cout << "  -> 공병 반환 (재고 : " << it->second << ")\n";
}