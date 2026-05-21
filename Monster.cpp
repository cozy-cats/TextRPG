#include "Monster.h"

Monster::Monster() {};

Monster::~Monster() {};

// getter
string Monster::getMonsterName()
{
	return name;
}

int Monster::getMonsterHP()
{
	return hp;
}

int Monster::getMonsterPower()
{
	return power;
}

int Monster::getMonsterDefense()
{
	return defense;
}

string Monster::getDropItemName()
{
	return dropItemName;
}

int Monster::getDropItemPrice()
{
	return dropItemPrice;
}

int Monster::getExpReward()
{
	return expReward;
}

// setter
string Monster::setMonsterName(string name)
{
	this->name = name;
	return name;
}

int Monster::setMonsterHP(int hp)
{
	this->hp = hp;
	return hp;
}

int Monster::setMonsterPower(int power)
{
	this->power = power;
	return power;
}

int Monster::setMonsterDefense(int defense)
{
	this->defense = defense;
	return defense;
}

string Monster::setDropItemName(string itemName)
{
	this->dropItemName = itemName;
	return dropItemName;
}

int Monster::setDropItemPrice(int itemPrice)
{
	this->dropItemPrice = itemPrice;
	return dropItemPrice;
}

void Monster::setExpReward(int reward)
{
	this->expReward = reward;
}

int Monster::attackDamage(Player* player)
{
	int damage = power - player->getPlayerDefense();

	if (damage <= 0)
		damage = 1;
	


	return damage;
}