#pragma once
#include <string>

class media
{
private:
	std::string item_type;
	std::string title;
	std::string creator;
	std::string album;
	int year;
	double duration;
	double rating;
	std::string show_title;
	int season_number;
	int episode_number;

public:
	media();
	media(const std::string& item_type, const std::string& title, const std::string& creator, const std::string& album,
		int year, double duration, double rating, const std::string& show_title, int season_number, int episode_number);

	std::string get_item_type() const;
	std::string get_title() const;
	std::string get_creator() const;
	std::string get_album() const;
	int get_year() const;
	double get_duration() const;
	double get_rating() const;
	std::string get_show_title() const;
	int get_season_number() const;
	int get_episode_number() const;

	void set_item_type(const std::string& item_type);
	void set_title(const std::string& title);
	void set_creator(const std::string& creator);
	void set_album(const std::string& album);
	void set_year(int year);
	void set_duration(double duration);
	void set_rating(double rating);
	void set_show_title(const std::string& show_title);
	void set_season_number(int season_number);
	void set_episode_number(int episode_number);

	void print() const;
};