#include <iostream>
#include <string>
#include <vector>
#include <map>
#include "Warrior.h"
#include "Magician.h"
#include "Thief.h"
#include "Archer.h"
#include "Slime.h"
#include "Golem.h"
#include "Orc.h"
#include "Dragon.h"
#include "Item.h"
#include "Inventory.h"
#include "AlchemyWorkshop.h"

using namespace std;

/*
struct Item
{
	string name;
	int price;
	// 아이템 정보 출력
	void PrintInfo() const
	{
		cout << name << " (" << price << "G)\n";
	}
};
*/
// int inventoryStack = 0;
int clearStack = 1;

void printStatus(string name, int stat[])
{
	// 이름 출력
	cout << "\n====================================\n";
	cout << "	" << name << " 의 현재 능력치\n";
	cout << "====================================\n";

	// 능력치 출력
	cout << "HP : " << stat[0] << "		MP : " << stat[1] << "\n";
	cout << "공격력 : " << stat[2] << "	방어력 : " << stat[3] << "\n";
	cout << "====================================\n\n";
}

void checkInputHPMP(int stat[])
{
	while (stat[0] < 50 || stat[1] < 50)
	{
		cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요.\n";
		cout << "HP와 MP를 입력해주세요 : ";
		cin >> stat[0] >> stat[1];

		if (stat[0] > 50 && stat[1] > 50)
			break;
	}
}

void checkInputAttackAmmo(int stat[])
{
	while (stat[2] < 10 || stat[3] < 10)
	{
		cout << "공격력이나 방어력의 값이 너무 작습니다. 다시 입력해주세요.\n";
		cout << "공격력과 방어력을 입력해주세요 : ";
		cin >> stat[2] >> stat[3];

		if (stat[2] > 10 && stat[3] > 10)
			break;
	}
}

// 캐릭터 메뉴 출력
void printMenu(string name, int stat[], bool& isGameStart, int& choice, int& hpPotion, int& mpPotion)
{
	cout << "============================================\n";
	cout << "< 캐릭터 강화 >\n";
	cout << "1. HP UP		" << "2. MP UP		" << "3. 공격력 2배	\n";
	cout << "4. 방어력 2배		" << "5. 현재 능력치		" << "0. 게임 시작\n";
	cout << "============================================\n";
	cout << "번호를 선택해주세요 : ";
	cin >> choice;

	if (cin.fail())
	{
		cin.clear();
		cin.ignore(10000, '\n');
		choice = -1;
	}

	switch (choice)
	{
	case 1:
		if (hpPotion == 0)
		{
			cout << "포션 부족\n\n";
			break;
		}
		else
		{
			hpPotion--;
			cout << " * HP가 20 증가했습니다. (HP 포션 차감 : 남은 포션 " << hpPotion << "개)\n\n";
			stat[0] += 20;
			break;
		}
	case 2:
		if (mpPotion == 0)
		{
			cout << "포션 부족\n\n";
			break;
		}
		else
		{
			mpPotion--;
			cout << " * MP가 20 증가했습니다. (MP 포션 차감 : 남은 포션 " << mpPotion << "개)\n\n";
			stat[1] += 20;
			break;
		}
		break;
	case 3:
		stat[2] *= 2;
		cout << " * 공격력이 2배 증가했습니다. (현재 공격력 :  " << stat[2] << ")\n\n";
		break;
	case 4:
		stat[3] *= 2;
		cout << " * 방어력이 2배 증가했습니다. (현재 방어력 :  " << stat[3] << ")\n\n";
		break;
	case 5:
		printStatus(name, stat);
		break;
	case 0:
		cout << "게임을 시작합니다!\n\n";
		isGameStart = true;
		break;

	default:
		cout << "번호를 잘못선택했습니다. 다시 선택해 주세요\n\n";
		break;
	}
}

// 경험치 추가 -> Player 클래스로 이동
/*
void addExp(Player* player, Monster* monster)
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
*/
// 인벤토리에 아이템 추가 -> Player 클래스로 이동
/*
void addItem(vector<Item>& inventory, Monster* monster)
{
	if (inventoryStack == 10)
		cout << "  -> 인벤토리가 부족합니다.\n";
	else
	{
		// 아이템 정보 설정
		Item droppedItem;
		droppedItem.name = monster->getDropItemName();
		droppedItem.price = monster->getDropItemPrice();

		inventory.push_back(droppedItem);
		cout << "  -> 인벤토리에 저장되었습니다.\n";
		inventoryStack++;
	}
}
*/
// 인벤토리 확인 함수 -> Player 클래스로 이동
/*
void printInventory(vector<Item>& inventory)
{
	int index = 0;
	for (auto& item : inventory)
	{
		cout << index + 1 << ". ";
		item.PrintInfo();
		index++;
	}
}
*/

