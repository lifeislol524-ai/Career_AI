#pragma once
#include <iostream>
using namespace std;
template <typename T>
class NodeforLinkedlist
{
public:
	T data;
	NodeforLinkedlist<T>* next;
public:
	NodeforLinkedlist(T value) : data(value), next(nullptr) {}
};
template <typename T>
class LinkedList
{
public:
	int size;
	NodeforLinkedlist<T>* head, * tail;
	// Default constructor
	LinkedList() : head(nullptr), tail(nullptr), size(0) {}
	// Copy constructor
	LinkedList(const LinkedList& other) : head(nullptr), tail(nullptr), size(0)
	{
		NodeforLinkedlist<T>* otherCurrent = other.head;
		while (otherCurrent != nullptr)
		{
			insertBack(otherCurrent->data);
			otherCurrent = otherCurrent->next;
		}
	}
	// Copy assignment
	LinkedList& operator=(const LinkedList& other)
	{
		if (this == &other)
			return *this;
		clear();
		NodeforLinkedlist<T>* otherCurrent = other.head;
		while (otherCurrent != nullptr)
		{
			insertBack(otherCurrent->data);
			otherCurrent = otherCurrent->next;
		}
		return *this;
	}

	NodeforLinkedlist<T>* getHead() const { return head; }
	NodeforLinkedlist<T>* getTail() const { return tail; }
	int getSize() const { return size; }

	void insertBack(T value)
	{
		NodeforLinkedlist<T>* newNode = new NodeforLinkedlist<T>(value);
		if (head == nullptr)
		{
			head = tail = newNode;
		}
		else
		{
			tail->next = newNode;
			tail = newNode;
		}
		size++;
	}

	void insertFront(T value)
	{
		NodeforLinkedlist<T>* newNode = new NodeforLinkedlist<T>(value);
		if (head == nullptr)
		{
			head = tail = newNode;
		}
		else
		{
			newNode->next = head;
			head = newNode;
		}
		size++;
	}

	// Inserts value so it ends up at index 'location'.
	// A location past the end appends to the back.
	bool insertAt(T value, int location)
	{
		if (location < 0)
		{
			cout << "Invalid location." << endl;
			return false;
		}
		if (location == 0)
		{
			insertFront(value);
			return true;
		}
		if (location >= size)
		{
			insertBack(value);
			return true;
		}
		NodeforLinkedlist<T>* current = head;
		for (int i = 0; i < location - 1; i++)
			current = current->next;
		NodeforLinkedlist<T>* newNode = new NodeforLinkedlist<T>(value);
		newNode->next = current->next;
		current->next = newNode;
		size++;
		return true;
	}

	// Inserts at the back of the list
	void insert(T value)
	{
		insertBack(value);
	}

	// Removes the first node holding 'value'. Returns true if one was removed.
	bool remove(T value)
	{
		NodeforLinkedlist<T>* prev = nullptr;
		NodeforLinkedlist<T>* current = head;
		while (current != nullptr)
		{
			if (current->data == value)
			{
				if (prev == nullptr)
					head = current->next;
				else
					prev->next = current->next;
				if (current == tail)
					tail = prev;
				delete current;
				size--;
				return true;
			}
			prev = current;
			current = current->next;
		}
		return false;
	}

	void display() const
	{
		if (!head)
		{
			cout << "The linked list is empty." << endl;
			return;
		}
		NodeforLinkedlist<T>* current = head;
		while (current != nullptr)
		{
			cout << current->data << " ";
			current = current->next;
		}
		cout << endl;
	}

	void deleteFront()
	{
		if (head == nullptr)
		{
			cout << "The linked list is empty." << endl;
			return;
		}
		NodeforLinkedlist<T>* temp = head;
		head = head->next;
		if (head == nullptr)
			tail = nullptr;
		delete temp;
		size--;
	}

	void deleteBack()
	{
		if (head == nullptr)
		{
			cout << "The linked list is empty." << endl;
			return;
		}
		if (head->next == nullptr)
		{
			delete head;
			head = tail = nullptr;
			size = 0;
			return;
		}
		NodeforLinkedlist<T>* current = head;
		while (current->next->next != nullptr)
			current = current->next;
		delete current->next;
		current->next = nullptr;
		tail = current;
		size--;
	}

	void deleteAtLocation(int location)
	{
		if (head == nullptr)
		{
			cout << "The linked list is empty." << endl;
			return;
		}
		if (location < 0 || location >= size)
		{
			cout << "Invalid location." << endl;
			return;
		}
		if (location == 0)
		{
			deleteFront();
			return;
		}
		NodeforLinkedlist<T>* current = head;
		for (int i = 0; i < location - 1; i++)
			current = current->next;
		NodeforLinkedlist<T>* temp = current->next;
		current->next = temp->next;
		if (temp == tail)
			tail = current;
		delete temp;
		size--;
	}

	bool contains(T value) const
	{
		NodeforLinkedlist<T>* current = head;
		while (current != nullptr)
		{
			if (current->data == value)
				return true;
			current = current->next;
		}
		return false;
	}

	int indexOf(T value) const
	{
		NodeforLinkedlist<T>* current = head;
		int index = 0;
		while (current != nullptr)
		{
			if (current->data == value)
			{
				return index;
			}
			current = current->next;
			index++;
		}
		return -1;
	}

	// Prints every value of this list that also appears in 'other'
	int CountCommon(const LinkedList<T>& other) const
	{
		int count = 0;
		NodeforLinkedlist<T>* current = head;
		while (current != nullptr)
		{
			if (other.contains(current->data))
			{
				count++;
			}
			current = current->next;
		}
		return count;
	}

	bool isLinkedlistempty() const
	{
		if (!head)
			return true;
		return false;
	}

	void clear()
	{
		while (head)
		{
			NodeforLinkedlist<T>* temp = head;
			head = head->next;
			delete temp;
		}
		tail = nullptr;
		size = 0;
	}

	~LinkedList()
	{
		clear();
	}
};