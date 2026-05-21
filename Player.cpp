#include "Player.h"
#include <vector>
//#include "Item.h"
//#include "Inventory.h"
#include <algorithm>

using namespace std;

// 생성자 구현
// 초기화 리스트
Player::Player(string name, int stat[]) : name(name), hp(stat[0]), mp(stat[1]), power(stat[2]), defense(stat[3])
{
	level = 1;
	exp = 0;
	maxExp = 100;
}

// 소멸자 구현 
Player::  ~Player() {}

// Getter 구현
string Player::getPlayerName()
{
	return name;
}

string Player::getPlayerJob()
{
	return job;
}

int Player::getPlayerLevel()
{
	return level;
}

int Player::getPlayerHP()
{
	return hp;
}

int Player::getPlayerMaxHP()
{
	return maxHP;
}

int Player::getPlayerMP()
{
	return mp;
}

int Player::getPlayerMaxMP()
{
	return maxMP;
}

int Player::getPlayerPower()
{
	return power;
}

int Player::getPlayerDefense()
{
	return defense;
}

int Player::getPlayerExp()
{
	return exp;
}

int Player::getPlayerMaxExp()
{
	return maxExp;
}

/*
int Player::getPlayerInventoryStack()
{
	return inventoryStack;
}
*/

// setter 구현
string Player::setPlayerName()
{
	getline(cin, name);
	return name;
}

string Player::setPlayerJob(string job)
{
	this->job = job;
	return job;
}

int Player::setPlayerLevel(int level)
{
	this->level = level;
	return level;
}

int Player::setPlayerHP(int hp)
{
	this->hp = hp;
	return hp;
}

void Player::setPlayerMaxHP(int maxHP)
{
	this->maxHP = maxHP;
}

int Player::setPlayerMP(int mp)
{
	this->mp = mp;
	return mp;
}

void Player::setPlayerMaxMP(int maxMP)
{
	this->maxMP = maxMP;
}

int Player::setPlayerPower(int power)
{
	this->power = power;
	return power;
}

int Player::setPlayerDefense(int defense)
{
	this->defense = defense;
	return defense;
}

void Player::setPlayerExp(int exp)
{
	this->exp = exp;
}

void Player::setPlayerMaxExp(int maxExp)
{
	this->maxExp = maxExp;
}

/*
void Player::setPlayerInventoryStack(int stack)
{
	this->inventoryStack = stack;
}
*/
// 함수 구현
void Player::printPlayerStatus()
{
	cout << "\n------------------------------------\n";
	cout << "닉네임 : " << getPlayerName() << " | 직업 : " << getPlayerJob() << " | Lv." << getPlayerLevel() << " | 현재 경험치 (" << getPlayerExp() << "/" << getPlayerMaxExp() << ")\n";
	cout << "HP : " << getPlayerHP() << " | MP : " << getPlayerMP() <<
		" | 공격력 : " << getPlayerPower() << " | 방어력 : " << getPlayerDefense() << "\n";
	cout << "------------------------------------\n\n";
}

void Player::printInventory(Inventory <Item>& inventory)
{
	/*
	int index = 0;
	for (auto& item : inventory)
	{
		cout << index + 1 << ". ";
		item.PrintInfo();
		index++;
	}
	*/
	inventory.PrintAllItems();
}

/*
void Player::addItem(Inventory <Item>& inventory, Monster* monster)
{
	if (inventoryStack == 10)
		cout << "  -> 인벤토리가 부족합니다.\n";
	else
	{
		// 아이템 정보 설정
		Item droppedItem;
		droppedItem.name = monster->getDropItemName();
		droppedItem.price = monster->getDropItemPrice();

		// inventory.push_back(droppedItem);
		cout << "  -> 인벤토리에 저장되었습니다.\n";
		inventoryStack++;
	}
}
*/

/*
void Player::addPotion(Inventory <Item>& inventory, Item potion)
{
	if (inventoryStack == 10)
		cout << "  -> 인벤토리가 부족합니다.\n";
	else
	{
		inventory.addItem(potion);
		cout << "  -> 인벤토리에 저장되었습니다.\n";
		inventoryStack++;
	}
}
*/
void Player::setHP(int afterHP)
{
	setPlayerHP(afterHP);
}

void Player::setMP(int afterMP)
{
	setPlayerMP(afterMP);
}

