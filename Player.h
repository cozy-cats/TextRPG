#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "Monster.h"
#include "Item.h"
#include "Inventory.h"

using namespace std;

class Monster;

class Player
{
protected:
	string name;
	string job;
	int level;
	int hp;
	int maxHP = 100;
	int mp;
	int maxMP = 100;
	int power;
	int defense;
	int exp;
	int maxExp;
	// int inventoryStack = 0;
public:
	Player(string name, int stat[]);
	virtual ~Player();

	// getter
	string getPlayerName();
	string getPlayerJob();
	int getPlayerLevel();
	int getPlayerHP();
	int getPlayerMaxHP();
	int getPlayerMP();
	int getPlayerMaxMP();
	int getPlayerPower();
	int getPlayerDefense();
	int getPlayerExp();
	int getPlayerMaxExp();
	// int getPlayerInventoryStack();

	// setter
	string setPlayerName();
	string setPlayerJob(string job);
	int setPlayerLevel(int level);
	int setPlayerHP(int hp);
	void setPlayerMaxHP(int maxHP);
	int setPlayerMP(int mp);
	void setPlayerMaxMP(int maxMP);
	int setPlayerPower(int power);
	int setPlayerDefense(int defense);
	void setPlayerExp(int exp);
	void setPlayerMaxExp(int maxExp);
	// void setPlayerInventoryStack(int stack);

	// 함수
	void printPlayerStatus();
	void playerTurn(Player* Player, Monster* monster, Inventory <Item>& inventory);
	virtual void attack(Monster * monster) = 0;
	void addItem(Inventory <Item>& inventory, Monster* monster);
	void addExp(Player* player, Monster* monster);
	void addPotion(Inventory <Item>& inventory, Item potion);
	void setHP(int afterHP);
	void setMP(int afterMP);
	void useItem(Player* player, Inventory <Item>& inventory);
	int attackDamage(int damage, Monster* monster);
	void printInventory(Inventory <Item>& inventory);

};