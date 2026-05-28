// Copyright (c) 2025 Nathan Greenfield. All rights reserved
#pragma once
#include <string>
#include <sstream>
#include <ostream>
template <typename T>
class smcList
{
private:
	// Node only used internally to list
	struct Node
	{
		// Data in this node
		T mData;
		// Link to previous node
		Node* mPrev;
		// Link to next node
		Node* mNext;
	};

	// Pointer to the head node
	Node* mHead;
	// Pointer to the tail node
	Node* mTail;
	// Number of nodes currently in the list
	unsigned mSize;

public:
	// Iterator helper class...
	class Iterator
	{
	private:
		//Pointer to underlying Data (list of type T)
		Node* mCurr;
		//Index of the item the iterator points to
		int midx;
	public:
		// Needed for List access
		friend class smcList;

		// Constructors
		Iterator()
		{
			// TODO: Fill in
			mCurr = nullptr;
			midx = -1;
		}

		Iterator(Node* inCurr)
		{
			// TODO: Fill in
			mCurr = inCurr;
			midx = 0;
		}

		Iterator(Node* inCurr, int insize)
		{
			// TODO: Fill in
			mCurr = inCurr;
			midx = insize;
		}

		Iterator(const Iterator& src)
		{
			// TODO: Fill in
			mCurr = src.mCurr;
			midx = src.midx;

		}
		
		


		// Assignment
		Iterator& operator=(const Iterator& src)
		{
			// TODO: Fill in
			mCurr = src.mCurr;
			midx = src.midx;
			return *this; // FIX RETURN VALUE
		}

		// Incrementors / Decrementors
		// ++i
		Iterator& operator++()
		{
			//Increment mCurr
			if (mCurr == nullptr)
			{
				throw std::out_of_range("Cannot increment beyond the tail of a list!");
			}
			mCurr = mCurr->mNext;
			//increment the mIdx
			midx = midx + 1;
			
			//evaluate the expression
			return *this; 
		}

		// i++
		Iterator operator++(int)
		{
			//increment mCurr
			if (mCurr == nullptr)
			{
				throw std::out_of_range("Cannot increment beyond the tail of a list!");
			}
			//evaluate expression
			Iterator  retval(*this);
			mCurr = mCurr->mNext;
			//Increment index
			midx = midx + 1;
			
			return retval; // FIX RETURN VALUE
		}

		// --i
		Iterator& operator--()
		{
			if (midx < 0)
			{
				throw std::out_of_range("Iterator cannot decrement beyond the head of the list");
			}
			//Decrement mCurr
			mCurr = mCurr->mPrev;
			//decrement the mIdx
			midx = midx - 1;
			//evaluate the expression
			return *this; 
		}

		// i--
		Iterator operator--(int)
		{
			//evaluate expression
			Iterator retval(*this);
			//decrement index
			midx = midx - 1;
			if (midx < 0)
			{
				throw std::out_of_range("Iterator cannot decrement beyond the head of the list");
			}
			//Decrement mCurr
			mCurr = mCurr->mPrev;
			return retval; // FIX RETURN VALUE
		}

		// Dereference
		T& operator*() const
		{
			// TODO: Fill in
			if (mCurr == nullptr)
			{
				throw(std::out_of_range("Iterator is out of the existing list!"));
			}
			else
			{
				return mCurr->mData;
			} // FIX RETURN VALUE
		}

		Node* operator->() const
		{
			// TODO: Fill in
			return mCurr; // FIX RETURN VALUE
		}

		// Comparison
		bool operator==(const Iterator& rhs) const
		{
			// TODO: Fill in
			return (midx == rhs.midx); // FIX RETURN VALUE
		}

		bool operator!=(const Iterator& rhs) const
		{
			// TODO: Fill in
			return (midx != rhs.midx); // FIX RETURN VALUE
		}
	};

	// List functions...

	// Function: Default Constructor
	// Purpose: Initializes size to 0 and head/tail to null
	// Input: None
	// Returns: Nothing
	smcList()
	{
		// set size to zero
		mSize = 0;
		//set head to null
		mHead = nullptr;
		//set tail to null
		mTail = nullptr;

	}

	// Function: Copy Constructor
	// Purpose: Initializes this list as a deep copy of other
	// Input: Other list to copy (const reference)
	// Returns: Nothing
	smcList(const smcList& other)
	{
		// set size to 0, head to null, tail to null
		mSize = 0;
		mHead = nullptr;
		mTail = nullptr;
		
		
		for (auto i : other)
		{
			push_back(i);
		}
	}

	// Function: Destructor
	// Purpose: Cleans up memory when the list falls out of scope
	// Input: None
	// Returns: Nothing
	~smcList()
	{
		// TODO: Fill in
		clear();
	}

