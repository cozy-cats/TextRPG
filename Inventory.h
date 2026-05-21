#pragma once
#include <iostream>
#include <string>
#include <algorithm>
#include "Item.h"

using namespace std;

// 템플릿 선언
template <typename T>
class Inventory
{
private:
	T* pItems_;
	int capacity_; // 용량
	int size_; // 개수
public:
	// 기본 생성자
	// 기본 10칸으로 생성
	Inventory()
	{
		// 기본 인벤토리 10개
		capacity_ = 10;
		size_ = 0;
		// 동적 할당
		pItems_ = new T[capacity_];
	}

	// 복사 생성자
	Inventory(const Inventory& other)
	{
		capacity_ = other.capacity_;
		size_ = other.size_;

		pItems_ = new T[capacity_];

		for (int i = 0; i < size_; i++)
		{
			pItems_[i] = other.pItems_[i];
		}
	}

	// 소멸자
	~Inventory()
	{
		// 메모리 해제
		delete[] pItems_;
	}

	int GetCapacity()
	{
		return capacity_;
	}

	int GetSize()
	{
		return size_;
	}

	void SetSize(int size)
	{
		size_ = size;
	}

	void Resize(int newCapacity)
	{
		// 1. 새 인벤토리 동적 할당
		T* newItems = new T[newCapacity];

		// 2. 기존 아이템(pItems_)의 물건들을 복사
		for (int i = 0; i < size_; i++)
		{
			newItems[i] = pItems_[i];
		}

		// 3. 이전 인벤토리 메모리 해제.
		delete[] pItems_;

		// 4. 복사 생성자 이용
		pItems_ = newItems;
		capacity_ = newCapacity;
	}

	// index 번호를 주면 그 칸에 있는 물건(T)을 반환해주는 함수
	T GetItemAt(int index)
	{
		return pItems_[index];
	}

	void PrintAllItems()
	{
		int index = 0;
		for (index; index < size_; index++)
		{
			cout << index + 1 << ". ";
			pItems_[index].PrintInfo();
		}
	}

	void addItem(const T& item)
	{
		cout << "아이템 추가 시도 . . . (현재 " << GetSize() << "/" << GetCapacity() << ")\n";
		if (size_ == capacity_)
		{
			cout << "  -> 인벤토리가 부족합니다.\n";
			Resize(GetCapacity() * 2);
			cout << "  -> 인벤토리 자동 확장! (" << GetSize() << " -> " << GetCapacity() << ")\n";
			cout << "  -> 인벤토리에 저장되었습니다.\n";
			pItems_[size_++] = item;
		}
		else
		{
			// 아이템 정보 설정
			cout << "  -> 인벤토리에 저장되었습니다.\n";
			pItems_[size_++] = item;
		}
		SortItems();
	}

	void removeItem(int index)
	{
		for (int i = index; i < size_ - 1; i++)
		{
			pItems_[i] = pItems_[i + 1];
		}
		size_--;
	}

	void removeLasItem()
	{
		size_--;
	}

	/*
	void useItem(Player* player, int index)
	{
		string itemName = pItems_[index - 1].name;
		cout << itemName << "\n";
		if (itemName == "HP 포션")
		{
			int leftHP = player->getPlayerHP();
			setHP(min(player->getPlayerHP() + 50, getPlayerMaxHP()));
			cout << " * " << itemName << " 사용! HP 50 회복 (" << leftHP << " -> " << player->getPlayerHP() << ")\n";
			// 인벤토리에서 제거
			removeItem(index - 1);
			break;
		}
		else if (itemName == "MP 포션")
		{
			int leftMP = player->getPlayerMP();
			setHP(min(player->getPlayerMP() + 50, player->getPlayerMaxMP()));
			cout << " * " << itemName << " 사용! MP 50 회복 (" << leftMP << " -> " << player->getPlayerMP() << ")\n";
			// 인벤토리에서 제거
			removeItem(index - 1);
			break;
		}
		else
		{
			cout << "해당 아이템은 사용할 수 없습니다.\n";
			break;
		}
	}
	*/

	void SortItems()
	{
		sort(pItems_, pItems_ + size_, Item::compareByPrice);
		cout << "\n[ 가격순 정렬 후 인벤토리 ]\n";
		PrintAllItems();
	}
};