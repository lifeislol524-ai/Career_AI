#pragma once
#include "LinkedList.cpp"
#include <iostream>
#include <string>
using namespace std;

// ---------------------------------------------------------------
// TEMPORARY stand-in for Soban's HashTable.
// Same public interface as the spec (insert / search / remove / display),
// but NO hashing: all entries sit in one plain chain, so every call is
// O(number of distinct skills). Good enough to build and test CareerSystem.
// When Soban's HashTable.cpp is ready, replace this file with his.
// No other code should need to change.
// ---------------------------------------------------------------

struct HashEntry {
	string skill;
	LinkedList<int> jobIDs;
	HashEntry* next;
	HashEntry(const string& s)
	{
		skill = s;
		next = nullptr;
	}
};

class HashTable {
private:
	HashEntry* head;
	int count;

	// lowercase + trim spaces, same rule as the spec
	string clean(const string& s)
	{
		int start = 0;
		int end = (int)s.length() - 1;
		while (start <= end && s[start] == ' ')
			start++;
		while (end >= start && s[end] == ' ')
			end--;
		string r = "";
		for (int i = start; i <= end; i++)
		{
			char c = s[i];
			if (c >= 'A' && c <= 'Z')
				c = c - 'A' + 'a';
			r += c;
		}
		return r;
	}

	HashEntry* findEntry(const string& key)
	{
		HashEntry* e = head;
		while (e != nullptr)
		{
			if (e->skill == key)
				return e;
			e = e->next;
		}
		return nullptr;
	}

public:
	HashTable()
	{
		head = nullptr;
		count = 0;
	}

	HashTable(const HashTable&) = delete;
	HashTable& operator=(const HashTable&) = delete;

	// adds jobID under skill; ignores a duplicate ID for the same skill
	void insert(const string& skill, int jobID)
	{
		string key = clean(skill);
		if (key == "")
			return;
		HashEntry* e = findEntry(key);
		if (e == nullptr)
		{
			e = new HashEntry(key);
			e->next = head;
			head = e;
			count++;
		}
		if (!e->jobIDs.contains(jobID))
			e->jobIDs.insert(jobID);
	}

	// nullptr if the skill is absent; the caller must NOT delete the pointer
	LinkedList<int>* search(const string& skill)
	{
		HashEntry* e = findEntry(clean(skill));
		if (e == nullptr)
			return nullptr;
		return &e->jobIDs;
	}

	// removes jobID from skill; removes the whole entry once its list is empty
	bool remove(const string& skill, int jobID)
	{
		string key = clean(skill);
		HashEntry* prev = nullptr;
		HashEntry* cur = head;
		while (cur != nullptr && cur->skill != key)
		{
			prev = cur;
			cur = cur->next;
		}
		if (cur == nullptr)
			return false;
		if (!cur->jobIDs.contains(jobID))
			return false;
		cur->jobIDs.remove(jobID);
		if (cur->jobIDs.isLinkedlistempty())
		{
			if (prev == nullptr)
				head = cur->next;
			else
				prev->next = cur->next;
			delete cur;
			count--;
		}
		return true;
	}

	void display()
	{
		HashEntry* e = head;
		while (e != nullptr)
		{
			cout << e->skill << ": ";
			e->jobIDs.display();
			cout << endl;
			e = e->next;
		}
	}

	~HashTable()
	{
		HashEntry* e = head;
		while (e != nullptr)
		{
			HashEntry* nxt = e->next;
			delete e;
			e = nxt;
		}
		head = nullptr;
		count = 0;
	}
};