void ShowMonster(vector<Monster*> monster)
{
	for (int i = 0; i < clearStack; i++)
	{
		if (i <= monster.size() - 2)
		{
			cout << i + 1 << "번 방 : " << monster[i]->getMonsterName() << "(HP : " << monster[i]->getMonsterHP() << ", 공격력 : " << monster[i]->getMonsterPower() << ")";
			if (i < clearStack - 1)
				cout << " -> 클리어!";
			cout << "\n";
		}
	}
	if (clearStack == 4)
	{
		cout << "\n★ 보스방 개방!\n";
		cout << 4 << "번 방 : ";
		cout << "보스 " << monster[3]->getMonsterName() << " 등장!" << " (HP : " << monster[3]->getMonsterHP() << ", 공격력 : " << monster[3]->getMonsterPower() << ", 방어력 : " << monster[3]->getMonsterDefense() << ")\n";
	}
}

void CheckClear()
{
	clearStack++;
}

// 전투 로직 함수
void BattleStart(Player* player, Monster* monster, Inventory <Item>& inventory, bool &isGameStart, int roomNumber)
{
	// monster->setMonsterHP(30);

	cout << "\n[ 전투 시작! ] " << player->getPlayerName() << "(" << player->getPlayerJob() << ") vs "
		<< monster->getMonsterName() << "\n";

	while (player->getPlayerHP() > 0 && monster->getMonsterHP() > 0)
	{
		// 플레이어 턴
		//cout << "\n--- 플레이어 턴 ---\n";
		// 공격 출력
		player->playerTurn(player, monster, inventory);
		/*
		// cout << monster->getMonsterName() << "에게 " << player->attackDamage(player->getPlayerPower(), monster) << " 데미지!\n";
		//cout << monster->getMonsterName() << " HP : " << monster->getMonsterHP() << " -> ";
		// 데미지 계산
		//int afterMonsterHP = monster->getMonsterHP() - player->attackDamage(player->getPlayerPower(), monster);
		//monster->setMonsterHP(afterMonsterHP);
		//cout << player->attackDamage(player->getPlayerPower(), monster) << "\n";
		// 공격받은 후 HP 출력
		//cout << monster->getMonsterHP();
		*/
		if (monster->getMonsterHP() <= 0)
		{
			if (roomNumber == clearStack)
			{
				CheckClear();
			}
			if (roomNumber == 4)
			{
				cout << "\n★ " << monster->getMonsterName() << "을 처치했습니다! ★\n";
				cout << "★ 게임 클리어! ★\n";
				isGameStart = false;
			}
			break;
		}
		/*
		if (monster->getMonsterHP() <= 0)
		{
			cout << "(사망)\n\n";
			cout << "★ 전투 승리!\n";
			if (inventoryStack == 10)
			{
				addExp(player, monster);
				cout << "  -> " << monster->getDropItemName() << " 획득 불가!\n";
				player->addItem(inventory, monster);
			}
			else
			{
				addExp(player, monster);
				cout << "  -> " << monster->getDropItemName() << " 획득!\n";
				player->addItem(inventory, monster);
			}
			break;
		}
		*/

		// 적 턴
		cout << "\n--- " << monster->getMonsterName() << " 턴 ---\n";
		monster->attack(player);
		cout << player->getPlayerName() << "에게 " << monster->attackDamage(player) << " 데미지!\n";
		cout << player->getPlayerName() << " HP : " << player->getPlayerHP() << " -> ";
		// 데미지 계산
		player->setPlayerHP(player->getPlayerHP() - monster->attackDamage(player));
		// 공격받은 후 HP 출력
		cout << player->getPlayerHP();
		if (player->getPlayerHP() <= 0)
		{
			cout << "(사망)\n\n";
			cout << "☠️ 전투 패배! ☠️\n";
			cout << "☠️ 게임 오버! ☠️\n";
			isGameStart = false;
			break;
		}
	}
}

