#include "LinkedList.h"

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