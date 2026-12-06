#pragma once
#include <iostream>
#include <string>
#include "ratedmedia.h"

class tvepisode : public ratedmedia<int>
{
protected:
	std::string show_title;
	int season_number;
	int episode_number;

public:
	tvepisode(const std::string& title, const std::string& creator, int year, double duration_minutes, int rating, const std::string& show_title, int season_number, int episode_number)
		: ratedmedia<int>(title, creator, year, duration_minutes, rating),
		show_title(show_title),
		season_number(season_number),
		episode_number(episode_number) {}

	std::string get_type() const override
	{
		return "TV Episode";
	}

	double get_normal_rating() const override
	{
		return rating;
	}

	std::string get_show_title() const {
		return show_title;
	}

	int get_episode_number() const {
		return episode_number;
	}

	int get_season_number() const {
		return season_number;
	}

	void print() const override
	{
		std::cout << "\nShow Title: " << show_title <<
			"\nEpisode Title: " << title <<
			"\nCreator: " << creator <<
			"\nYear: " << year <<
			"\nSeason Number: " << season_number <<
			"\nEpisode Number: " << episode_number <<
			"\nDuration (minutes): " << duration_minutes <<
			"\nRating (1-10): " << rating << std::endl;
	}
};