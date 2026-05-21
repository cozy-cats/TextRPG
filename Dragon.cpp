#include "Dragon.h"

Dragon::Dragon()
{
	setMonsterName("드래곤");
	setMonsterHP(200);
	setMonsterPower(60);
	setMonsterDefense(20);
	setDropItemName("드래곤의 정수");
	setDropItemPrice(120);
	setExpReward(100);
}

void Dragon::attack(Player* player)
{
	cout << player->getPlayerName() << "에게 " << "불을 뿜는다!\n";
}