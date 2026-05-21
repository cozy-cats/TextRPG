#include "Thief.h"

Thief::Thief(string name, int stat[]) : Player(name, stat)
{
	setPlayerJob("도적");
	cout << " * 도적으로 전직하였습니다. (공격력 +10)\n";
	setPlayerMaxHP(getPlayerHP() + 30);
	setPlayerMaxMP(getPlayerMP() + 30);
	setPlayerPower(getPlayerPower() + 10);
}

void Thief::attack(Monster* monster)
{
	int damage = getPlayerPower() / 5;
	damage = attackDamage(damage, monster);
	cout << " [ 도적 ]  단검을 찌른다! -> " << monster->getMonsterName() << "에게 " << damage << " 데미지! (x5)\n";
	cout << monster->getMonsterName() << " HP : " << monster->getMonsterHP() << " -> ";
	monster->setMonsterHP(monster->getMonsterHP() - (damage * 5));
	cout << monster->getMonsterHP();
}