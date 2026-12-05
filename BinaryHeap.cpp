#pragma once
#include<iostream>
using namespace std;
//Pass by reference only because maxheap has no copy constructor
class Heapitem {
public:
	int id;
	int score;
	Heapitem()
	{

	}
	Heapitem(int id, int score)
	{
		this->id = id;
		this->score = score;
	}
};
class Maxheap {
private:
	int capacity;
	Heapitem* A;
	int n;
	void shiftdown(int i)
	{
		while (true)
		{
			int left = 2 * i;
			int right = 2 * i + 1;
			int bigger = i;
			if (left <= n && A[left].score > A[bigger].score)
				bigger = left;
			else if (left <= n && A[left].score == A[bigger].score)
			{
				if (A[left].id > A[bigger].id)
					bigger = left;
			}
			if (right <= n && A[right].score > A[bigger].score)
				bigger = right;
			else if (right <= n && A[right].score == A[bigger].score)
			{
				if (A[right].id > A[bigger].id)
					bigger = right;
			}
			if (bigger == i)
				break;
			Heapitem temp = A[i];
			A[i] = A[bigger];
			A[bigger] = temp;
			i = bigger;
		}
	}
	void resize()
	{
		Heapitem* A1;
		if (n >= capacity)
		{
			if (capacity == 0)
				capacity = 1;
			capacity = capacity * 2;
			A1 = new Heapitem[capacity + 1];
			for (int i = 1; i <= n; i++)
			{
				A1[i] = A[i];
			}
			delete[] A;
			A = A1;
		}
	}
public:
	Maxheap(int capacity)
	{
		A = new Heapitem[capacity + 1];
		this->capacity = capacity;
		n = 0;
	}
	void insertinMaxheap(int id, int score)
	{
		resize();
		n++;
		A[n].id = id;
		A[n].score = score;
		int i = n;
		while (i > 1)
		{
			if (A[i].score > A[i / 2].score)
			{
				Heapitem temp = A[i];
				A[i] = A[i / 2];
				A[i / 2] = temp;
				i = i / 2;
			}
			else if (A[i].score == A[i / 2].score)
			{
				if (A[i].id > A[i / 2].id)
				{
					Heapitem temp = A[i];
					A[i] = A[i / 2];
					A[i / 2] = temp;
					i = i / 2;
				}
				else
					break;
			}
			else
				break;
		}
	}
	Heapitem deleteinMaxheap()
	{
		if (n != 0)
		{
			Heapitem value = A[1];
			A[1] = A[n];
			n--;
			shiftdown(1);
			return value;
		}
		return Heapitem(-1, -1);
	}
	bool isMaxheapempty()
	{
		if (n == 0)
			return true;
		return false;
	}
	int getMaxheapsize()
	{
		return n;
	}
	~Maxheap()
	{
		delete[] A;
		A = nullptr;
	}
};