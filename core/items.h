#include <iostream>


enum class itemType{

	weapon,
	armour,
	food

};

struct Item{

	int id;
	std::string name;
	bool isStack;

	itemType type;

	int quantity;

	int attack;
	int defence;
	int heal;

	string const &path;
	
};
