#pragma once
#include <iostream>
#include <string>
#include "Player.h"

using namespace std;

class Player;

class Monster
{
protected:
	string name;
	int hp;
	int power;
	int defense;
	string dropItemName;
	int dropItemPrice;
	int expReward;

public:
	Monster();
	virtual ~Monster();

	// getter
	string getMonsterName();
	int getMonsterHP();
	int getMonsterPower();
	int getMonsterDefense();
	string getDropItemName();
	int getDropItemPrice();
	int getExpReward();

	// setter
	string setMonsterName(string name);
	int setMonsterHP(int hp);
	int setMonsterPower(int power);
	int setMonsterDefense(int defense);
	string setDropItemName(string itemName);
	int setDropItemPrice(int itemPrice);
	void setExpReward(int reward);

	virtual void attack(Player* player) = 0;
	int attackDamage(Player* player);
};