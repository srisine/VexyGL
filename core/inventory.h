#include "items.h"
#include <vector>

class Inventory{

	std::vector<Item> inv;

	int currSelected = 0;

	void AddItems(Item item, int count = 1){
	
		if (item.isStack){
			
			for (auto& i : inv){
				if (item.id == i.id){
					i.quantity += item.quantity;
					return;
				}
			}

		}
		
		if (inv.size() < 11){
			Item newItem = item;
			newItem.quantity = count;
			inv.push_back(newItem);
		}

	}

}
