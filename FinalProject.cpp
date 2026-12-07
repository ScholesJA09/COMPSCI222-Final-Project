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
#include <cstdlib>
#include <ctime>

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

void write_media_to_file(std::vector<std::unique_ptr<media>>& multimedia, const std::string& path) {
	std::ofstream stream;
	stream.open(path);

	if (stream.is_open())
	{
		stream << "Item Type,Title,Creator,Album,Year,Duration (minutes),Rating,Show Title,Season Number,Episode Number" << std::endl;
		for (const auto& item : multimedia)
		{
			if (track* t = dynamic_cast<track*>(item.get())) {
				stream << "Track," << t->get_title() << "," << t->get_creator() << ","
					<< t->get_album() << "," << t->get_year() << "," 
					<< t->get_duration() << "," << t->get_rating() << ","
					<< "," << "," << std::endl;
			}
			else if (audiobook* a = dynamic_cast<audiobook*>(item.get())) {
				if (a->get_normal_rating() == 0) {
					stream << "Audio Book," << a->get_title() << "," << a->get_creator() << ","
						<< "," << a->get_year() << "," << a->get_duration() << ","
						<< "Thumbs Down" << "," << "," << "," << std::endl;;
				}
				else {
					stream << "Audio Book," << a->get_title() << "," << a->get_creator() << ","
						<< "," << a->get_year() << "," << a->get_duration() << ","
						<< "Thumbs Up" << "," << "," << "," << std::endl;;
				}
				
			}
			else if (tvepisode* e = dynamic_cast<tvepisode*>(item.get())) {
				stream << "TV Episode," << e->get_title() << ","
					<< e->get_creator() << "," << "," << e->get_year() << ","
					<< e->get_duration() << "," << (int)e->get_rating() << ","
					<< e->get_show_title() << "," << e->get_season_number() << ","
					<< e->get_episode_number() << std::endl;
			}
		}

		stream.close();
	}
}

void AddEntry(std::vector<std::unique_ptr<media>>& multimedia, const std::string& path) {
	std::string type;
	std::cout << "What type of media? (Track, Audio Book, TV Episode):\t";
	std::getline(std::cin, type);
	if (type != "Track" && type != "Audio Book" && type != "TV Episode") {
		std::cout << "Invalid input! Make sure your input is Track, Audio Book, or TV Episode (case sensitive)\n" << std::endl;
		return;
	}

	std::string title;
	std::cout << "What is the title of this media (Song title, Episode title, etc.)?\t";
	std::getline(std::cin, title);

	std::string creator;
	std::cout << "What is the creator of this media?\t";
	std::getline(std::cin, creator);

	std::string temp_str;
	int year;
	std::cout << "What year did this media release?\t";
	std::getline(std::cin, temp_str);
	try
	{
		year = std::stoi(temp_str);
	}
	catch (const std::exception& e)
	{
		std::cout << "[Error] Release year must be a number!\n" << std::endl;
		return;
	}

	double duration;
	std::cout << "How long is this media? (Minutes):\t";
	std::getline(std::cin, temp_str);
	try
	{
		duration = std::stod(temp_str);
	}
	catch (const std::exception& e)
	{
		std::cout << "[Error] Duration must be a number!\n" << std::endl;
		return;
	}

	if (type == "Track") {
		std::string album;
		std::cout << "What is the album that this track is in?\t";
		std::getline(std::cin, album);

		double rating;
		std::cout << "What is the rating of this track? (0-5):\t";
		std::getline(std::cin, temp_str);
		try
		{
			rating = std::stod(temp_str);
		}
		catch (const std::exception& e)
		{
			std::cout << "[Error] Rating must be a number!\n" << std::endl;
			return;
		}
		if (rating < 0 || rating > 5) {
			std::cout << "Rating has to be between 0 and 5! (inclusive)\n" << std::endl;
			return;
		}

		multimedia.push_back(std::make_unique<track>(title, creator, album, year, duration, rating));
		std::cout << "\nSuccessfully created a new track:";
		
	}
	else if (type == "Audio Book") {
		std::string rating;
		std::cout << "Is this audio book a thumbs up or down? (Up or Down):\t";
		std::getline(std::cin, rating);
		if (rating != "Up" && rating != "Down") {
			std::cout << "Invalid input! Make sure your input is either Up or Down (case sensitive)\n" << std::endl;
			return;
		}

		multimedia.push_back(std::make_unique<audiobook>(title, creator, year, duration, parse_thumb_rating("Thumbs " + rating)));
		std::cout << "\nSuccessfully created a new audio book:";
	}
	else {
		std::string show_title;
		std::cout << "What is the title of this show?\t";
		std::getline(std::cin, show_title);

		int season;
		std::cout << "What season is this episode?\t";
		std::getline(std::cin, temp_str);
		try
		{
			season = std::stoi(temp_str);
		}
		catch (const std::exception& e)
		{
			std::cout << "[Error] Season must be a number!\n" << std::endl;
			return;
		}

		int episode;
		std::cout << "What is the episode number?\t";
		std::getline(std::cin, temp_str);
		try
		{
			episode = std::stoi(temp_str);
		}
		catch (const std::exception& e)
		{
			std::cout << "[Error] Episode must be a number!\n" << std::endl;
			return;
		}

		int rating;
		std::cout << "What is the rating of this episode? (1-10)\t";
		std::getline(std::cin, temp_str);
		try
		{
			rating = std::stoi(temp_str);
		}
		catch (const std::exception& e)
		{
			std::cout << "[Error] Rating must be a number!\n" << std::endl;
			return;
		}
		if (rating < 1 || rating > 10) {
			std::cout << "Rating has to be between 1 and 10! (inclusive)\n" << std::endl;
			return;
		}

		multimedia.push_back(std::make_unique<tvepisode>(title, creator, year, duration, rating, show_title, season, episode));
		std::cout << "\nSuccessfully created a new TV episode:";
	}
	multimedia[multimedia.size()-1]->print();
	std::cout << std::endl;
	write_media_to_file(multimedia, path);
}

