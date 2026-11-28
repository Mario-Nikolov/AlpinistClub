#include "ClubManager.h"
#include <iostream>
#include <fstream>
#include <sstream>

#include "Exceptions/ClimberIdAlreadyExistsException.h"
#include "Exceptions/CouldNotOpenFileException.h"
#include "Exceptions/InsufficientExperienceException.h"
#include "Exceptions/InsuranceNotFoundException.h"
#include "Exceptions/InvalidInsuranceException.h"
#include "Exceptions/InvalidWeatherException.h"
#include "FileUtils.h"

ClubManager::ClubManager() = default;

ClubManager::ClubManager(
    const RouteRepository& routeRepository,
    const ClimberRepository& climberRepository,
    const AscentRepository ascentRepository,
    const InsuranceRepository& insuranceRepository
    ):
    routeRepository(routeRepository),
    climberRepository(climberRepository),
    ascentRepository(ascentRepository),
    insuranceRepository(insuranceRepository){}

const std::vector<Climber>& ClubManager::getClimbers() const {
    return climberRepository.getClimbers();
}

const std::vector<Insurance>& ClubManager::getInsurances() const {
    return insuranceRepository.getInsurances();
}

const std::deque<AscentLog>& ClubManager::getStoredAscents() const {
    return ascentRepository.getStoredAscents();
}

bool ClubManager::ascentExists(int id) const {
    return ascentRepository.ascentExists(id);
}

void ClubManager::addRoute(const ClimbingRoute& route) {
    routeRepository.addRoute(route);

    std::cout << "The route " << route.getName()
              << " was saved!" << std::endl;
}

void ClubManager::addClimber(const Climber& climber) {
    climberRepository.addClimber(climber);

    std::cout << "The climber was saved!" << std::endl;
}

void ClubManager::addInsurance(const Insurance& insurance) {
    insuranceRepository.addInsurance(insurance);

    std::cout << "The insurance was saved!" << std::endl;
}

void ClubManager::loadData() {
    std::string line;

    routeRepository.loadFromFile();

    climberRepository.loadFromFile();

    insuranceRepository.loadFromFile();

    ascentRepository.loadFromFile(routeRepository,climberRepository);
}

void ClubManager::printClimber( const Climber& climber) const {
    std::cout << "ID: " << climber.getClimberId() << "\n"
                  << "Name: " << climber.getFullName() << "\n"
                  << "Experience: " << climber.getExperience() << "\n"
                  << "Insurance ID: " << climber.getInsuranceId() << "\n"
                  << "Insurance start date: " << checkInsurance(climber.getInsuranceId()).getStartDate() << "\n"
                  << "Insurance expiry date: " << checkInsurance(climber.getInsuranceId()).getExpiryDate() << "\n"
                  << "------------------------\n";
}

void ClubManager::printClimbers() const {
    if (climberRepository.getClimbers().empty()) {
        std::cout << "No climbers found!\n";
        return;
    }

    for (const Climber& climber : climberRepository.getClimbers()) {
        printClimber(climber);
    }
}

void ClubManager::printRoute( const ClimbingRoute& route) const {
    std::cout << "\nPeak: " << route.getName() << "\n";
    std::cout << "Mountain: " << route.getMountain() << "\n";
    std::cout << "Altitude: " << route.getAltitude() << " m\n";
    std::cout << "Difficulty: UIAA " << route.getDifficulty() << "\n";
    std::cout << "Duration: " << route.getEstimatedDuration() << " hours\n";
    std::cout << "Region: " << route.getRegion() << "\n";
    std::cout << "Equipment: ";

    std::vector<std::string> equipment = route.getRequiredEquipment();

    if (equipment.empty()) {
        std::cout << "None";
    }

    for (size_t i = 0; i < equipment.size(); i++) {
        std::cout << equipment[i];

        if (i + 1 < equipment.size()) {
            std::cout << ", ";
        }
    }

    std::cout << "\n----------------------------------------\n";
}
void ClubManager::printRoutes() const {
    if (routeRepository.getRoutes().empty()) {
        std::cout << "No routes found!\n";
        return;
    }

    for (const ClimbingRoute& route : routeRepository.getRoutes()) {
        printRoute(route);
    }
}

const Climber* ClubManager::findClimberById(int id) const {
    return climberRepository.findClimberById(id);
}

void ClubManager::printAscentById(int id) const {
    const AscentLog* ascent = findAscentById(id);

    if (ascent == nullptr) {
        std::cout << "Ascent with ID " << id << " not found!\n";
        return;
    }

    std::cout << "Ascent ID: " << ascent->getId() << "\n";
    std::cout << "Date: " << ascent->getDate() << "\n";
    std::cout << "Route: " << ascent->getClimbingRoute().getName() << "\n";
    std::cout << "Mountain: " << ascent->getClimbingRoute().getMountain() << "\n";
    std::cout << "Weather: " << ascent->getWeatherConditions() << "\n";

    Group group = ascent->getGroup();

    std::cout << "Group leader: "
              << group.getLeader().getFullName() << "\n";

    std::cout << "Group members:\n";

    for (const Climber& member : group.getClimbers()) {
        std::cout << " - " << member.getFullName() << "\n";
    }

    std::cout << "-------------------------\n";
}