void EnterDungeon(Player* player, Inventory <Item>& inventory , vector<Monster*> monsters, bool& isGameStart)
{
	int dungeonChoice = -1;
	while (dungeonChoice != 0 && dungeonChoice <= clearStack && isGameStart)
	{
			cout << "\n=== 던전 입장 ===\n";
			cout << "\n[ 던전 1층 ]\n";
			ShowMonster(monsters);
			cout << "0. 돌아가기\n";
			cout << "선택 : ";
			cin >> dungeonChoice;

			if (cin.fail())
			{
				cin.clear();
				cin.ignore(10000, '\n');
				dungeonChoice = -1;
			}

			Monster* targetMonster = nullptr;
			int monsterHP = 0;

			// 플레이어의 선택에 따라 생성하는 몬스터 객체(new)만 다르게 해줍니다.
			if (dungeonChoice == 1)
			{
				targetMonster = monsters[0];
				monsterHP = targetMonster->getMonsterHP();
			}
			else if (dungeonChoice == 2)
			{
				targetMonster = monsters[1];
				monsterHP = targetMonster->getMonsterHP();
			}
			else if (dungeonChoice == 3)
			{
				targetMonster = monsters[2];
				monsterHP = targetMonster->getMonsterHP();
			}
			else if (dungeonChoice == 4)
			{
				targetMonster = monsters[3];
				monsterHP = targetMonster->getMonsterHP();
			}
			else if (dungeonChoice == 0)
			{
				cout << "메인 메뉴로 돌아갑니다.\n";
				break;
			}
			else
			{
				cout << "잘못 선택했습니다. 다시 선택해주세요.\n";
				continue;
			}
			// 선택된 몬스터와 전투
			BattleStart(player, targetMonster, inventory, isGameStart, dungeonChoice);
			targetMonster->setMonsterHP(monsterHP);
			//delete targetMonster;
	}
}

void AddMonster(vector<Monster*>& monsters, Monster* monster)
{
	monsters.push_back(monster);
}

// 메인 메뉴 출력
void printMainMenu(Player* player, Inventory <Item>& inventory, vector<Monster*> monsters, bool& isGameStart, int& choice, AlchemyWorkshop* workshop)
{
	while (isGameStart)
	{
		cout << "\n=== 메인 메뉴 ===\n";
		cout << "1. 던전 입장\n";
		cout << "2. 인벤토리 확인\n";
		cout << "3. 포션 제작소\n";
		cout << "4. 현재 캐릭터 정보\n";
		cout << "0. 게임 종료\n";
		cout << "선택 : ";
		cin >> choice;

		if (cin.fail())
		{
			cin.clear();
			cin.ignore(10000, '\n');
			choice = -1;
		}

		switch (choice)
		{
		case 1:
		{
			/*
			int dungeonChoice = -1;
			while (dungeonChoice != 0)
			{
				cout << "\n=== 던전 입장 ===\n";
				cout << "1. 슬라임\n";
				cout << "2. 골렘\n";
				cout << "0. 돌아가기\n";
				cout << "선택 : ";
				cin >> dungeonChoice;

				if (cin.fail())
				{
					cin.clear();
					cin.ignore(10000, '\n');
					dungeonChoice = -1;
				}

				Monster* targetMonster = nullptr;

				// 플레이어의 선택에 따라 생성하는 몬스터 객체(new)만 다르게 해줍니다.
				if (dungeonChoice == 1)
					targetMonster = new Slime();
				else if (dungeonChoice == 2)
					targetMonster = new Golem();
				else if (dungeonChoice == 0)
				{
					cout << "메인 메뉴로 돌아갑니다.\n";
					break;
				}
				else
				{
					cout << "잘못 선택했습니다. 다시 선택해주세요.\n";
					continue;
				}
				// 선택된 몬스터와 전투
				BattleStart(player, targetMonster, inventory);
				delete targetMonster;
			}
			*/
			EnterDungeon(player, inventory, monsters, isGameStart);
			break;
		}
		case 2:
			// cout << "[ 인벤토리 (" << player->getPlayerInventoryStack() << "/" << 10 << ") ]\n";
			cout << "[ 인벤토리 (" << inventory.GetSize() << "/" << inventory.GetCapacity() << ") ]\n";
			inventory.PrintAllItems();
			break;
		case 3:
			workshop->printPotionMenu(choice);
			break;
		case 4:
			player->printPlayerStatus();
			break;
		case 0:
			cout << "게임을 종료합니다.\n";
			isGameStart = false;
			break;
		default:
			cout << "번호를 잘못선택했습니다. 다시 선택해 주세요\n\n";
			break;
		}
	}
}

