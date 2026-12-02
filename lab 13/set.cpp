#include"set.h"
int main()
{
	set<int>s1;
	set<int>::iterator it;
	s1.Insert(9);
	s1.Insert(2);
	s1.Insert(4);
	it = s1.begin();
	std::cout << *it<<'\n';
	std::cout << s1.Contains(4);
}