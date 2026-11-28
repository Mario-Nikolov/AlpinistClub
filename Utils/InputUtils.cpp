#include "InputUtils.h"
#include "InputExceptions.h"


#include <iostream>
#include <sstream>
#include <stdexcept>
#include <cmath>

std::string readText(const std::string& message) {
    while (true) {
        try {
            std::string value;

            std::cout << message;

            if (!std::getline(std::cin, value)) {
                throw std::runtime_error("Input error!");
            }

            if (value.find_first_not_of(" \t") == std::string::npos) {
                throw EmptyFieldException();
            }

            if (value.find_first_of(",;|~") != std::string::npos) {
                throw InvalidCharacterException();
            }

            return value;
        }
        catch (const EmptyFieldException& e) {
            std::cout << "Error: " << e.what() << '\n';
        }
        catch (const InvalidCharacterException& e) {
            std::cout << "Error: " << e.what() << '\n';
        }
    }
}

std::string readDate(const std::string& message) {
    while (true) {
        std::string date = readText(message);

        try {
            if (date.size() != 10 ||
                date[2] != '-' || date[5] != '-') {
                throw InvalidDateFormatException();
                }

            int day = std::stoi(date.substr(0, 2));
            int month = std::stoi(date.substr(3, 2));
            int year = std::stoi(date.substr(6, 4));

            for (int i : {0, 1, 3, 4, 6, 7, 8, 9}) {
                if (date[i] < '0' || date[i] > '9') {
                    throw InvalidDateFormatException();
                }
            }

            bool leapYear = (year % 400 == 0) ||
                            (year % 4 == 0 && year % 100 != 0);

            int daysInMonth[] = {
                31, leapYear ? 29 : 28, 31, 30,
                31, 30, 31, 31, 30, 31, 30, 31
            };

            if (year < 1 || month < 1 || month > 12 ||
                day < 1 || day > daysInMonth[month - 1]) {
                throw InvalidCalendarDateException();
                }

            return date;

        } catch (const InvalidDateFormatException& e) {
            std::cout << "Error: " << e.what() << "\n";
            std::cout << "Please try again.\n\n";
        }
        catch (const InvalidCalendarDateException& e) {
            std::cout << "Error: " << e.what() << "\n";
            std::cout << "Please try again.\n\n";
        }
    }
}

int readInt(const std::string& message, int min, int max) {
    while (true) {
        try {
            std::string input = readText(message);
            std::stringstream ss(input);

            int value;
            char extra;

            if (!(ss >> value) || (ss >> extra)) {
                throw InvalidNumberException();
            }

            if (value < min || value > max) {
                throw ValueOutOfRangeException();
            }

            return value;

        } catch (const InvalidNumberException& e) {
            std::cout << "Error: " << e.what() << "\n";
            std::cout << "Please try again.\n\n";

        } catch (const ValueOutOfRangeException& e) {
            std::cout << "Error: " << e.what() << "\n";
            std::cout << "Allowed range: " << min
                      << " - " << max << "\n\n";
        }
    }
}

double readDouble(const std::string& message,
                  double min, double max) {

    while (true) {
        try {
            std::string input = readText(message);
            std::stringstream ss(input);

            double value;
            char extra;

            if (!(ss >> value) || (ss >> extra)) {
                throw InvalidNumberException();
            }

            if (!std::isfinite(value) || value < min || value > max) {
                throw ValueOutOfRangeException();
            }

            return value;

        } catch (const InvalidNumberException& e) {
            std::cout << "Error: " << e.what() << "\n";
            std::cout << "Please try again.\n\n";

        } catch (const ValueOutOfRangeException& e) {
            std::cout << "Error: " << e.what() << "\n";
            std::cout << "Allowed range: " << min
                      << " - " << max << "\n\n";
        }
    }
}