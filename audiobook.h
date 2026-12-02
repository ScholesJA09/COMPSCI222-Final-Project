#pragma once
#include <iostream>
#include <string>
#include "ratedmedia.h"
#include "ThumbRating.h"

inline std::string thumb_rating_to_string(ThumbRating r)
{
	switch (r)
	{
	case ThumbRating::Up:
		return "Up";
		break;
	case ThumbRating::Down:
		return "Down";
		break;
	default:
		return "Unknown";
	}
}

class audiobook : public ratedmedia<ThumbRating>
{
public:
	audiobook(const std::string& title, const std::string& creator, int year, double duration_minutes, ThumbRating rating)
		: ratedmedia<ThumbRating>(title, creator, year, duration_minutes, rating) {}

	std::string get_type() const override
	{
		return "Audio Book";
	}

	double get_normal_rating() const override
	{
		if (rating == ThumbRating::Up)
		{
			return 10.0;
		}
		else
		{
			return 0.0;
		}
	}

	void print() const override
	{
		std::cout << "\nTitle: " << title <<
			"\nCreator: " << creator <<
			"\nYear: " << year <<
			"\nDuration (minutes): " << duration_minutes <<
			"\nRating (Thumbs Up/Down): " << thumb_rating_to_string(rating) << std::endl;
	}
};