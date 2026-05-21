#pragma once
#include "Player.h"

class Warrior : public Player
{
public:
	Warrior(string name, int stat[]);

	void attack(Monster* monster) override;
};