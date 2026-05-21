#pragma once
#include "Player.h"

class Thief : public Player
{
public:
	Thief(string name, int stat[]);

	void attack(Monster* monster) override;
};