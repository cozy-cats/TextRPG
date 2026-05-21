#pragma once
#include "Player.h"

class Magician : public Player
{
public:
	Magician(string name, int stat[]);

	void attack(Monster* monster) override;
};
