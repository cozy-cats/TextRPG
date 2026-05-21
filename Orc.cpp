#include "Orc.h"

Orc::Orc()
{
	setMonsterName("오크");
	setMonsterHP(80);
	setMonsterPower(35);
	setMonsterDefense(15);
	setDropItemName("오크의 망치");
	setDropItemPrice(70);
	setExpReward(30);
}

void Orc::attack(Player* player)
{
	cout << player->getPlayerName() << "에게 " << "공격!\n";
}