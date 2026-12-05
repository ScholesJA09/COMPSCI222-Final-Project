#include <iostream>
#include <string>
#include <fstream>
#include <vector>
#include <algorithm>
#include <sstream>
#include "input.h"
#include "media.h"
#include "ThumbRating.h"
#include "track.h"
#include "audiobook.h"
#include "tvepisode.h"

ThumbRating parse_thumb_rating(const std::string& value)
{
	if (value == "Thumbs Up")
	{
		return ThumbRating::Up;
	}
	else if (value == "Thumbs Down")
	{
		return ThumbRating::Down;
	}
}

std::vector<std::unique_ptr<media>> read_media_from_file(const std::string& path) //We use unique_ptr in our vector to store pointers of each derived object
{
	std::vector<std::unique_ptr<media>> multimedia;

	std::ifstream stream;
	stream.open(path);

	if (stream.is_open())
	{
		std::string line;
		std::getline(stream, line);

		while (std::getline(stream, line))
		{
			//Item Type,Title,Creator,Album,Year,Duration (minutes),Rating,Show Title,Season Number,Episode Number

			std::stringstream row(line); //Isolates one line at a time: split only that single row by commas without accidentally reading into the next line of the file
			std::string cell;

			std::getline(row, cell, ',');
			std::string item_type = cell;

			std::getline(row, cell, ',');
			std::string title = cell;

			std::getline(row, cell, ',');
			std::string creator = cell;

			if (item_type == "Track")
			{
				std::getline(row, cell, ',');
				std::string album = cell;

				std::getline(row, cell, ',');
				int year = std::stoi(cell);

				std::getline(row, cell, ',');
				double duration_minutes = std::stod(cell);

				std::getline(row, cell, ',');
				double rating = std::stod(cell);

				std::getline(row, cell, ',');
				std::getline(row, cell, ',');
				std::getline(row, cell, ',');

				multimedia.push_back(std::make_unique<track>(title, creator, album, year, duration_minutes, rating)); //Also use make_unique to wrap the pointer in std::unique_ptr<track>
			}

			else if (item_type == "Audio Book")
			{
				std::getline(row, cell, ',');

				std::getline(row, cell, ',');
				int year = std::stoi(cell);

				std::getline(row, cell, ',');
				double duration_minutes = std::stod(cell);

				std::getline(row, cell, ',');
				ThumbRating rating = parse_thumb_rating(cell);

				std::getline(row, cell, ',');
				std::getline(row, cell, ',');
				std::getline(row, cell, ',');

				multimedia.push_back(std::make_unique<audiobook>(title, creator, year, duration_minutes, rating));
			}

			else if (item_type == "TV Episode")
			{
				std::getline(row, cell, ',');

				std::getline(row, cell, ',');
				int year = std::stoi(cell);

				std::getline(row, cell, ',');
				double duration_minutes = std::stod(cell);

				std::getline(row, cell, ',');
				int rating = std::stoi(cell);

				std::getline(row, cell, ',');
				std::string show_title = cell;

				std::getline(row, cell, ',');
				int season_number = std::stoi(cell);

				std::getline(row, cell, ',');
				int episode_number = std::stoi(cell);

				multimedia.push_back(std::make_unique<tvepisode>(title, creator, year, duration_minutes, rating, show_title, season_number, episode_number));
			}

			else
			{
				throw std::invalid_argument("Unknown item_type: " + item_type);
			}

		}

		stream.close();
	}

	return multimedia;
}

void PrintAll(std::vector<std::unique_ptr<media>>& multimedia)
{
	std::for_each(multimedia.begin(), multimedia.end(), [](const std::unique_ptr<media>& item) -> void
		{
			item->print();
		});
	std::cout << std::endl;
}

void PrintTracks(std::vector<std::unique_ptr<media>>& multimedia)
{
	std::for_each(multimedia.begin(), multimedia.end(), [](const std::unique_ptr<media>& item) -> void
		{
			if (item->get_type() == "Track")
			{
				item->print();
			}
		});
	std::cout << std::endl;
}

