#include <iostream>
#include <string>
#include <fstream>
#include <cstring>

using namespace std;
struct Item
{
char name[30];
char type[20];
int quantity;
Item *next;
};

Item *head = nullptr;

char categories[5][20]= {"Weapon","Potion","Armor","Shield","Food"};

struct Stack
{
Item *items[50];
int top;
}
undoStack;

void initStack()
{
undoStack.top = -1;
}

void push(Item *it)
{
if(undoStack.top<49)
{
undoStack.items[++undoStack.top]= it;
}
}

Item* pop()
{
if(undoStack.top>=0)
{
return undoStack.items[undoStack.top--];
}
else
{
return nullptr;
}
}

void showCategories()
{
cout<<"\nAvailable Categories:\n";
for(int i=0;i<5;i++)
{
cout<<i+1<<". "<<categories[i]<<endl;
}
}

void addItem()
{
Item *newItem= new Item;
cout<<"\nEnter item name: ";
cin>>newItem->name;

showCategories();
int ch;
cout<<"Select category number: ";
cin>>ch;

if(ch<1 || ch>5)
{
cout<<"Invalid category!";
delete newItem;
return;
}

strcpy(newItem->type, categories[ch-1]);
cout<<"Enter quantity: ";
cin>>newItem->quantity;

newItem->next= nullptr;

if(head==nullptr)
{
head = newItem;
}
else
{
Item *temp = head;
while(temp->next !=nullptr)
temp=temp->next;
temp->next = newItem;
}

push(newItem);
cout<<"\nItem added successfully!";
}

void displayItems()
{
if(head==nullptr)
{
cout<<"\nInventory is empty!";
return;
}

cout<<"\n--- Game Inventory ---\n";
Item *temp = head;
while(temp!=nullptr)
{
cout<<"Name: "<<temp->name
    <<"\tType: "<<temp->type
    <<"\tQuantity: "<<temp->quantity<<endl;
temp=temp->next;
}
}

void searchItem()
{
if(head==nullptr)
{
cout<<"\nInventory is empty!";
return ;
}

char searchName[30];
cout<<"enter the item name to search: ";
cin>>searchName;

Item *temp= head;
int found = 0;
while(temp!=nullptr)
{
if(strcmpi(temp->name,searchName)== 0)
{
cout<<"Item Found!\n";
cout<<"Name: "<<temp->name
    <<"\tType: "<<temp->type
    <<"\tQuantity: "<<temp->quantity<<endl;
found=1;
break;
}
temp = temp->next;
}

if(!found)
{
cout<<"Item not found!";
}
}

void deleteItem()
{
if(head==nullptr)
{
cout<<"\nInventory is empty!";
return ;
}

char delName[30];
cout<<"enter item name to delete: ";
cin>>delName;

Item *temp=head;
Item *prev=nullptr;

while(temp !=nullptr && strcmpi(temp->name, delName)!=0)
{
prev= temp;
temp= temp->next;
}

if(temp==nullptr)
{
cout<<"Item not found!";
return ;
}

if(prev==nullptr)
{
head=head->next;
}
else
{
prev->next= temp->next;
}

delete temp;
cout<<"Item deleted successfully!";
}

void undoLastAddition()
{
Item *last= pop();
if(last==nullptr)
{
cout<<"No recent addition to undo!";
return ;
}

Item *temp= head, *prev= nullptr;
while(temp!=nullptr && temp!=last)
{
prev= temp;
temp=temp->next;
}

if(temp==nullptr)
{
cout<<"Item already removed!";
}
else
{
if(prev==nullptr)
head= head->next;
else
prev->next= temp->next;
delete temp;
cout<<"Last added item undone successfully!";
}
}

void saveToFile()
{
ofstream fout("inventory.txt");
Item *temp= head;
while(temp!=nullptr)
{
fout<<temp->name<<" "<<temp->type<<" "<<temp->quantity<<"\n";
temp = temp->next;
}
fout.close();
cout<<"Data saved to file!";
}

void loadFromFile()
{
ifstream fin("inventory.txt");
if(!fin)
{
return;
}

Item *newItem;
while(!fin.eof())
{
newItem= new Item;
fin>>newItem->name>>newItem->type>>newItem->quantity;
if(fin.eof()) break;
newItem->next= nullptr;
if(head= nullptr)
head= newItem;
else
{
Item *temp = head;
while(temp->next !=nullptr)
temp = temp->next;
temp->next = newItem;
}
}
fin.close();
}

int main()
{

initStack();
loadFromFile();
int choice;

do
{
cout<<"\n\n=== GAME INVENTORY SYSTEM ===";
cout<<"\n1. Add New Item";
cout<<"\n2. Display All Items";
cout<<"\n3. Search Item";
cout<<"\n4. Delete Item";
cout<<"\n5. Undo Last Addition (Stack)";
cout<<"\n6. Save and Exit";
cout<<"\nEnter your choice: ";
cin>>choice;

switch(choice)
{
case 1:
addItem();
break;

case 2:
displayItems();
break;

case 3:
searchItem();
break;

case 4:
deleteItem();
break;

case 5:
undoLastAddition();
break;

case 6:
saveToFile();
cout<< "\nExiting...";
break;

default:
cout<<"Invalid choice";
}
}
while(choice !=6);
return 0;
}







