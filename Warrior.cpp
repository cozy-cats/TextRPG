#include "Warrior.h"

Warrior::Warrior(string name, int stat[]) : Player(name, stat)
{
	setPlayerJob("전사");
	cout << " * 전사로 전직하였습니다. (HP +30)\n";
	setPlayerMaxHP(getPlayerHP() + 30);
	setPlayerMaxMP(getPlayerMP());
	setPlayerHP(min(getPlayerHP() + 30, maxHP));
}

void Warrior::attack(Monster* monster)
{
	int damage = getPlayerPower();
	damage = attackDamage(damage, monster);
	cout << " [ 전사 ] 장검을 휘두른다! -> " << monster->getMonsterName() << "에게 " << damage << " 데미지!\n";
	cout << monster->getMonsterName() << " HP : " << monster->getMonsterHP() << " -> ";
	monster->setMonsterHP(monster->getMonsterHP() - damage);
	cout << monster->getMonsterHP();
}