void RemoveEntry(std::vector<std::unique_ptr<media>>& multimedia, const std::string& path) {
	std::cout << std::endl;
	for (int i = 0; i < multimedia.size(); i++) {
		std::cout << "[" << i+1 << "] " << multimedia[i]->get_title()
			<< " (" << multimedia[i]->get_type() << ")" << std::endl;
	}
	std::cout << "What number would you like to remove? (enter 'cancel' to exit)\t" << std::endl;
	std::string input = "e";
	int number = -1;
	while (number < 0 && number > multimedia.size()+1) {
		std::cout << "Input:\t";
		std::getline(std::cin, input);
		if (input == "cancel") {
			return;
		}
		try
		{
			number = std::stoi(input);
		}
		catch (const std::exception& e)
		{
			std::cout << "[Error] Please input a number from 1 to " << multimedia.size() << "or 'cancel' (case sensitive)\n" << std::endl;
		}
	}
	std::cout << "Successfully removed " << multimedia[number - 1]->get_title() << "\n" << std::endl;
	multimedia.erase(multimedia.begin()+number-1);
	write_media_to_file(multimedia, path);
}

void ShuffledList(std::vector<std::unique_ptr<media>>& multimedia) {
	std::vector<media*> tracks;
	for (const auto& item : multimedia)
	{
		if (item->get_type() == "Track") {
			tracks.push_back(item.get());
		}
	}
	srand(time(0));
	 for (int i = 0; i < tracks.size(); i++) {
		int num = (rand() % tracks.size());
		std::swap(tracks[i], tracks[num]);
	}

	for (const auto& item : tracks)
	{
		item->print();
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

	while (input != 13) //Loop until user inputs to quit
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
		std::cout << "(10) Add a piece of multimedia" << std::endl;
		std::cout << "(11) Remove a piece of multimedia" << std::endl;
		std::cout << "(12) Print out a shuffled list of music tracks" << std::endl;
		std::cout << "(13) Quit" << std::endl;
		std::cout << std::endl;

		std::string input_string;
		std::getline(std::cin, input_string);
		try
		{
			input = std::stoi(input_string);
		}
		catch (std::exception e) //String to int failed
		{
			input = -1;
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
		case (int)input::AddEntry: //Command 10 (Stretch Goal 1)
			AddEntry(multimedia, path);
			break;
		case (int)input::RemoveEntry: //Command 11 (Stretch Goal 2)
			RemoveEntry(multimedia, path);
			break;
		case (int)input::ShuffledList: //Command 12 (Stretch Goal 6)
			ShuffledList(multimedia);
			break;
		case (int)input::Quit: //Command 13
			std::cout << "Goodbye!" << std::endl;
			break;
		default:
			std::cout << "Must be 1-13!\n" << std::endl;
			break;
		}
	}
	return 0;
}