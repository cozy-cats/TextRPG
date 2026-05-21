#pragma once
#include <iostream>
#include <string>
#include <map>
#include "PotionRecipe.h"

using namespace std;

class AlchemyWorkshop
{
protected:
	vector<PotionRecipe> recipe;
	map <string, int> potionStock_;
	int MAX_STOCK = 3;
public:
	AlchemyWorkshop();
	~AlchemyWorkshop();

	void printPotionMenu(int& choice);
	void ShowAllRecipes();
	void ShowPotionStock();
	void SearchByName(string name);
	void SearchByIngredient(string ingredient);
	void InitialStock(map <string, int>& potion, string name, int num);
	void GetPotion(map <string, int>& potion);
	void DispensePotion(string name);
	void Return(map <string, int>& potion);
	void ReturnPotion(string name);
	int GetStock(string name);
};