void Player::addExp(Player* player, Monster* monster)
{
	bool isLevelup = false;
	int leftExp = 0;

	player->setPlayerExp(player->getPlayerExp() + monster->getExpReward());
	if (player->getPlayerExp() >= player->getPlayerMaxExp())
	{
		isLevelup = true;
		leftExp = player->getPlayerExp() - player->getPlayerMaxExp();
	}

	cout << "  -> 경험치 +" << monster->getExpReward() << " 획득! (현재 경험치 : " << player->getPlayerExp() << "/" << player->getPlayerMaxExp() << ")\n";

	if (isLevelup)
	{
		cout << ". . . 레벨업 조건 충족\n";
		cout << "  -> 레벨 업! Lv." << player->getPlayerLevel() << " -> Lv." << player->getPlayerLevel() + 1 << "\n";
		player->setPlayerLevel(player->getPlayerLevel() + 1);
		player->setPlayerMaxExp(player->getPlayerMaxExp() + 100);
		player->setPlayerExp(leftExp);
		cout << "  -> HP +10, MP +5, 공격력 +5 증가!\n";
		player->setPlayerHP(player->getPlayerHP() + 10);
		player->setPlayerMP(player->getPlayerMP() + 5);
		player->setPlayerPower(player->getPlayerPower() + 5);
	}
}

void Player::useItem(Player* player, Inventory<Item>& inventory)
{
	int choice;
	while (true)
	{	
		if (inventory.GetSize() == 0)
		{
			cout << "인벤토리가 비어있습니다.\n";
			break;
		}
		cout << "사용할 아이템 번호 : ";
		cin >> choice;

		if (cin.fail())
		{
			cin.clear();
			cin.ignore(10000, '\n');
			choice = -1;
		}
		else if(1 <= choice && choice <= inventory.GetSize())
		{
			string itemName = inventory.GetItemAt(choice - 1).name;
			cout << itemName << "\n";
			if (itemName == "HP 포션")
			{
				int leftHP = player->getPlayerHP();
				setHP(min(player->getPlayerHP() + 50, getPlayerMaxHP()));
				cout << " * " << itemName << " 사용! HP 50 회복 (" << leftHP << " -> " << player->getPlayerHP() << ")\n";
				// 인벤토리에서 제거
				// inventory.erase(inventory.begin() + choice - 1);
				// setPlayerInventoryStack(getPlayerInventoryStack() - 1);
				inventory.removeItem(choice - 1);
				// inventory.SetSize(inventory.GetSize() - 1);
				break;
			}
			else if (itemName == "MP 포션")
			{
				int leftMP = player->getPlayerMP();
				setMP(min(player->getPlayerMP() + 50, getPlayerMaxMP()));
				cout << " * " << itemName << " 사용! MP 50 회복 (" << leftMP << " -> " << player->getPlayerMP() << ")\n";
				// 인벤토리에서 제거
				// inventory.erase(inventory.begin() + choice - 1);
				// setPlayerInventoryStack(getPlayerInventoryStack() - 1);
				inventory.removeItem(choice - 1);
				// inventory.SetSize(inventory.GetSize() - 1);
				break;
			}
			else
			{
				cout << "해당 아이템은 사용할 수 없습니다.\n";
				break;
			}
		}

		cout << "잘못 입력했습니다. 다시 선택해주세요.\n";
	 }
}

void Player::playerTurn(Player* player, Monster* monster, Inventory<Item>& inventory)
{
	int playerChoice = -1;
		cout << "\n--- 플레이어 턴 ---\n";
		cout << "1. 공격\n";
		cout << "2. 아이템 사용\n";
		cout << "선택 : ";
		cin >> playerChoice;

		if (cin.fail())
		{
			cin.clear();
			cin.ignore(10000, '\n');
			playerChoice = -1;
		}

		switch (playerChoice)
		{
		case 1:
			player->attack(monster);
			if (monster->getMonsterHP() <= 0)
			{
				cout << "(사망)\n\n";
				cout << "★ 전투 승리!\n";
				if (inventory.GetSize() == inventory.GetCapacity())
				{
					addExp(player, monster);
					cout << "  -> " << monster->getDropItemName() << " 획득 불가!\n";
					// player->addItem(inventory, monster);
					Item droppedItem;
					droppedItem.name = monster->getDropItemName();
					droppedItem.price = monster->getDropItemPrice();
					inventory.addItem(droppedItem);
				}
				else
				{
					addExp(player, monster);
					cout << "  -> " << monster->getDropItemName() << " 획득!\n";
					// layer->addItem(inventory, monster);
					Item droppedItem;
					droppedItem.name = monster->getDropItemName();
					droppedItem.price = monster->getDropItemPrice();
					inventory.addItem(droppedItem);
				}
				break;
			}
			break;
		case 2:
			cout << "[ 인벤토리 ] \n";
			inventory.PrintAllItems();
			player->useItem(player, inventory);
			break;
		default:
			cout << "잘못 선택했습니다. 다시 선택해주세요.\n";
			playerTurn(player, monster, inventory);
			break;
		}
	
}

int Player::attackDamage(int damage, Monster* monster)
{
	damage = damage - monster->getMonsterDefense();

	if (damage <= 0)
		damage = 1;

	return damage;
}