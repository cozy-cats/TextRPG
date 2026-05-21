#pragma once
#include "Player.h"

class Archer : public Player
{
public:
	Archer(string name, int stat[]);

	void attack(Monster* monster) override;
};