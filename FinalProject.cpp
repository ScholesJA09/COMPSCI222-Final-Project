#include <iostream>
#include <string>
#include "input.h"

void PrintAll()
{

}

void PrintTracks()
{

}

void PrintAudioBooks()
{

}

void PrintTVEpisodes()
{

}

void PrintCreator()
{

}

void SortRating()
{

}

void SortYear()
{

}

void SortTitle()
{

}

void PrintYear()
{

}

int main()
{
	std::string path = "Mulimedia_Library.csv";
	int input = 0;
	while (input != 10) //Loop until user inputs to quit
	{
		//Listing out commands
		std::cout << "Enter the corresponding number to execute the following command:" << std::endl;
		std::cout << "(1) Print out all multimedia" << std::endl;
		std::cout << "(2) Print out all tracks" << std::endl;
		std::cout << "(3) Print out all audio books" << std::endl;
		std::cout << "(4) Print out all TV episodes" << std::endl;
		std::cout << "(5) Print out all multimedia given creator" << std::endl;
		std::cout << "(6) Sort all multimedia by rating" << std::endl;
		std::cout << "(7) Sort all multimedia by year" << std::endl;
		std::cout << "(8) Sort all multimedia by title" << std::endl;
		std::cout << "(9) Print out all multimedia released on or after given year" << std::endl;
		std::cout << "(10) Quit" << std::endl;
		std::cout << std::endl;

		std::string input_string;
		std::getline(std::cin, input_string);
		try
		{
			input = std::stoi(input_string);
		}
		catch (std::exception e) //String to int failed
		{
			std::cout << "[Error]: Input must be a number!\n" << std::endl;
		}

		switch (input)
		{
		case (int)input::PrintAll: //Command 1
			PrintAll();
			break;
		case (int)input::PrintTracks: //Command 2
			PrintTracks();
			break;
		case (int)input::PrintAudioBooks: //Command 3
			PrintAudioBooks();
			break;
		case (int)input::PrintTVEpisodes: //Command 4
			PrintTVEpisodes();
			break;
		case (int)input::PrintCreator: //Command 5
			PrintCreator();
			break;
		case (int)input::SortRating: //Command 6
			SortRating();
			break;
		case (int)input::SortYear: //Command 7
			SortYear();
			break;
		case (int)input::SortTitle: //Command 8
			SortTitle();
			break;
		case (int)input::PrintYear: //Command 9
			PrintYear();
			break;
		case (int)input::Quit: //Command 10
			std::cout << "Goodbye!" << std::endl;
			break;
		default:
			std::cout << "Must be 1-11!\n" << std::endl;
			break;
		}
	}
	return 0;
}