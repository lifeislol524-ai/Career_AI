#pragma once
#include <stdexcept>
template <typename T>
class DynamicArray
{
	T* data;
	int size, capacity;

	void resize()
	{
		capacity *= 2;
		T* newData = new T[capacity];
		for (int i = 0; i < size; i++)
			newData[i] = data[i];      // uses T's operator=, so LinkedList deep-copies
		delete[] data;
		data = newData;
	}

public:
	DynamicArray(int cap = 10) : size(0), capacity(cap > 0 ? cap : 10)
	{
		data = new T[capacity];
	}

	DynamicArray(const DynamicArray& other) : size(other.size), capacity(other.capacity)
	{
		data = new T[capacity];
		for (int i = 0; i < size; i++)
			data[i] = other.data[i];
	}

	DynamicArray& operator=(const DynamicArray& other)
	{
		if (this == &other)
			return *this;
		T* newData = new T[other.capacity];
		for (int i = 0; i < other.size; i++)
			newData[i] = other.data[i];
		delete[] data;
		data = newData;
		size = other.size;
		capacity = other.capacity;
		return *this;
	}

	void pushBack(const T& item)
	{
		if (size == capacity)
			resize();
		data[size++] = item;
	}

	T& get(int index)
	{
		if (index < 0 || index >= size)
			throw std::out_of_range("DynamicArray::get index out of range");
		return data[index];
	}

	int getSize() const { return size; }
	bool isEmpty() const { return size == 0; }

	~DynamicArray() { delete[] data; }
};