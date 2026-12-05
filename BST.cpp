#pragma once
#include"LinkedList.cpp"
#include<iostream>
using namespace std;
//BST is sorted by salaries.
class NodeforBST {
public:
	int salaries;
	int id;
	NodeforBST* lchild;
	NodeforBST* rchild;
	NodeforBST()
	{

	}
	NodeforBST(int salaries, int id)
	{
		this->salaries = salaries;
		this->id = id;
		lchild = rchild = nullptr;
	}
};
class BST {
private:
	void destroyer(NodeforBST* p)
	{
		if (p == nullptr)
			return;
		destroyer(p->lchild);
		destroyer(p->rchild);
		delete p;
	}
	NodeforBST* Inorderpredecessor(NodeforBST* p)
	{
		if (p == nullptr)
			return nullptr;
		while (p->rchild != nullptr)
			p = p->rchild;
		return p;
	}
	void InorderTraversal(NodeforBST* p, int start, int end, LinkedList<int>& pll)
	{
		if (p == nullptr)
			return;
		if (p->salaries >= start)
			InorderTraversal(p->lchild, start, end, pll);
		if (p->salaries >= start && p->salaries <= end)
			pll.insert(p->id);
		if (p->salaries < end)
			InorderTraversal(p->rchild, start, end, pll);
	}
public:
	NodeforBST* root;
	BST()
	{
		root = nullptr;
	}
	NodeforBST* insertinBST(NodeforBST* p, int salries, int id)
	{
		NodeforBST* t = new NodeforBST(salries, id);
		if (p == nullptr)
			return t;
		while (true)
		{
			if (salries > p->salaries)
			{
				if (p->rchild != nullptr)
					p = p->rchild;
				else
				{
					p->rchild = t;
					return root;
				}
			}
			else
			{
				if (p->lchild != nullptr)
					p = p->lchild;
				else
				{
					p->lchild = t;
					return root;
				}
			}
		}
	}
	NodeforBST* deleteinBST(NodeforBST* p, int key, int id)
	{
		if (p == nullptr)
			return nullptr;
		if (key < p->salaries)
			p->lchild = deleteinBST(p->lchild, key, id);
		else if (key > p->salaries)
			p->rchild = deleteinBST(p->rchild, key, id);
		else
		{
			if (p->id == id)
			{
				if (p->lchild == nullptr && p->rchild == nullptr)
				{
					if (root == p)
						root = nullptr;
					delete p;
					return nullptr;
				}
				else if (p->lchild == nullptr || p->rchild == nullptr)
				{
					NodeforBST* child = p->lchild ? p->lchild : p->rchild;
					if (root == p)
						root = child;
					delete p;
					return child;
				}
				else
				{
					NodeforBST* q = Inorderpredecessor(p->lchild);
					p->salaries = q->salaries;
					p->id = q->id;
					p->lchild = deleteinBST(p->lchild, q->salaries, q->id);
				}
			}
			else
				p->lchild = deleteinBST(p->lchild, key, id);
		}
		return p;
	}
	LinkedList<int> RangeQuery(int start, int end)
	{
		LinkedList<int> p;
		NodeforBST* temp = root;
		InorderTraversal(temp,start,end,p);
		return p;
	}
	~BST()
	{
		destroyer(root);
		root = nullptr;
	}
};