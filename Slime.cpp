#include "Slime.h"

Slime::Slime()
{
	setMonsterName("슬라임");
	setMonsterHP(30);
	setMonsterPower(15);
	setMonsterDefense(0);
	setDropItemName("슬라임의 끈적한 젤리");
	setDropItemPrice(30);
	setExpReward(30);
}

void Slime::attack(Player* player)
{
	cout << player->getPlayerName() <<"에게 " << "공격!\n";
}