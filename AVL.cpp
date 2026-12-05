#pragma once
#include<iostream>
using namespace std;
//AVL is sorted by ids.
class Nodefromavl {
public:
	Nodefromavl* lchild;
	Nodefromavl* rchild;
	int id;
	int height;
	int index;
	Nodefromavl()
	{

	}
	Nodefromavl(int id)
	{
		this->id = id;
		lchild = rchild = nullptr;
		index = -1;
		height = 0;
	}
};
class AVL {
private:
	int balancefactor(Nodefromavl* p)
	{
		int hr = 0, hl = 0;
		hl = (p && p->lchild) ? p->lchild->height : 0;
		hr = (p && p->rchild) ? p->rchild->height : 0;
		return hl - hr;
	}
	int getnodeheight(Nodefromavl* p)
	{
		if (p == nullptr)
			return 0;
		int hr = 0, hl = 0;
		hl = (p && p->lchild) ? p->lchild->height : 0;
		hr = (p && p->rchild) ? p->rchild->height : 0;
		return hl > hr ? hl + 1 : hr + 1;
	}
	Nodefromavl* LeftRotation(Nodefromavl* p)
	{
		Nodefromavl* pl = p->lchild;
		Nodefromavl* plr = pl->rchild;
		pl->rchild = p;
		p->lchild = plr;
		p->height = getnodeheight(p);
		pl->height = getnodeheight(pl);
		if (root == p)
			root = pl;
		return pl;
	}
	Nodefromavl* RightRotation(Nodefromavl* p)
	{
		Nodefromavl* pr = p->rchild;
		Nodefromavl* prl = pr->lchild;
		pr->lchild = p;
		p->rchild = prl;
		p->height = getnodeheight(p);
		pr->height = getnodeheight(pr);
		if (root == p)
			root = pr;
		return pr;
	}
	Nodefromavl* LeftRightRotation(Nodefromavl* p)
	{
		p->lchild = RightRotation(p->lchild);
		return LeftRotation(p);
	}
	Nodefromavl* RightLeftRotation(Nodefromavl* p)
	{
		p->rchild = LeftRotation(p->rchild);
		return RightRotation(p);
	}
	Nodefromavl* Inorderpredecessor(Nodefromavl* p)
	{
		if (p == nullptr)
			return nullptr;
		while (p->rchild)
			p = p->rchild;
		return p;
	}
	Nodefromavl* InorderSuccessor(Nodefromavl* p)
	{
		if (p == nullptr)
			return nullptr;
		while (p->lchild)
			p = p->lchild;
		return p;
	}
	void AVLdestructorhelper(Nodefromavl* p)
	{
		if (p == nullptr)
			return;
		AVLdestructorhelper(p->lchild);
		AVLdestructorhelper(p->rchild);
		delete p;
	}
public:
	Nodefromavl* root;
	AVL()
	{
		root = nullptr;
	}
	Nodefromavl* insertinAVL(Nodefromavl* p, int key, int index)
	{
		if (p == nullptr)
		{
			Nodefromavl* t = new Nodefromavl(key);
			t->height = 1;
			t->index = index;
			return t;
		}
		if (key < p->id)
			p->lchild = insertinAVL(p->lchild, key, index);
		else
			p->rchild = insertinAVL(p->rchild, key, index);
		p->height = getnodeheight(p);
		if (balancefactor(p) == 2 && balancefactor(p->lchild) == 1)
			return LeftRotation(p);
		else if (balancefactor(p) == 2 && balancefactor(p->lchild) == -1)
			return LeftRightRotation(p);
		else if (balancefactor(p) == -2 && balancefactor(p->rchild) == -1)
			return RightRotation(p);
		else if (balancefactor(p) == -2 && balancefactor(p->rchild) == 1)
			return RightLeftRotation(p);
		return p;
	}
	void InorderTraversal(Nodefromavl* p)
	{
		if (p == nullptr)
			return;
		InorderTraversal(p->lchild);
		cout << p->id << " ";
		InorderTraversal(p->rchild);
	}
	Nodefromavl* deletenodefromAVL(Nodefromavl* p, int key)
	{
		if (p == nullptr)
			return nullptr;
		if (key < p->id)
			p->lchild = deletenodefromAVL(p->lchild, key);
		else if (key > p->id)
			p->rchild = deletenodefromAVL(p->rchild, key);
		else
		{
			if (p->lchild == nullptr && p->rchild == nullptr)
			{
				if (p == root)
					root = nullptr;
				delete p;
				return nullptr;
			}
			Nodefromavl* q;
			if (getnodeheight(p->lchild) > getnodeheight(p->rchild))
			{
				q = Inorderpredecessor(p->lchild);
				p->id = q->id;
				p->index = q->index;
				p->lchild = deletenodefromAVL(p->lchild, q->id);
			}
			else
			{
				q = InorderSuccessor(p->rchild);
				p->id = q->id;
				p->index = q->index;
				p->rchild = deletenodefromAVL(p->rchild, q->id);
			}
		}
		p->height = getnodeheight(p);
		if (balancefactor(p) == 2 && balancefactor(p->lchild) == 1)
			return LeftRotation(p);
		else if (balancefactor(p) == 2 && balancefactor(p->lchild) == -1)
			return LeftRightRotation(p);
		else if (balancefactor(p) == -2 && balancefactor(p->rchild) == -1)
			return RightRotation(p);
		else if (balancefactor(p) == -2 && balancefactor(p->rchild) == 1)
			return RightLeftRotation(p);
		else if (balancefactor(p) == 2 && balancefactor(p->lchild) == 0)
			return LeftRotation(p);
		else if (balancefactor(p) == -2 && balancefactor(p->rchild) == 0)
			return RightRotation(p);
		return p;
	}
	int SearchIDS(int id)
	{
		Nodefromavl* temp = root;
		while (temp != nullptr)
		{
			if (temp->id == id)
				return temp->index;
			else if (id < temp->id)
				temp = temp->lchild;
			else
				temp = temp->rchild;
		}
		return -1;
	}
	~AVL()
	{
		AVLdestructorhelper(root);
		root = nullptr;
	}
};