#include "RouteRepository.h"
#include <fstream>
#include "CouldNotOpenFileException.h"
#include "CouldNotSaveRouteException.h"
#include <sstream>
#include "FileUtils.h"
#include "InvalidDifficultyException.h"

const std::vector<ClimbingRoute>&
RouteRepository::getRoutes() const {
    return routes;
}

const ClimbingRoute* RouteRepository::findRouteByName(
    const std::string& name) const {

    for (const ClimbingRoute& route : routes) {
        if (route.getName() == name) {
            return &route;
        }
    }

    return nullptr;
}

void RouteRepository::addRoute(const ClimbingRoute& route) {
    std::ofstream file("routes.csv", std::ios::app);

    if (!file.is_open()) {
        throw CouldNotOpenFileException("routes.csv");
    }

    file << route.getName() << ","
         << route.getMountain() << ","
         << route.getAltitude() << ","
         << route.getDifficulty() << ","
         << route.getEstimatedDuration() << ","
         << route.getRegion();

    for (const std::string& item : route.getRequiredEquipment()) {
        file << "," << item;
    }

    file << "\n";
    file.flush();

    if (!file) {
        throw CouldNotSaveRouteException();
    }

    routes.push_back(route);
}

void RouteRepository::loadFromFile() {
    routes.clear();

    std::ifstream routesFile("routes.csv");
    std::string line;

    if (routesFile.is_open()) {
        while (std::getline(routesFile, line)) {
            if (line.empty()) {
                continue;
            }

            std::stringstream ss(line);

            std::string name = readField(ss, ',');
            std::string mountain = readField(ss, ',');
            int altitude = std::stoi(readField(ss, ','));
            int difficulty = std::stoi(readField(ss, ','));
            double duration = std::stod(readField(ss, ','));
            std::string region = readField(ss, ',');

            if (difficulty < 1 || difficulty > 12) {
                throw InvalidDifficultyException();
            }

            std::vector<std::string> equipment;
            std::string item;

            while (std::getline(ss, item, ',')) {
                if (!item.empty()) {
                    equipment.push_back(item);
                }
            }

            routes.emplace_back(
                name,
                mountain,
                altitude,
                static_cast<Difficulty>(difficulty),
                duration,
                equipment,
                region
            );
        }
    }
}