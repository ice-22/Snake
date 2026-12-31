#pragma once

#include<cstddef>

class Node
{
public:
	Node(int x, int y, Node* next = nullptr, Node* prev = nullptr);

	int getX() const; // get x-coordinate
	int getY() const; // get y-coordinate
	void getCoordinates(int& x, int& y) const; // get both x and y coordinates

	Node* getNextPtr() const; // get the pointer to the next node
	Node* getPrevPtr() const; // get the pointer to the previous node

	void setNext(Node* next); // sets the next pointer of a node
	void setPrev(Node* prev); // sets the prev pointer of a node

private:
	int x, y; // stores x and y coordinates
	Node* next; // pointer to the next node
	Node* prev; // pointer to the previous node
};

class LinkedList
{
public:
	LinkedList();
	~LinkedList();
	
	Node* getHead() const;
	Node* getTail() const;
	std::size_t getSize() const;

	void addFront(int newX, int newY); // adds a node in the front of the snake
	void removeBack(); // removes the tail of the linked list

	bool isEmpty() const; // checks if the list is empty or not 
	void printList() const; // prints list from head to tail
	void printListRev() const; // prints list from tail to head

private:
	Node* head;
	Node* tail;
	std::size_t size;
};
