#include <iostream>
#include "media.h"

media::media() {}
media::media(const std::string& item_type, const std::string& title, const std::string& creator, const std::string& album,
    int year, double duration, double rating, const std::string& show_title, int season_number, int episode_number)
    : item_type(item_type),
    title(title),
    creator(creator),
    album(album),
    year(year),
    duration(duration),
    rating(rating),
    show_title(show_title),
    season_number(season_number),
    episode_number(episode_number)
{ }

void media::print() const
{
    std::cout << "\nItem Type: " << item_type << '\n';
    std::cout << "Title: " << title << '\n';
    std::cout << "Creator: " << creator << '\n';
    std::cout << "Year: " << year << '\n';
    std::cout << "Duration: " << duration << " minutes\n";

    if (item_type == "Track")
    {
        std::cout << "Album: " << album << '\n';
        std::cout << "Rating: " << rating << "/5\n";
    }
    else if (item_type == "Audio Book")
    {
        std::cout << "Rating: " << (rating ? "Thumbs Up" : "Thumbs Down") << '\n';
    }
    else if (item_type == "TV Episode")
    {
        std::cout << "Show Title: " << show_title << '\n';
        std::cout << "Season: " << season_number << '\n';
        std::cout << "Episode: " << episode_number << '\n';
        std::cout << "Rating: " << rating << "/10\n";
    }
}