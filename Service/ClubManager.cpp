#include "ClubManager.h"
#include <fstream>

#include "../Exceptions/ClimberIdAlreadyExistsException.h"
#include "../Exceptions/InsufficientExperienceException.h"
#include "../Exceptions/InsuranceNotFoundException.h"
#include "../Exceptions/InvalidInsuranceException.h"

ClubManager::ClubManager() = default;

ClubManager::ClubManager(
    const RouteRepository& routeRepository,
    const ClimberRepository& climberRepository,
    const AscentRepository& ascentRepository,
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
const std::vector<ClimbingRoute>& ClubManager::getRoutes() const {
    return routeRepository.getRoutes();
}

const std::deque<AscentLog>& ClubManager::getStoredAscents() const {
    return ascentRepository.getStoredAscents();
}
    
bool ClubManager::ascentExists(int id) const {
    return ascentRepository.ascentExists(id);
}

void ClubManager::addRoute(const ClimbingRoute& route) {
    routeRepository.addRoute(route);
}

void ClubManager::addClimber(const Climber& climber) {
    climberRepository.addClimber(climber);
}

void ClubManager::addInsurance(const Insurance& insurance) {
    insuranceRepository.addInsurance(insurance);
}

void ClubManager::loadData() {
    std::string line;

    routeRepository.loadFromFile();

    climberRepository.loadFromFile();

    insuranceRepository.loadFromFile();

    ascentRepository.loadFromFile(routeRepository,climberRepository);
}

const Climber* ClubManager::findClimberById(int id) const {
    return climberRepository.findClimberById(id);
}

const AscentLog* ClubManager::findAscentById(int id) const {
    for (const AscentLog& ascent : ascentRepository.getStoredAscents()) {
        if (ascent.getId() == id) {
            return &ascent;
        }
    }

    return nullptr;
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
    const Climber& climber,
    const std::string& date,
    WeatherConditions weather,
    const std::vector<int>& memberIds) {

    if (!checkExperience(
            climber.getExperience(),
            route.getDifficulty())) {
        throw InsufficientExperienceException();
            }

    if (!checkInsurance(climber.getInsuranceId(), date)) {
        throw InvalidInsuranceException();
    }

    AscentLog ascentLog;

    ascentLog.setDate(date);
    ascentLog.setClimbingRoute(route);
    ascentLog.setWeatherConditions(weather);

    std::set<Climber> groupClimbers;
    groupClimbers.insert(climber);

    for (int climberId : memberIds) {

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

    for (const AscentLog& ascent :
         ascentRepository.getStoredAscents()) {

        if (ascent.getId() >= id) {
            id = ascent.getId() + 1;
        }
         }

    ascentLog.setId(id);

    ascentRepository.addAscent(ascentLog);

    for (const Climber& member : groupClimbers) {
        climberRepository.addAscentToClimber(
            member.getClimberId(), id
        );
    }

    saveClimbersToFile();
}

std::vector<ClimbingRoute> ClubManager::filterByMountain(
    const std::string& mountain) const {

    std::vector<ClimbingRoute> result;

    for (const ClimbingRoute& route : routeRepository.getRoutes()) {
        if (route.getMountain() == mountain) {
            result.push_back(route);
        }
    }

    return result;
}

std::vector<ClimbingRoute> ClubManager::filterByDifficulty(
    Difficulty difficulty) const {

    std::vector<ClimbingRoute> result;

    for (const ClimbingRoute& route : routeRepository.getRoutes()) {
        if (route.getDifficulty() == difficulty) {
            result.push_back(route);
        }
    }

    return result;
}

