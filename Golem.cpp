#include <iostream>
#include "Golem.h"

Golem::Golem()
{
	setMonsterName("골렘");
	setMonsterHP(50);
	setMonsterPower(25);
	setMonsterDefense(10);
	setDropItemName("골렘의 허브");
	setDropItemPrice(50);
	setExpReward(40);
}

void Golem::attack(Player* player)
{
	cout << player->getPlayerName() << "에게 " << "바위를 던집니다!\n";
}