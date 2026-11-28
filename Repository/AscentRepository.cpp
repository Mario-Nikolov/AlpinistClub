#include "AscentRepository.h"
#include <fstream>
#include <stdexcept>
#include "CouldNotOpenFileException.h"
#include <sstream>

#include "CouldNotSaveAscentException.h"
#include "FileUtils.h"
#include "InvalidWeatherException.h"

const std::deque<AscentLog>&
AscentRepository::getStoredAscents() const {
    return storedAscents;
}

const AscentLog* AscentRepository::findAscentById(int id) const {
    for (const AscentLog& ascent : storedAscents) {
        if (ascent.getId() == id) {
            return &ascent;
        }
    }

    return nullptr;
}

bool AscentRepository::ascentExists(int id) const {
    for (const AscentLog& ascent : storedAscents) {
        if (ascent.getId() == id) {
            return true;
        }
    }

    return false;
}

void AscentRepository::addAscent(const AscentLog& ascentLog) {
    std::ofstream file("ascents.csv", std::ios::app);

    if (!file.is_open()) {
        throw CouldNotOpenFileException("ascents.csv");
    }

    Group group = ascentLog.getGroup();

    file << ascentLog.getId() << ","
         << ascentLog.getDate() << ","
         << ascentLog.getClimbingRoute().getName() << ","
         << static_cast<int>(ascentLog.getWeatherConditions()) << ","
         << group.getLeader().getClimberId();

    for (const Climber& member : group.getClimbers()) {
        file << "," << member.getClimberId();
    }

    file << "\n";
    file.close();

    if (!file) {
        throw CouldNotSaveAscentException();
    }

    storedAscents.push_back(ascentLog);
}

void AscentRepository::loadFromFile(
    const RouteRepository& routeRepository,
    const ClimberRepository& climberRepository) {

    storedAscents.clear();

    std::ifstream ascentsFile("ascents.csv");
    std::string line;

    if (ascentsFile.is_open()) {
        while (std::getline(ascentsFile, line)) {

            if (line.empty()) {
                continue;
            }

            std::stringstream ss(line);

            int id = std::stoi(readField(ss, ','));

            std::string date = readField(ss, ',');

            std::string routeName = readField(ss, ',');

            const ClimbingRoute* route =
                routeRepository.findRouteByName(routeName);

            if (route == nullptr) {
                throw std::runtime_error("Route not found");
            }

            int weather = std::stoi(readField(ss, ','));

            if (weather < 0 || weather > 5) {
                throw InvalidWeatherException();
            }

            WeatherConditions weatherConditions =
                static_cast<WeatherConditions>(weather);

            int leaderId = std::stoi(readField(ss, ','));

            const Climber* leader =
                climberRepository.findClimberById(leaderId);

            if (leader == nullptr) {
                throw std::runtime_error("Leader not found");
            }

            std::string climberData;

            std::set<Climber> groupClimbers;

            while (std::getline(ss, climberData, ',')) {

                if (climberData.empty()) {
                    continue;
                }

                int climberId = std::stoi(climberData);

                const Climber* climber =
                    climberRepository.findClimberById(climberId);

                if (climber == nullptr) {
                    throw std::runtime_error("Climber not found");
                }

                groupClimbers.insert(*climber);
            }

            Group group(*leader, groupClimbers);

            AscentLog ascentLog;

            ascentLog.setId(id);
            ascentLog.setDate(date);
            ascentLog.setClimbingRoute(*route);
            ascentLog.setWeatherConditions(weatherConditions);
            ascentLog.setGroup(group);

            storedAscents.push_back(ascentLog);
        }

        ascentsFile.close();
    }
}