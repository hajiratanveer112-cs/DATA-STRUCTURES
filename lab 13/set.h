#pragma once
#include<iostream>
template<typename T>
class set
{
private:
	template<typename T>
	struct node
	{
		T val;
		node<T>*left, *right, *parent;
		bool is_head;
		node(node<T>* l = nullptr, node<T>* r = nullptr, node<T>* p = nullptr)
		{
			left = l;
			right = r;
			parent = p;
		}
	};
	
	node<T>* head;
	int n;
	
public:
	class iterator
	{
	private:
		node<T>* ptr;
		friend class set;
	public:
		T& operator*()
		{
			return this->ptr->val;
		}
		bool operator==(const iterator& other)const
		{
			return this->ptr == other.ptr;
		}
		bool operator!=(const iterator& other)const
		{
			return this->ptr != other.ptr;
		}
		iterator& operator++()
		{
			if (!ptr->right->is_head)
			{
				ptr = ptr->right;
				while (!ptr->left->is_head)
				{
					ptr = ptr->left;
					return*this;
				}
			}
			else
			{
				if (ptr == ptr->parent->left)
				{
					ptr = ptr->parent;
					return*this;
				}
				else
				{
					while (ptr->parent->right == ptr && !ptr->parent->is_head)
					{
						ptr = ptr->parent;
					}
					ptr = ptr->parent;
				}
			}
			return*this;
		}
	};
	class reverse_iterator
	{
	private:
		node<T>* ptr;
		friend class set;
	public:
		T& operator*()
		{
			return this->ptr->val;
		}

	};
	set()
	{
		head = new node<T>;
		head->left = head;
		head->right = head;
		head->parent = head;
		is_head = true;
		n = 0;
	}
	void Insert(const T& val)
	{
		node<T>* temp;
		temp = new node<T>;
		temp->val = val;
		temp->left = head;
		temp->right = head;
		if (head->parent == head)
		{
			head->parent = temp;
			temp->parent = head;
			head->left = temp;
			head->right = temp;
			++n;
		}
		else
		{
			node<T>* ptr;
			ptr = head->parent;
			/*if(val==ptr->val)
			{
			delete temp;
			--n;
			return temp;
			}
			*/
			while (true)
			{
				if (temp->val > ptr->val)
				{
					if (ptr->right == head)
					{
						ptr->right = temp;
						temp->parent = ptr;
						if (head->right->val < temp->val)
						{
							head->right = temp;
						}
						++n;
						return;
					}
					else
					{
						ptr = ptr->right;
					}
				}
				else
				{
					if (ptr->left == head)
					{
						ptr->left = temp;
						temp->parent = ptr;
						if (head->left->val > temp->val)
						{
							head->left = temp;
						}
						++n;
						return;
					}
					else
					{
						ptr = ptr->left;
					}
				}
			}
		}
	}
	iterator Find(const T& val)
	{
		node<T>* ptr;
		ptr = head->parent;
		iterator it;
		while (ptr != head)
		{
			if (val == ptr->val)
			{
				it.ptr = ptr;
				return it;
			}
			else if (val < ptr->val)
			{
				ptr = ptr->left;
			}
			else
			{
				ptr = ptr->right;
			}
		}
		it.ptr = head;
		return it;
	}
	
	iterator begin()
	{
		iterator it;
		it.ptr = head->left;
		return it;
	}
	iterator end()
	{
		iterator it;
		it.ptr = head;
		return it;
	}
	iterator successor(iterator pos)
	{
		return ++pos;
	}
	reverse_iterator rbegin()
	{
		reverse_iterator it;
		it.ptr = head->right;
		return it;
	}
	reverse_iterator rend()
	{
		reverse_iterator it;
		it.ptr = head;
		return it;
	}
	int size()const
	{
		return n;
	}
	bool empty()const
	{
		if (this->n == 0)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	bool Contains(const T& val)
	{
		node<T>* ptr;
		ptr = head->parent;
		while (ptr != head)
		{
			if (val == ptr->val)
			{
				return true;
			}
			else if (val < ptr->val)
			{
				ptr = ptr->left;
			}
			else
			{
				ptr = ptr->right;
			}
		}
		return false;
	}
	iterator erase(iterator pos)
	{
		node < T>*temp;
		temp = pos.ptr;
		if (temp->left == head && temp->right == head)
		{
			if (temp->parent->left == temp)
			{
				temp->parent->left = head;
			}
			else
			{
				temp->parent->right = head;
			}
			delete temp;
			--n;
			return successor(pos);
			
		}
		else if(temp->parent==head)
		{
			if (temp->right != successor(pos))
			{
				auto it = successor(pos);
				it.ptr->parent = head;
				head->parent = it.ptr;
				it.ptr->right = temp->right;
				it.ptr->left = temp->left;
				it.ptr->parent->left = head;
				delete temp;
				--n;
				return it;
			}
			else
			{
				it = successor(pos);
				head->parent = it.ptr;
				it.ptr->parent = head;
				it.ptr->right = temp->right;
				it.ptr->left = temp->left;
				it.ptr->right->left = head;
				delete temp;
				--n;
				return it;
			}
		}
		else if (temp->left != head && temp->right != head)
		{
			it = successor(pos);
			it.ptr->parent->left = it.ptr->right;
			temp->parent->left = it.ptr;
			temp->left->parent = it.ptr;
			temp->right->parent = it.ptr;
			it.ptr->right = temp->right;
			it.ptr->left = temp->left;
			it.ptr->parent = temp->parent;
			delete temp;
			--n;
			return it;
		}
	}
};