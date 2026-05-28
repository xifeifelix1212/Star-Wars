#include "catch.hpp"
#include"SMCDoubleList.hpp"
#include <string>
#include <sstream>
// Helper function declarations (don't change this)
extern bool CheckTextFilesSame(const std::string& fileNameA, const std::string& fileNameB);

// Your tests -- only add sections
TEST_CASE("Student tests", "[student]")
{
	// Complete tests are worth 2 points for each test

	SECTION("Default constructor, size, and destructor")
	{
		// TODO: Tests go here
		smcList<int> list;
		REQUIRE(!list.size()*bool(list.toString() == "{}"));
	}
	
	SECTION("Push_front, front, back")
	{
		// TODO: Tests go here
		smcList<int> list;
		bool exception = false;
		//edge case
		try
		{
			list.front();
		}
		catch(std::out_of_range e)
		{
			exception = (std::string("List is empty, can't front!") == e.what());
		}
		//edge case
		try
		{
			list.back();
		}
		catch (std::out_of_range e)
		{
			bool exception = (std::string("List is empty, can't back!") == e.what());
		}
		//normal case
		int elements[] = {2, 4, 6, 8, 10};
		for (auto i : elements)
		{
			list.push_front(i);
			REQUIRE(list.front() == i);
			REQUIRE(list.back() == elements[0]);
		}
		REQUIRE(list.size() == 5);
		REQUIRE(exception);
	}

	SECTION("Push_front, front, back, pop_front")
	{
		smcList<int> list;
		bool exception = false;
		//edge case
		try
		{
			list.front();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't front!") == e.what());
		}
		//edge case
		try
		{
			list.back();
		}
		catch (std::out_of_range e)
		{
			bool exception = (std::string("List is empty, can't back!") == e.what());
		}
		//normal case
		int elements[] = {2, 4, 6, 8, 10};
		for (int i : elements)
		{
			list.push_front(i);
			REQUIRE(list.front() == i);
			REQUIRE(list.back() == elements[0]);
		}
		int size = list.size();
		for (int i = 0; i < size; i++)
		{
			REQUIRE(list.front() == elements[5-i-1]);
			list.pop_front();
		}
		REQUIRE(list.size() == 0);
		//edge case
		exception = false;
		try
		{
			list.pop_front();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't pop_front!") == e.what());
		}
		REQUIRE(exception);
	}

	SECTION("Push_back, front, back")
	{
		smcList<int> list;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
	}

	SECTION("Push_back, front, back, pop_back")
	{
		smcList<int> list;
		bool exception = false;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		int size = list.size();
		for (int i = 0; i < size; i++)
		{
			REQUIRE(list.size() == 5 - i);
			REQUIRE(list.back() == elements[5 - i - 1]);
			REQUIRE(list.front() == elements[0]);
			list.pop_back();
		}
		//edge case
		exception = false;
		try
		{
			list.pop_back();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't pop_back!") == e.what());
		}
		REQUIRE(exception);
		exception = false;
		try
		{
			list.back();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't back!") == e.what());
		}
		REQUIRE(exception);
	}

	SECTION("Push_back, clear")
	{
		smcList<int> list;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		list.clear();
		REQUIRE(!list.size());//size set to 0
		REQUIRE(list.toString() == "{}");//no elements in a cleared list

	}

	SECTION("Push_back, front, back, pop_back, copy constructor")
	{
		smcList<int> list;
		bool exception = false;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		int size = list.size();
		//construct another object
		smcList<int> other(list);
		//Detecting false deep copy
		list.clear();
		REQUIRE(bool(other.size() == size));
		REQUIRE(bool( other.toString() ==std::string( "{2,4,6,8,10}")));
		//Check contents
		for (int i = 0; i < size; i++)
		{
			REQUIRE(other.size() == 5 - i);
			REQUIRE(other.back() == elements[5 - i - 1]);
			REQUIRE(other.front() == elements[0]);
			other.pop_back();
		}
		//edge case
		exception = false;
		try
		{
			other.pop_back();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't pop_back!") == e.what());
		}
		REQUIRE(exception);
		exception = false;
		try
		{
			other.back();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't back!") == e.what());
		}
		REQUIRE(exception);
		
	}

	SECTION("Push_back, front, back, pop_back, assignment")
	{
		// TODO: Tests go here
		smcList<int> list;
		bool exception = false;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		int size = list.size();
		//construct another object
		smcList<int> other;
		other = list;
		//Detecting false deep copy
		list.clear();
		REQUIRE(bool(other.size() == size));
		REQUIRE(bool(other.toString() == std::string("{2,4,6,8,10}")));
		for (int i = 0; i < size; i++)
		{
			REQUIRE(other.size() == 5 - i);
			REQUIRE(other.back() == elements[5 - i - 1]);
			REQUIRE(other.front() == elements[0]);
			other.pop_back();
		}
		//edge case
		exception = false;
		try
		{
			other.pop_back();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't pop_back!") == e.what());
		}
		REQUIRE(exception);
		exception = false;
		try
		{
			other.back();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't back!") == e.what());
		}
		REQUIRE(exception);
	}

	SECTION("Back, front, pop_front, pop_back, exceptions")
	{
		smcList<int> list;
		bool exception = false;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		//front,back push back pop back
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		int size = list.size();
		for (int i = 0; i < size; i++)
		{
			REQUIRE(list.size() == 5 - i);
			REQUIRE(list.back() == elements[5 - i - 1]);
			REQUIRE(list.front() == elements[0]);
			list.pop_back();
		}
		//edge case
		exception = false;
		try
		{
			list.pop_back();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't pop_back!") == e.what());
		}
		REQUIRE(exception);
		exception = false;
		try
		{
			list.back();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't back!") == e.what());
		}
		REQUIRE(exception);
		//front, back, push_front and pop front
		j = 0;
		for (int i : elements)
		{
			list.push_front(i);
			REQUIRE(list.back() == elements[0]);
			REQUIRE(list.front() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		size = list.size();
		for (int i = 0; i < size; i++)
		{
			REQUIRE(list.size() == 5 - i);
			REQUIRE(list.front() == elements[5 - i - 1]);
			REQUIRE(list.back() == elements[0]);
			list.pop_front();
		}
		//edge case
		exception = false;
		try
		{
			list.pop_front();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't pop_front!") == e.what());
		}
		REQUIRE(exception);
		exception = false;
		try
		{
			list.front();
		}
		catch (std::out_of_range e)
		{
			exception = (std::string("List is empty, can't front!") == e.what());
		}
	}

	SECTION("Push_front, front, back, begin, iterator dereference, copy constructor")
	{
		// TODO: Tests go here
		smcList<int> list;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		//front,back push back pop back
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		smcList<int>::Iterator i (list.begin());
		REQUIRE((*i) == list.front());
	}

	SECTION("List: begin, end; Iterator: dereference, assignment, comparison")
	{
		smcList<int> list;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		//front,back push back pop back
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		smcList<int>::Iterator i;
		i = list.begin();
		REQUIRE((*i) == list.front());
		REQUIRE(i != list.end());
	}

	SECTION("List: begin, end; Iterator: dereference, increment")
	{
		smcList<int> list;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		//front,back push back pop back
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		smcList<int>::Iterator i;
		i = list.begin();
		REQUIRE((*i) == list.front());
		REQUIRE(i != list.end());
		for (int j = 0; j < list.size(); j++)
		{
			i++;
		}
		REQUIRE(i == list.end());
	}

	SECTION("List: begin, end; Iterator: dereference, increment, decrement")
	{
		smcList<int> list;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		//front,back push back pop back
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		smcList<int>::Iterator i;
		i = list.begin();
		REQUIRE((*i) == list.front());
		i++;
		i++;
		REQUIRE(i != list.end());
		REQUIRE(*i == elements[2]);
		i++;
		i++;
		//increment to the end;
		i++;
		bool exception = false;
		bool caught = false;
		try
		{
			i++;
		}
		catch (std::out_of_range e)
		{
			exception = (bool(e.what() == std::string("Cannot increment beyond the tail of a list!")));
			caught = true;
		}
		REQUIRE(exception);
		REQUIRE(caught);
		
		REQUIRE(i == list.end());
		i = list.begin();
		i++;
		i++;
		i--;
		//get to the begin
		i--;
		REQUIRE(*i == elements[0]);
		caught = false;
		try
		{
			i--;
		}
		catch (std::out_of_range e)
		{
			REQUIRE(bool(e.what() ==
						 std::string("Iterator cannot decrement beyond the head of the list")));
			caught = true;
		}
		REQUIRE(caught);
	}

	SECTION("List: insert with iterator at begin, middle, and one away from end")
	{
		
		smcList<int> list;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		//front,back push back pop back
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		smcList<int>::Iterator i;
		i = list.begin();
		list.insert(i, 9);
		REQUIRE(list.toString() == "{9,2,4,6,8,10}");
		i++;
		i++;
		list.insert(i, 7);
		REQUIRE(list.toString() == "{9,2,4,7,6,8,10}");
		i++;
		i++;
		i++;
		list.insert(i, 5);
		REQUIRE(list.toString() == "{9,2,4,7,6,8,10,5}");
	}

	SECTION("List: erase with iterator at begin, middle, and one away from end")
	{
		smcList<int> list;
		int elements[] = {2, 4, 6, 8, 10};
		int j = 0;
		//front,back push back pop back
		for (int i : elements)
		{
			list.push_back(i);
			REQUIRE(list.front() == elements[0]);
			REQUIRE(list.back() == i);
			REQUIRE(list.size() == j + 1);
			j++;
		}
		smcList<int>::Iterator i;
		i = list.begin();
		list.erase(i);
		REQUIRE(list.toString() == "{4,6,8,10}");
		REQUIRE(list.toReverseString() == "{10,8,6,4}");
		i = list.begin();
		i++;
		list.erase(i);
		REQUIRE(list.toString() == "{4,8,10}");
		i = list.begin();
		i++;
		i++;
		list.erase(i);
		REQUIRE(list.toString() == "{4,8}");
	}
}

TEST_CASE("Student movie", "[student]")
{
	SECTION("Bad constructor")
	{
		// TODO: Tests go here
		REQUIRE(true);
	}

	SECTION("Creating scene 2")
	{
		// TODO: Tests go here
		REQUIRE(true);
	}

	SECTION("Checking frames, scene 2")
	{
		// TODO: Tests go here
		REQUIRE(true);
	}
}