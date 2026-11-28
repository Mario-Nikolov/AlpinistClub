#pragma once

#include <string>

std::string readText(const std::string& message);

std::string readDate(const std::string& message);

int readInt(const std::string& message, int min, int max);

double readDouble(const std::string& message, double min, double max);