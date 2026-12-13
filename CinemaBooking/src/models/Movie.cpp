#include "models/Movie.h"
#include <stdexcept>
#include <utility>

Movie::Movie(int id, std::string title, std::string genre, int durationMinutes)
    : id_(id), title_(std::move(title)), genre_(std::move(genre)),
      durationMinutes_(durationMinutes) {
    if (id_ <= 0 || title_.empty() || genre_.empty() || durationMinutes_ <= 0) {
        throw std::invalid_argument("Invalid movie data");
    }
}

int Movie::getId() const { return id_; }
const std::string& Movie::getTitle() const { return title_; }
const std::string& Movie::getGenre() const { return genre_; }
int Movie::getDurationMinutes() const { return durationMinutes_; }
