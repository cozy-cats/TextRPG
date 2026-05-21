#include "Magician.h"

Magician::Magician(string name, int stat[]) : Player(name, stat)
{
	setPlayerJob("마법사");
	cout << " * 마법사로 전직하였습니다. (MP +30)\n";
	setPlayerMaxHP(getPlayerHP() + 30);
	setPlayerMaxMP(getPlayerMP() + 30);
	setPlayerMP(min(getPlayerMP() + 30, maxMP));
}

void Magician::attack(Monster* monster)
{
	int damage = getPlayerPower();
	damage = attackDamage(damage, monster);
	cout << " [ 마법사 ]  파이어볼 발사! -> " << monster->getMonsterName() << "에게 " << damage << " 데미지!\n";
	cout << monster->getMonsterName() << " HP : " << monster->getMonsterHP() << " -> ";
	monster->setMonsterHP(monster->getMonsterHP() - damage);
	cout << monster->getMonsterHP();
}