const AscentLog* ClubManager::findAscentById(int id) const {
    for (const AscentLog& ascent : ascentRepository.getStoredAscents()) {
        if (ascent.getId() == id) {
            return &ascent;
        }
    }

    return nullptr;
}

void ClubManager::showClimberInfo(const Climber& climber) const {
    if (climberRepository.getClimbers().empty()) {
        std::cout << "No climbers found!\n";
        return;
    }

    printClimber(climber);

    if (climber.getAscentLogsIds().empty()) {
        std::cout << "No ascents found!\n";
        return;
    }

    std::cout << "\n======== Ascents ========\n";

    for (int ascentId : climber.getAscentLogsIds()) {
        printAscentById(ascentId);
    }
}
bool ClubManager::checkExperience(
    Experience experience,
    Difficulty difficulty) const {

    if ((experience == BEGINNER && difficulty <= UIAA_III) ||
        (experience == INTERMEDIATE && difficulty <= UIAA_VI) ||
        (experience == ADVANCED && difficulty <= UIAA_IX) ||
        (experience == EXPERT && difficulty <= UIAA_XII)) {
        return true;
    }

    return false;
}

bool ClubManager::checkInsurance(
    int insuranceId,
    const std::string& climbingDate) const {

    const Insurance* insurance =
        insuranceRepository.findInsuranceById(insuranceId);

    if (insurance == nullptr) {
        return false;
    }

    return insurance->isValid(climbingDate);
}

const ClimbingRoute* ClubManager::findRouteByName(
    const std::string& name) const {

    return routeRepository.findRouteByName(name);
}

Insurance ClubManager::checkInsurance(int insuranceId) const {
    const Insurance* insurance =
        insuranceRepository.findInsuranceById(insuranceId);

    if (insurance == nullptr) {
        throw InsuranceNotFoundException();
    }

    return *insurance;
}

void ClubManager::saveClimbersToFile() const {
    climberRepository.saveClimbersToFile();
}

void ClubManager::registerClimb(
    const ClimbingRoute& route,
    const Climber& climber) {

    if (!checkExperience(
            climber.getExperience(),
            route.getDifficulty())) {
        throw InsufficientExperienceException();
    }

    std::string date;

    std::cout << "Date (DD-MM-YYYY): ";
    std::cin >> date;

    if (!checkInsurance(climber.getInsuranceId(), date)) {
        throw InvalidInsuranceException();
    }

    AscentLog ascentLog;
    ascentLog.setDate(date);
    ascentLog.setClimbingRoute(route);

    int weatherInput;

    std::cout << "Weather conditions:\n";
    std::cout << "1. Sunny\n";
    std::cout << "2. Cloudy\n";
    std::cout << "3. Rainy\n";
    std::cout << "4. Snowy\n";
    std::cout << "5. Windy\n";
    std::cout << "6. Foggy\n";

    std::cout << "Choose: ";
    std::cin >> weatherInput;

    if (!std::cin || weatherInput < 1 || weatherInput > 6) {
        throw InvalidWeatherException();
    }

    WeatherConditions weather =
        static_cast<WeatherConditions>(weatherInput - 1);

    ascentLog.setWeatherConditions(weather);

    std::set<Climber> groupClimbers;
    groupClimbers.insert(climber);

    int membersCount;

    std::cout << "Number of additional climbers: ";
    std::cin >> membersCount;

    if (!std::cin || membersCount < 0) {
        throw std::runtime_error("Invalid members count");
    }

    for (int i = 0; i < membersCount; i++) {

        int climberId;

        std::cout << "Climber ID: ";
        std::cin >> climberId;

        if (!std::cin) {
            throw std::runtime_error("Invalid climber ID");
        }

        const Climber* member = findClimberById(climberId);

        if (member == nullptr) {
            throw std::runtime_error("Climber not found");
        }

        if (!checkExperience(
                member->getExperience(),
                route.getDifficulty())) {
            throw InsufficientExperienceException();
        }

        if (!checkInsurance(member->getInsuranceId(), date)) {
            throw InvalidInsuranceException();
        }

        if (!groupClimbers.insert(*member).second) {
            throw std::runtime_error("Duplicate climber");
        }
    }

    Group group(climber, groupClimbers);

    ascentLog.setGroup(group);

    int id = 1;

    for (const AscentLog& ascent : ascentRepository.getStoredAscents()) {
        if (ascent.getId() >= id) {
            id = ascent.getId() + 1;
        }
    }

    ascentLog.setId(id);

    ascentRepository.addAscent(ascentLog);

    saveClimbersToFile();

    std::cout << "Ascent registered successfully!\n";
}

