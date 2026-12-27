#include "LinkedList.h"

#include <iostream>


// Node class:
Node::Node(int x, int y, Node* next = nullptr, Node* prev = nullptr)
{
	this->x = x;
	this->y = y;
	this->next = next;
	this->prev = prev;
}

int Node::getX() const
{
	return x;
}

int Node::getY() const
{
	return y;
}

void Node::getCoordinates(int& x, int& y) const
{
	x = this->x;
	y = this->y;
}


Node* Node::getNextPtr() const
{
	return next;
}

Node* Node::getPrevPtr() const
{
	return prev;
}

void Node::getPtr(Node* next, Node* prev) const
{
	next = this->next;
	prev = this->prev;
}


void Node::setNext(Node* next)
{
	this->next = next;
}

void Node::setPrev(Node* prev)
{
	this->prev = prev;
}


// LinkedList class:

LinkedList::LinkedList()
{
	head = nullptr;
	tail = nullptr;
	size = 0;
}

LinkedList::~LinkedList()
{
	Node* temp;

	for (size_t i = 0; i < size; i++)
	{
		temp = (*head).getNextPtr();
		delete head;
		head = temp;
	}

	head = nullptr;
	tail = nullptr;
	size = 0;
}


Node* LinkedList::getHead() const
{
	return head;
}

Node* LinkedList::getTail() const
{
	return tail;
}

size_t LinkedList::getSize() const
{
	return size;
}


void LinkedList::addFront(int newX, int newY)
{
	if (size == 0)
	{
		head = new Node(newX, newY, nullptr, nullptr);
		tail = head;

		size++;
	}
	else
	{
		Node* temp = head;
		head = new Node(newX, newY, temp, nullptr);

		(*temp).setPrev(head);

		size++;
	}
}

void LinkedList::removeBack()
{
	if (size == 0)
	{
		return;
	}
	else if (size == 1)
	{
		delete tail;

		tail = nullptr;
		head = nullptr;

		size--;
	}
	else
	{
		Node* temp = (*tail).getPrevPtr();
		delete tail;
		tail = temp;
		(*tail).setNext(nullptr);

		size--;
	}
}


bool LinkedList::isEmpty() const
{
	if (size == 0)
	{
		return true;
	}
	return false;
}

void LinkedList::printList() const
{
	Node* current = head;

	while (current != nullptr)
	{
		std::cout << (*current).getX() << ", "
			<< (*current).getY() << std::endl;

		current = (*current).getNextPtr();
	}
}

void LinkedList::printListRev() const
{
	Node* current = tail;

	while (current != nullptr)
	{
		std::cout << (*current).getX() << ", "
			<< (*current).getY() << std::endl;

		current = (*current).getPrevPtr();
	}
}