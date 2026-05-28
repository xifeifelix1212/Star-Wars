// Copyright (c) 2025 Nathan Greenfield. All rights reserved

#include "movie.h"
#include <sstream>
#include <iostream>

MoviePlayer::MoviePlayer(std::string filmName)
{
	// set the appropriate member variables
	pos = mFilm.begin();
	mFilmName = filmName;
	//ensure that the tape is empty
	mFilm.clear();
	loadTape();
	rewind();
}

MoviePlayer::~MoviePlayer()
{
	// TODO: Complete function
	mFilm.clear();
}

void MoviePlayer::goFwrd()
{
	// TODO: Complete function
	if (currFrameNum >= mFilm.size())
	{
		//throw std::out_of_range("Went beyond the end of the tape!");
		return;
	}
	currFrameNum = currFrameNum + 1;
}

void MoviePlayer::goBack()
{
	// TODO: Complete function
	currFrameNum = currFrameNum - 1;
	if (currFrameNum <= 1)
	{
		//throw std::out_of_range("Went beyond the beginning of the tape!");
		currFrameNum = 1;
		return;
	}
}

void MoviePlayer::rewind()
{
	// TODO: Complete function
	currFrameNum = 1;
}

std::string MoviePlayer::getCurrFrame()
{
	// TODO: Complete function
	smcList<std::string>::Iterator j = mFilm.begin();
	for (int i = 1; i < getCurrFrameNum(); i++)
	{
		j++;
	}
	return *j;
}

void MoviePlayer::delCurrFrame()
{
	// TODO: Complete function
	smcList<std::string>::Iterator j = mFilm.begin();
	for (int i = 1; i < getCurrFrameNum(); i++)
	{
		j++;
	}
	//delete the frame
	mFilm.erase(j);
	//move the tape forward one frame
}

void MoviePlayer::copyCurrFrame()
{
	// TODO: Complete function
	smcList<std::string>::Iterator j = mFilm.begin();
	for (int i = 1; i <= getCurrFrameNum(); i++)
	{
		j++;
	}
	//copy the frame
	mFilm.insert(j, getCurrFrame());
	//move the tape forward one frame
	currFrameNum = currFrameNum + 1;
}

unsigned MoviePlayer::getCurrFrameNum() const
{
	// TODO: Complete function, fix return value
	return currFrameNum;
}

unsigned int MoviePlayer::getNumFrames() const
{
	// TODO: Complete function, fix return value
	return mFilm.size();
}

unsigned int MoviePlayer::getFrameSize() const
{
	// TODO: Complete function, fix return value
	return FRAMESIZE;
}

int MoviePlayer::stoi(const std::string& ins)
{
	std::istringstream is(ins);
	int num = 0;
	is >> num;
	return num;
}

//std::ostream& operator<<(std::ostream& os, const smcList<std::string>& inFilm)
//{
//	for (std::string& i : inFilm)
//	{
//		os << i << std::endl;
//	}
//	return os;
//}

std::ifstream& operator>>(std::ifstream& ani, smcList<std::string>& inFilm)
{
	unsigned repeats = 0;
	std::string temp;
	while (!ani.eof())
	{
		temp.clear();
		std::getline(ani, temp);
		std::istringstream is(temp);

		if (temp.empty() || !bool(is >> repeats))
		{
			return ani;
			break;
		}
		repeats = stoi(temp);
		//empty line handling

		temp.clear();
		std::ostringstream lines("");
		for (unsigned i = 0; i < FRAMESIZE; i++)
		{
			//fill in the frame with the frame size
			//get the entire line in the file
			std::getline(ani, temp);
			//add the line to the frame
			lines << temp;
			//handles the backslash
			if (!temp.empty())
			{
				if (temp.back() == '\\')
				{
					lines << " ";
				}
			}
			lines << std::endl;
		}
		for (int i = 0; i < repeats; i++)
		{
			//fill the list with the correct number of copies of the frame
			inFilm.push_back(lines.str());
		}
	}
	return ani;
}
void MoviePlayer::loadTape()
{
	std::ifstream inFile(mFilmName);
	// Check file name
	if (!inFile.is_open())
	{
		std::invalid_argument e("Incorrect file name!");
		throw e;
	}
	inFile >> mFilm;
}