// 포션 세팅 함수
void setPotion(int count, int* p_HPPotion, int* p_MPPotion)
{
	cout << " * HP 포션 << " << count << "개, MP 포션 " << count << "개가 기본 지급되었습니다.\n\n";
	*p_HPPotion = count;
	*p_MPPotion = count;
}
/*
class Player
{
protected:
	string name;
	string job;
	int level = 1;
	int hp;
	int mp;
	int power;
	int defense;
public:
	Player(string name, int stat[])  
	{
		this->name = name;
		this->hp = stat[0];
		this->mp = stat[1];
		this->power = stat[2];
		this->defense = stat[3];
	};

	// getter
	string getPlayerName()
	{
		return name;
	}

	string getPlayerJob()
	{
		return job;
	}

	int getPlayerLevel()
	{
		return level;
	}

	int getPlayerHP()
	{
		return hp;
	}

	int getPlayerMP()
	{
		return mp;
	}

	int getPlayerPower()
	{
		return power;
	}

	int getPlayerDefense()
	{
		return defense;
	}

	// setter
	string setPlayerName()
	{
		getline(cin, name);
		return name;
	}

	string setPlayerJob(string job)
	{
		this->job = job;
		return job;
	}

	int setPlayerLevel(int level)
	{
		this->level = level;
		return level;
	}

	int setPlayerHP(int hp)
	{
		this->hp = hp;
		return hp;
	}

	int setPlayerMP(int mp)
	{
		this->mp = mp;
		return mp;
	}

	int setPlayerPower(int power)
	{
		this->power = power;
		return power;
	}

	int setPlayerDefense(int defense)
	{
		this->defense = defense;
		return defense;
	}

	void printPlayerStatus()
	{
		// 이름 출력
		cout << "\n------------------------------------\n";
		cout << "닉네임 : " << getPlayerName() << " | 직업 : " << getPlayerJob() << " | Lv." << getPlayerLevel() << "\n";
		// 능력치 출력
		cout << "HP : " << getPlayerHP() << " | MP : " << getPlayerMP() <<
			 " | 공격력 : " << getPlayerPower() << " | 방어력 : " << getPlayerDefense() << "\n";
		cout << "------------------------------------\n\n";
	}
	virtual void attack() = 0;
	virtual ~Player() {}
};

class Warrior : public Player
{
public:
	Warrior(string name, int stat[]) : Player(name ,stat)
	{
		setPlayerJob("전사");
		cout << " * 전사로 전직하였습니다. (HP +30)\n";
		setPlayerHP(getPlayerHP() + 30);
	}
	void attack()
	{
		cout << " * 검을 내려친다!\n";
	}
};

class Magician : public Player
{
public:
	Magician(string name, int stat[]) : Player(name, stat)
	{
		setPlayerJob("마법사");
		cout << " * 마법사로 전직하였습니다. (MP +30)\n";
		setPlayerMP(getPlayerMP() + 30);
	}
	void attack()
	{
		cout << " * 파이어볼을 발사한다!\n";
	}
};

class Thief : public Player
{
public:
	Thief(string name, int stat[]) : Player(name, stat)
	{
		setPlayerJob("도적");
		cout << " * 도적으로 전직하였습니다. (공격력 +20)\n";
		setPlayerPower(getPlayerPower() + 20);
	}
	void attack()
	{
		cout << " * 단검을 던진다!\n";
	}
};

class Archer : public Player
{
public:
	Archer(string name, int stat[]) : Player(name, stat)
	{
		setPlayerJob("궁수");
		cout << " * 궁수로 전직하였습니다. (Lv. +1)\n";
		setPlayerLevel(getPlayerLevel() + 1);
	}
	void attack()
	{
		cout << " * 활을 쏜다!\n";
	}
};

*/

