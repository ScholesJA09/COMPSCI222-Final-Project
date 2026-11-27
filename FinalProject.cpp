#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include "input.h"
#include "media.h"

int get_line_count(const std::string& path)
{
	std::ifstream stream;
	stream.open(path);

	int count = 0;

	if (stream.is_open())
	{
		std::string line;
		while (std::getline(stream, line))
		{
			count++;
		}

		stream.close();
	}

	return count;
}

media* read_media_from_file(const std::string path, int count)
{
	media* multimedia = new media[count];

	std::ifstream stream;
	stream.open(path);

	if (stream.is_open())
	{
		std::string line;
		std::getline(stream, line);

		for (int i = 0; i < count; i++)
		{
			//std::getline(stream, line, ',');
			//std::string item_type = line;

			//std::getline(stream, line, ',');
			//std::string title = line;

			//std::getline(stream, line, ',');
			//std::string creator = line;

			//std::getline(stream, line, ',');
			//std::string album = line;

			//std::getline(stream, line, ',');
			//int year = std::stoi(line);

			//std::getline(stream, line, ',');
			//double duration = std::stod(line);

			//std::getline(stream, line, ',');
			//double rating; //Could make template to determine rating later

			//if (item_type == "Track")
			//{
			//	rating = std::stod(line);
			//}
			//else if (item_type == "Audio Book")
			//{
			//	if (line == "Thumbs Up")
			//	{
			//		rating = 1.0;
			//	}
			//	else if (line == "Thumbs Down")
			//	{
			//		rating = 0.0;
			//	}
			//}
			//else if (item_type == "TV Episode")
			//{
			//	rating = std::stod(line);
			//}

			//std::getline(stream, line, ',');
			//std::string show_title = line;

			//std::getline(stream, line, ',');
			//int season_number = line.empty() ? 0 : std::stoi(line); //Defaults to 0 is string is empty, ternary operator

			//std::getline(stream, line);
			//int episode_number = line.empty() ? 0 : std::stoi(line);

			//multimedia[i] = media(item_type, title, creator, album, year, duration, rating, show_title, season_number, episode_number);
		}

		stream.close();
	}

	return multimedia;
}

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
	int num_multimedia = get_line_count(path) - 1;
	//media* multimedia = read_media_from_file(path, num_multimedia);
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
			std::cout << "Must be 1-10!\n" << std::endl;
			break;
		}
	}
	return 0;
}