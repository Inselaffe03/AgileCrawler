#ifndef SLOT_H
#define SLOT_H

class exampleItem {//Just for testing, remove when real items are implemented
public:
    int id{0}; //ID of the item
    int maxStackSize{64}; //Max stack size of the item
};



class Slot {
public:
    void setItem(const exampleItem &item); //Set the item in the slot
    void setAmount(int amount); //Set the amount of the item in the slot
    exampleItem getItem() const; //Get the item in the slot
    int getAmount() const; //Get the amount of the item in the slot
private:
    exampleItem item; //Item currently in the slot
    int amount {0}; //Amount of the item if stackable. 0 = Slot is empty.
};

#endif