void PrintAudioBooks(std::vector<std::unique_ptr<media>>& multimedia)
{
	std::for_each(multimedia.begin(), multimedia.end(), [](const std::unique_ptr<media>& item) -> void
		{
			if (item->get_type() == "Audio Book")
			{
				item->print();
			}
		});
	std::cout << std::endl;
}

void PrintTVEpisodes(std::vector<std::unique_ptr<media>>& multimedia)
{
	std::for_each(multimedia.begin(), multimedia.end(), [](const std::unique_ptr<media>& item) -> void
		{
			if (item->get_type() == "TV Episode")
			{
				item->print();
			}
		});
	std::cout << std::endl;
}

void PrintCreator(std::vector<std::unique_ptr<media>>& multimedia)
{
	std::string creator;
	bool found = false;

	std::cout << "Enter creator name: ";
	std::getline(std::cin, creator);

	//Loop through every item in the multimedia vector
	for (const auto& item : multimedia)
	{
		//Checks if the item's creator matches the users input
		if (item->get_creator() == creator)
		{
			item->print();
			found = true;
		}
	}

	if (!found)
	{
		std::cout << "No matching creator found." << std::endl;
	}

	std::cout << std::endl;
}

void SortRating(std::vector<std::unique_ptr<media>>& multimedia)
{
	std::sort(multimedia.begin(), multimedia.end(),
		//compares two multimedia items at the same time
		[](const std::unique_ptr<media>& a,
			const std::unique_ptr<media>& b)
		{
			return a->get_normal_rating() > b->get_normal_rating();
		});

	PrintAll(multimedia);
}

void SortYear(std::vector<std::unique_ptr<media>>& multimedia)
{
	std::sort(multimedia.begin(), multimedia.end(),
		[](const std::unique_ptr<media>& a,
			const std::unique_ptr<media>& b)
		{
			return a->get_year() > b->get_year();
		});

	PrintAll(multimedia);
		
}

void SortTitle(std::vector<std::unique_ptr<media>>& multimedia)
{
	std::sort(multimedia.begin(), multimedia.end(),
		[](const std::unique_ptr<media>& a,
			const std::unique_ptr<media>& b)
		{
			return a->get_title() < b->get_title();
		});

	PrintAll(multimedia);
}

void PrintYear(const std::vector<std::unique_ptr<media>>& multimedia)
{
	int year;
	bool found = false;

	std::cout << "Enter a year: ";
	
	std::string year_string;
	std::getline(std::cin, year_string);

	try
	{
		year = std::stoi(year_string);
	}
	catch (const std::exception& e)
	{
		std::cout << "[Error]: Input must be a number!\n";
		return;
	}

	for (const auto& item : multimedia)
	{
		if (item->get_year() >= year)
		{
			item->print();
			found = true;
		}
	}

	if (!found)
	{
		std::cout << "No matching multimedia found.";
	}

	std::cout << std::endl;
}

int main()
{
	std::string path = "Multimedia_Library.csv";
	//int num_multimedia = get_line_count(path) - 1;
	std::vector<std::unique_ptr<media>> multimedia = read_media_from_file(path);
	int input = 0;

	std::cout << "Welcome to our multimedia collection!\n" << std::endl;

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
			PrintAll(multimedia);
			break;
		case (int)input::PrintTracks: //Command 2
			PrintTracks(multimedia);
			break;
		case (int)input::PrintAudioBooks: //Command 3
			PrintAudioBooks(multimedia);
			break;
		case (int)input::PrintTVEpisodes: //Command 4
			PrintTVEpisodes(multimedia);
			break;
		case (int)input::PrintCreator: //Command 5
			PrintCreator(multimedia);
			break;
		case (int)input::SortRating: //Command 6
			SortRating(multimedia);
			break;
		case (int)input::SortYear: //Command 7
			SortYear(multimedia);
			break;
		case (int)input::SortTitle: //Command 8
			SortTitle(multimedia);
			break;
		case (int)input::PrintYear: //Command 9
			PrintYear(multimedia);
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