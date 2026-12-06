#pragma once
#include <string>
#include "media.h"

template <typename RatingT>
class ratedmedia : public media
{
protected:
	std::string title;
	std::string creator;
	int year = 0;
	double duration_minutes = 0.0;
	RatingT rating{};

public:
	ratedmedia(const std::string& title, const std::string& creator, int year, double duration_minutes, RatingT rating)
		: title(title),
		creator(creator),
		year(year),
		duration_minutes(duration_minutes),
		rating(rating) {}

	std::string get_title() const override
	{
		return title;
	}

	std::string get_creator() const override
	{
		return creator;
	}

	int get_year() const override
	{
		return year;
	}

	RatingT get_rating() const
	{
		return rating;
	}

	double get_duration() const {
		return duration_minutes;
	}

	void set_rating(const RatingT& new_rating)
	{
		rating = new_rating;
	}
};