	// Function: clear
	// Purpose: Deletes every node in this list, sets size to 0, and head/tail to null
	// Input: None
	// Returns: Nothing
	void clear()
	{
		// TODO: Fill in
		while (mSize)
		{
			pop_front();
		}
	}

	// Assignment Operator
	// Function: Assignment Operator
	// Purpose: Clear this list, and then make a deep copy of other
	// Input: Other list to copy (const reference)
	// Returns: *this
	smcList& operator=(const smcList& other)
	{
		// Clear
		clear();
		for (auto i : other)
		{
			push_back(i);
		}
		return *this; // FIX RETURN VALUE
	}

	// Function: size
	// Purpose: Gets the current size of the linked list
	// Input: None
	// Returns: size of the list
	unsigned size() const
	{
		// TODO: Fill in
		return mSize; // FIX RETURN VALUE
	}

	// Function: push_front
	// Purpose: Inserts a node at the front of the linked list
	// Input: Value to store in the new node
	// Returns: Nothing
	void push_front(const T& value)
	{
		// Dynamically allocate a new node
		Node* newNode = new Node;
		//a. Set previous to null
		newNode->mPrev = nullptr;
		//b. set next to current head
		newNode->mNext = mHead; 
		//set its data to the value
		newNode->mData = value;
		//if the size is 0... the tail is the new node
		if (!mSize)
		{
			mTail = newNode;
		}
		//Otherwise... set the previous of the current head to the new node
		else
		{
			mHead->mPrev = newNode;
		}
		//set the head to the new node
		mHead = newNode;
		//increment size
		mSize = mSize + 1;
	}

	// Function: front
	// Purpose: Gets the value of the node at the front of the list
	// Input: None
	// Returns: Value of the node at the front of the list
	T& front()
	{
		// If the size is 0, throw exception
		if (!mSize)
		{
			throw std::out_of_range("List is empty, can't front!");
		}
		//return the data at the head node
		return mHead->mData; // FIX RETURN VALUE
	}

	// Function: pop_front
	// Purpose: Removes the node at the front of the list
	// Input: None
	// Returns: None
	void pop_front()
	{
		//if the size is 0, error!
		if (!mSize)
		{
			throw std::out_of_range("List is empty, can't pop_front!");
		}
		//if the size is 1
		if (mSize == 1)
		{
			//1. delete the head node
			delete mHead;
			mHead = nullptr;
			mTail = nullptr;
			mSize = 0;
		}
		else
		{
			//1. Set a temp equal to the next node after head
			Node* temp = mHead->mNext;
			//2. Delete the head node
			delete mHead;
			//3. New head is temp
			mHead = temp;
			//4.new head previous is null
			mHead->mPrev = nullptr;
			//Decrement size
			mSize = mSize - 1;
		}
	}

	// Function: push_back
	// Purpose: Inserts a node at the end of the linked list
	// Input: Value to store in the new node
	// Returns: Nothing
	void push_back(const T& value)
	{
		// Dynamically allocate a new node
		Node* newNode = new Node;
		//a. Set previous to current tail
		newNode->mPrev = mTail;
		//b. set next to null
		newNode->mNext = nullptr;
		//set its data to the value
		newNode->mData = value;
		//if the size is 0... the head is the new node
		if (!mSize)
		{
			mHead = newNode;
		}
		//Otherwise... set the next of the current tail to the new node
		else
		{
			mTail->mNext = newNode;
		}
		//set the tail to the new node
		mTail = newNode;
		//increment size
		mSize = mSize + 1;
	}

	// Function: back
	// Purpose: Gets the value of the node at the back of the list
	// Input: None
	// Returns: Value of the node at the front of the list
	T& back()
	{
		// If the size is 0, throw exception
		if (!mSize)
		{
			throw std::out_of_range("List is empty, can't back!");
		}
		//return the data at the head node
		return mTail->mData; // FIX RETURN VALUE
	}

	// Function: pop_back
	// Purpose: Removes the node at the back of the list
	// Input: None
	// Returns: None
	void pop_back()
	{
		//if the size is 0, error!
		if (!mSize)
		{
			throw std::out_of_range("List is empty, can't pop_back!");
		}
		//if the size is 1
		if (mSize == 1)
		{
			//1. delete the tail node
			delete mTail;
			mHead = nullptr;
			mTail = nullptr;
			mSize = 0;
		}
		else
		{
			//1. Set a temp equal to the previous node before tail
			Node* temp = mTail->mPrev;
			//2. Delete the tail node
			delete mTail;
			//3. New tail is temp
			mTail = temp;
			//4.new tail next is null
			mTail->mNext = nullptr;
			//Decrement size
			mSize = mSize - 1;
		}
	}

