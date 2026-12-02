#pragma once
#include <string>

class media
{
public:
	virtual ~media() = default;
	virtual std::string get_type() const = 0;
	virtual std::string get_title() const = 0;
	virtual std::string get_creator() const = 0;
	virtual int get_year() const = 0;
	virtual double get_normal_rating() const = 0;
	virtual void print() const = 0;
};