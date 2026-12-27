#pragma once

class Node
{
public:
	Node(int x, int y, Node* next, Node* prev); // constructor

	int getX() const; // get x-coordinate
	int getY() const; // get y-coordinate
	void getCoordinates(int& x, int& y) const; // get both x and y coordinates

	Node* getNextPtr() const; // get the pointer to the next node
	Node* getPrevPtr() const; // get the pointer to the previous node
	void getPtr(Node* next, Node* y) const; // get both next and previous pointers

	void setNext(Node* next);
	void setPrev(Node* prev);

private:
	int x, y; // stores x and y coordinates
	Node* next; // pointer to the next node
	Node* prev; // pointer ot the previous node
};