int main(void)
{
	const int SIZE = 4;
	string name;
	int stat[SIZE] = { 0 };

	bool isGameStart = false;
	int HP;
	int MP;

	Player* player = nullptr;

	// 이름 입력
	cout << "===========================================\n";
	cout << "	[ 던전 탈출 텍스트 RPG ]\n";
	cout << "===========================================\n";
	cout << "용사의 이름을 입력해주세요 : ";
	getline(cin, name);

	// HP, MP 입력
	cout << "\nHP와 MP를 입력해주세요 : ";
	cin >> stat[0] >> stat[1];

	// HP, MP 유효성 검사
	checkInputHPMP(stat);

	// 공격력, 방어력 입력
	cout << "공격력과 방어력을 입력해주세요 : ";
	cin >> stat[2] >> stat[3];

	// 공격력, 방어력 유효성 검사
	checkInputAttackAmmo(stat);

	// 스탯 출력
	printStatus(name, stat);

	int choice = -1;
	
	// 포션 초기 세팅
	setPotion(5, &HP, &MP);

	// 스탯 관리 메뉴
	while (!isGameStart)
	{
		printMenu(name, stat, isGameStart, choice, HP, MP);
	}

	// 전직 선택
	cout << "< 전직 시스템 >\n";
	cout << name << "님, 직업을 선택해주세요!\n";
	cout << "1. 전사 | 2. 마법사 | 3. 도적 | 4. 궁수\n";
	cout << "선택 : ";
	cin >> choice;

	switch (choice)
	{
	case 1:
		player = new Warrior(name, stat);
		break;
	case 2:
		player = new Magician(name, stat);
		break;
	case 3:
		player = new Thief(name, stat);
		break;
	case 4:
		player = new Archer(name, stat);
		break;
	}

	//

	// 플레이어 정보 출력
	player->printPlayerStatus();

	// 플레이어 인벤토리 생성
	Inventory<Item> inventory;
	Item hpPotion;
	hpPotion.name = "HP 포션";
	hpPotion.price = 50;
	Item mpPotion;
	mpPotion.name = "MP 포션";
	mpPotion.price = 50;

	//player->addPotion(inventory, hpPotion);
	//player->addPotion(inventory, mpPotion);
	inventory.addItem(hpPotion);
	inventory.addItem(mpPotion);

	// 포션 레시피 생성
	vector<PotionRecipe> recipe;

	// 포션제작소 클래스 생성 
	AlchemyWorkshop* alchemy = new AlchemyWorkshop();

	/*
	cout << "\n[ 전투 시작! ] " << player->getPlayerName() << "(" << player->getPlayerJob() << ") vs "
		<< slime->getMonsterName() << "\n";

	while (player->getPlayerHP() > 0 && slime->getMonsterHP() > 0)
	{
		// 플레이어 턴
		cout << "\n--- 플레이어 턴 ---\n";
		player->attack(); // 공격 출력
		cout << slime->getMonsterName() << "에게 " << player->attackDamage(slime) << " 데미지!\n";
		cout << slime->getMonsterName() << " HP : " << slime->getMonsterHP() << " -> ";
		// 데미지 계산
		int afterMonsterHP = slime->getMonsterHP() - player->attackDamage(slime);
		slime->setMonsterHP(afterMonsterHP);
		// 공격받은 후 HP 출력
		cout	<< slime->getMonsterHP();

		if (slime->getMonsterHP() <= 0) 
		{
			cout << "(사망)\n\n";
			cout << "★ 전투 승리!\n";
			cout << "  -> " << slime->getDropItemName() << " 획득!\n";
			addItem(inventory, slime);
			delete slime;
			break;
		}

		// 적 턴
		cout << "\n--- " << slime->getMonsterName() << " 턴 ---\n";
		slime->attack(player);
		cout << player->getPlayerName() << "에게 " << slime->attackDamage(player) << " 데미지!\n";
		cout << player->getPlayerName() << " HP : " << player->getPlayerHP() << " -> ";
		// 데미지 계산
		player->setPlayerHP(player->getPlayerHP() - slime->attackDamage(player));
		// 공격받은 후 HP 출력
		cout << player->getPlayerHP();
		if (player->getPlayerHP() <= 0)
		{
			cout << "(사망)\n\n";
			cout << "☠️ 전투 패배!\n";
			break;
		}
	}

	*/
	
	// BattleStart(player, slime, inventory);

	// 메인 메뉴
	
	vector<Monster*> monsters;
	monsters.push_back(new Slime());
	monsters.push_back(new Golem());
	monsters.push_back(new Orc());
	monsters.push_back(new Dragon());

	printMainMenu(player, inventory, monsters, isGameStart, choice, alchemy);
	

	delete player;
	return 0;
}