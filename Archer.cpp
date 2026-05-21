#include "Archer.h"

Archer::Archer(string name, int stat[]) : Player(name, stat)
{
	setPlayerJob("궁수");
	cout << " * 궁수로 전직하였습니다. (방어력 +10)\n";
	setPlayerMaxHP(getPlayerHP());
	setPlayerMaxMP(getPlayerMP());
	setPlayerDefense(getPlayerDefense() + 10);
}

void Archer::attack(Monster* monster)
{
	int damage = getPlayerPower() / 3;
	damage = attackDamage(damage, monster);
	cout << " [ 궁수 ] 화살을 쏜다! -> " << monster->getMonsterName() << "에게 " << damage << " 데미지! (x3)\n";
	cout << monster->getMonsterName() << " HP : " << monster->getMonsterHP() << " -> ";
	monster->setMonsterHP(monster->getMonsterHP() - (damage * 3));
	cout << monster->getMonsterHP();
}