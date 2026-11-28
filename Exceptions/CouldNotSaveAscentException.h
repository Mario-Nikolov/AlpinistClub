#ifndef ALPINISTCLUB_COULDNOTSAVEASCENTEXCEPTION_H
#define ALPINISTCLUB_COULDNOTSAVEASCENTEXCEPTION_H
#include <stdexcept>

class CouldNotSaveAscentException : public std::runtime_error {
    public:
    CouldNotSaveAscentException():
    std::runtime_error("Could not save ascent! ") {};
};
#endif //ALPINISTCLUB_COULDNOTSAVEASCENTEXCEPTION_H
