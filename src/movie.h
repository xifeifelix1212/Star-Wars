// Copyright (c) 2025 Nathan Greenfield. All rights reserved
#pragma once

#include <string>
#include <fstream>
#include "SMCDoubleList.hpp"

class MoviePlayer
{
public:
	// Function: Parameterized Constructor
	// Purpose: Sets member variables to input, clears list, and calls loader
	// Input: None
	// Returns: Nothing
	MoviePlayer(std::string);

	// Function: Destructor
	// Purpose: Empties the list
	// Input: None
	// Returns: Nothing
	~MoviePlayer();

	// Function: goFwrd
	// Purpose: Moves the current "frame" forward by 1 frame
	// Also keeps track of how many frames have been viewed
	// Shouldn't go past the end of the movie
	// Input: None
	// Returns: Nothing
	void goFwrd();

	// Function: goBack
	// Purpose: Moves the current "frame" backward by 1 frame
	// Also keeps track of how many frames have been viewed
	// Shouldn't go past the end of the movie
	// Input: None
	// Returns: Nothing
	void goBack();

	// Function: rewind
	// Purpose: Moves the current "frame" to the movie's beginning again
	// Input: None
	// Returns: Nothing
	void rewind();

	// Function: getCurrFrame
	// Purpose: Gets the string that contains the current "frame" as stored
	// in the list "mFilm"
	// Input: None
	// Returns: String with the current "frame"
	std::string getCurrFrame();

	// Function: delCurrFrame
	// Purpose: Deletes the current frame, moves forward to the next one
	// Also keeps track of how many frames have been viewed
	// Input: None
	// Returns: Nothing
	void delCurrFrame();

	// Function: copyCurrFrame
	// Purpose: Copies current frame and places the copy BEFORE the current frame
	// Also keeps track of how many frames have been viewed
	// Input: None
	// Returns: Nothing
	void copyCurrFrame();

	// Name:
	//		Stream output operator for movie player (operator<<)
	// Input:
	//		1. Output stream (by reference) to output to
	// 		2. a list of strings (by constant reference) to output
	// Output:
	//		The inputted output stream, by reference
	// Side effects:
	//		Displays to output stream the string elements in the movie player mFilm
	// Summary:
	//		output every elements of the smcList mFilm
	friend std::ostream& operator<<(std::ostream& os, const smcList<std::string>& inFilm);
	// Name:
	//		String smcList input operator for movie player (operator<<)
	// Input:
	//		1. Input file stream (by reference) that contains the movie frames
	// 		2. An string smcList (by reference) that holds the information for the parsed files
	// Output:
	//		The inputted string smcList, by reference
	// Side effects:
	//		updates the string smcList with information parsed from the file
	// Summary:
	//		fill the string smcList that will be added to the list with the parsed frames
	friend std::ifstream& operator>>(std::ifstream& ani, smcList<std::string>& inFilm);

	// Function: getCurrFrameNum
	// Purpose: Gets the "index" that corresponds to the current frame
	// Input: None
	// Returns: Number of frames that have been viewed
	unsigned int getCurrFrameNum() const;

	// Function: getNumFrames
	// Purpose: Gets the total number of frames in the movie
	// Input: None
	// Returns: The overall number of frames in the movie
	unsigned int getNumFrames() const;

	// Function: getFrameSize
	// Purpose: Gives the number of lines in a frame
	// For how big the "screen" for the film should be
	// Input: None
	// Returns: The value stored in FRAMESIZE
	unsigned int getFrameSize() const;

	//Function: string to int
	//Purpose: convert the seperator string to the number of frames
	//Input: string
	//Output: number
	int stoi(const std::string& ins);

private:
	// Function: load_tape
	// Purpose: Uses mFilmName (set by constructor) to fill
	// mFilm with strings that make up the movie to display
	// Input: None
	// Returns: Nothing
	void loadTape();

	// Holds the current frame the film is on
	unsigned currFrameNum;

	// Stores the name of the input file
	// that has the ASCII film in it
	std::string mFilmName;

	// The film is made a series of strings
	// each string is 1 frame to be displayed
	// by the main function
	smcList<std::string> mFilm;

	// Stores the current position of the reader
	smcList<std::string>::Iterator pos;

	// DON'T CHANGE THIS!
	const unsigned FRAMESIZE = 13;
};
const unsigned FRAMESIZE = 13;
