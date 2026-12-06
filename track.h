#pragma once
#include <iostream>
#include <string>
#include "ratedmedia.h"

class track : public ratedmedia<double>
{
protected:
	std::string album;

public:
	track(const std::string& title, const std::string& creator, const std::string& album, int year, double duration_minutes, double rating)
		: ratedmedia<double>(title, creator, year, duration_minutes, rating),
		album(album) {}

	std::string get_type() const override
	{
		return "Track";
	}

	std::string get_album() const {
		return album;
	}

	double get_normal_rating() const override
	{
		//changed from return rating... converts the track rating from a 5-point
		//scale to a 10-point for sorting
		return rating;
	}

	void print() const override
	{
		std::cout << "\nTitle: " << title <<
			"\nCreator: " << creator <<
			"\nAlbum: " << album <<
			"\nYear: " << year <<
			"\nDuration (minutes): " << duration_minutes <<
			"\nRating (0-5): " << rating << std::endl;
	}
};