	// Function: begin
	// Purpose: Gets an iterator for the start of the list
	// Input: None
	// Returns: Iterator pointing to beginning of list
	Iterator begin() const
	{
		// TODO: Fill in
		
		return Iterator(mHead); // FIX RETURN VALUE
	}

	// Function: end
	// Purpose: Gets an iterator for the end of the list
	// Input: None
	// Returns: Iterator pointing to end of list
	Iterator end() const
	{
		// TODO: Fill in
		return Iterator(mTail,mSize); // FIX RETURN VALUE
	}

	// Function: erase
	// Purpose: Removes the item at the node pointed to by i
	// Input: Iterator pointing to a valid node to remove
	// Returns: A new iterator pointing to the node after the removed item
	Iterator erase(Iterator& i)
	{
		// if the iterator is invalid ... error!
		int pos = i.midx;
		if (i.midx < 0)
		{
			throw std::out_of_range("Cannot erase element because the list is empty!");
		}
		//if the iterator at begin
		else if (i.midx == 0)
		{
			pop_front();
			return begin();
		}
		//if the iterator at tail
		else if (i.midx == mSize-1)
		{
			pop_back();
			return end();
		}
		else
		{
			//Make "Before", "After" and "toDel" pointers
			
			Node* current = i.mCurr;
			Node* b = current->mPrev;
			Node* a = current->mNext;
			Node* t = current;
			//Delete "toDel"
			delete t;
			//set before's next to after
			b->mNext = a;
			//set after's previous to before
			a->mPrev = b;
			//Decrement size
			mSize = mSize - 1;
			// return an iterator pointing to the after
			Iterator rtv = begin();
			for (int i = 0; i < pos; i++)
			{
				rtv++;
			}
			return rtv;
		}
		
	}

	// Function: insert
	// Purpose: Inserts a list item before node pointed to by i
	// Input: Iterator pointing to a valid node to insert before
	// Returns: A new iterator pointing to the inserted value
	Iterator insert(Iterator& i, const T& val)
	{
		// if the iterator is invalid ... error!
		if (i.midx >= mSize)
		{
			throw std::out_of_range("Cannot insert beyond the right of the last element!");
		}
		//if the iterator at begin
		else if (i == begin())
		{
			push_front(val);
			return begin();
		}
		//iterator at end not by size since size gets updated every insertion. mSize != midx
		//iterator is at end when the current value is nullptr
		else if (i.mCurr == nullptr)
		{
			push_back(val);
			//return iterator to last element
			i = end();
			i--;
			return i;
		}
		else
		{
			//Make "Before" and "After" pointers

			Node* current = i.mCurr;
			Node* b = current->mPrev;
			Node* a = current;
			//Dynamically allocate a new node;
			Node* newNode = new Node;
			//a. Set its data to the value
			newNode->mData = val;
			//b. set its previous to before
			newNode->mPrev = b;
			//c. set its next to after
			newNode->mNext = a;
			//Set before's next to the new Node
			b->mNext = newNode;
			//set after's previous to new node
			a->mPrev = newNode;
			//Increment size
			mSize = mSize + 1;
			// return an iterator pointing to the inserted node
			return newNode;
		}
		
	}

public:
	// Function: Output Stream Operator
	// Purpose: Prints the contents of the list to the provided stream
	// Written in the format of {x, y, ..., z}
	// Input: Stream to write to, list to write
	// Output: Stream after values are written
	friend std::ostream& operator<<(std::ostream& os, const smcList<T>& list)
	{
		//output string start
		std::ostringstream oss;
		oss << std::string("{");
		// Create a pointer variable(temp) that stores the address of the head node
		//loop for the number of elements in the list
		
		for (auto i : list)
		{
			oss << i;
			oss << ",";
		}
		//Trim the output
		std::string outstring = oss.str();
		//If there are elements in the list
		if (list.size())
		{
			outstring.pop_back();
		}
		outstring = outstring + "}";
		os << outstring;

		return os; // FIX RETURN VALUE
	}

	// Function: toString
	// Purpose: Converts list to a string
	// Input: None
	// Output: String (in the format as the ostream)
	std::string toString() const
	{
		// TODO: Fill in
		std::ostringstream oss;
		oss << *this;
		return oss.str(); // FIX RETURN VALUE
	}

	// Function: toReverseString
	// Purpose: Outputs the list in reverse
	// Input: None
	// Output: String in reverse
	std::string toReverseString() const
	{
		//output string start
		smcList<T> temp = *this;
		std::ostringstream oss;
		oss << std::string("{");
		int size = temp.size();
		for (int j = 0; j < size; j++)
		{
			oss << temp.back();
			oss << ",";
			temp.pop_back();
		}
		std::string output (oss.str());
		//Trim the output
		//If there are elements in the list
		if (size)
		{
			output.pop_back();
		}
		output = output + "}";
		return output; // FIX RETURN VALUE
	}
};