#include "ConsoleUI.h"
#include <iostream>
#include "InputUtils.h"

ConsoleUI::ConsoleUI(ClubManager& clubManager)
    : clubManager(clubManager) {}

void ConsoleUI::printClimber(const Climber& climber) const {
    std::cout << "ID: " << climber.getClimberId() << "\n"
              << "Name: " << climber.getFullName() << "\n"
              << "Experience: " << climber.getExperience() << "\n"
              << "Insurance ID: " << climber.getInsuranceId() << "\n"
              << "Insurance start date: "
              << clubManager.checkInsurance(climber.getInsuranceId()).getStartDate() << "\n"
              << "Insurance expiry date: "
              << clubManager.checkInsurance(climber.getInsuranceId()).getExpiryDate() << "\n"
              << "------------------------\n";
}

void ConsoleUI::printClimbers() const {
    if (clubManager.getClimbers().empty()) {
        std::cout << "No climbers found!\n";
        return;
    }

    for (const Climber& climber : clubManager.getClimbers()) {
        printClimber(climber);
    }
}

void ConsoleUI::printRoute(const ClimbingRoute& route) const {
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

void ConsoleUI::printRoutes() const {
    if (clubManager.getRoutes().empty()) {
        std::cout << "No routes found!\n";
        return;
    }

    for (const ClimbingRoute& route : clubManager.getRoutes()) {
        printRoute(route);
    }
}

void ConsoleUI::printAscentById(int id) const {
    const AscentLog* ascent = clubManager.findAscentById(id);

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

void ConsoleUI::showClimberInfo(const Climber& climber) const {
    if (clubManager.getClimbers().empty()) {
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

void ConsoleUI::printMenu() const {
    std::cout << "\n========================================\n";
    std::cout << "          ALPINIST CLUB MANAGER\n";
    std::cout << "========================================\n\n";

    std::cout << "1. Add climbing route\n";
    std::cout << "2. Add climber\n";
    std::cout << "3. Register climb\n";
    std::cout << "4. Show all routes\n";
    std::cout << "5. Show all climbers\n";
    std::cout << "6. Show climber info\n";
    std::cout << "7. Filter routes by difficulty\n";
    std::cout << "8. Filter routes by mountain\n";
    std::cout << "0. Exit\n";

    std::cout << "\n========================================\n";
}

void ConsoleUI::addRouteUI() {
    std::cout << "\n========== ADD ROUTE ==========\n";

    std::string name = readText("Peak name: ");
    std::string mountain = readText("Mountain: ");
    int altitude = readInt("Altitude (m): ", 1, 9000);
    int difficulty = readInt("Difficulty (1-12): ", 1, 12);
    double duration = readDouble("Duration (hours): ", 0.1, 1000);
    std::string region = readText("Region: ");

    int equipmentCount = readInt("Number of equipment items: ", 0, 100);

    std::vector<std::string> equipment;

    for (int i = 0; i < equipmentCount; i++) {
        std::string item = readText(
            "Equipment " + std::to_string(i + 1) + ": "
        );

        equipment.push_back(item);
    }

    ClimbingRoute route(
        name,
        mountain,
        altitude,
        static_cast<Difficulty>(difficulty),
        duration,
        equipment,
        region
    );

    clubManager.addRoute(route);
    std::cout << "The route " << route.getName()
              << " was saved!" << std::endl;
}

void ConsoleUI::addClimberUI(){
    std::cout << "\n========== ADD CLIMBER ==========\n";

    int id;

    while (true) {
        id = readInt("Climber ID: ", 1, 1000000);

        bool exists = false;

        for (const Climber& climber : clubManager.getClimbers()) {
            if (climber.getClimberId() == id) {
                exists = true;
                break;
            }
        }

        if (exists) {
            std::cout << "Error: Climber ID already exists!\n";
            std::cout << "Please enter another ID.\n\n";
            continue;
        }

        break;
    }

    std::string name = readText("Full name: ");

    std::cout << "\nExperience levels:\n";
    std::cout << "1. Beginner\n";
    std::cout << "2. Intermediate\n";
    std::cout << "3. Advanced\n";
    std::cout << "4. Expert\n";

    int experience = readInt("Experience: ", 1, 4);
    int insuranceId = readInt("Insurance ID: ", 1, 2000000000);
    std::string startingDate = readDate("Starting date: (DD-MM-YYYY)");
    std::string endingDate = readDate("Ending date: (DD-MM-YYYY)");

    Climber climber(
        id,
        name,
        static_cast<Experience>(experience),
        insuranceId,
        {}
    );

    Insurance insurance(insuranceId,startingDate,endingDate);

    clubManager.addClimber(climber);
    clubManager.addInsurance(insurance);

    std::cout << "The climber was saved!" << std::endl;
}

void ConsoleUI::showRoutesUI() {
    std::cout << "\n========== ALL ROUTES ==========\n";
    printRoutes();
}

void ConsoleUI::showClimbersUI() {
    std::cout << "\n========== ALL CLIMBERS ==========\n";
    printClimbers();
}

void ConsoleUI::filterByMountainUI() {
    std::string mountain = readText("Enter mountain: ");

    std::vector<ClimbingRoute> routes =
        clubManager.filterByMountain(mountain);

    if (routes.empty()) {
        std::cout << "No routes found!\n";
        return;
    }

    for (const ClimbingRoute& route : routes) {
        printRoute(route);
    }
}

void ConsoleUI::filterByDifficultyUI() {
    int difficulty = readInt("Difficulty (1-12): ", 1, 12);

    std::vector<ClimbingRoute> routes =
        clubManager.filterByDifficulty(
            static_cast<Difficulty>(difficulty)
        );

    if (routes.empty()) {
        std::cout << "No routes found!\n";
        return;
    }

    for (const ClimbingRoute& route : routes) {
        printRoute(route);
    }
}

void ConsoleUI::registerClimbUI() {
    std::cout << "\n========== REGISTER CLIMB ==========\n";

    const std::vector<ClimbingRoute>& routes = clubManager.getRoutes();
    const std::vector<Climber>& climbers = clubManager.getClimbers();

    if (routes.empty() || climbers.empty()) {
        std::cout << "Routes or climbers are missing!\n";
        return;
    }

    std::cout << "\nAvailable routes:\n";

    for (size_t i = 0; i < routes.size(); i++) {
        std::cout << i + 1 << ". "
                  << routes[i].getName()
                  << " - UIAA "
                  << routes[i].getDifficulty() << "\n";
    }

    int routeChoice = readInt(
        "\nSelect route: ",
        1,
        static_cast<int>(routes.size())
    );

    std::cout << "\nAvailable climbers:\n";

    for (const Climber& climber : climbers) {
        std::cout << climber.getClimberId() << ". "
                  << climber.getFullName() << "\n";
    }

    const Climber* selectedClimber = nullptr;

    while (selectedClimber == nullptr) {
        int climberId = readInt(
            "\nEnter climber ID: ",
            1,
            1000000
        );

        for (const Climber& climber : climbers) {
            if (climber.getClimberId() == climberId) {
                selectedClimber = &climber;
                break;
            }
        }

        if (selectedClimber == nullptr) {
            std::cout << "Error: Climber not found!\n";
            std::cout << "Please try again.\n";
        }
    }

    const ClimbingRoute& selectedRoute = routes[routeChoice - 1];

    if (!clubManager.checkExperience(
            selectedClimber->getExperience(),
            selectedRoute.getDifficulty())) {
        throw std::runtime_error("Insufficient experience!");
            }

    std::string date = readDate("Date (DD-MM-YYYY): ");

    std::cout << "Weather conditions:\n";
    std::cout << "1. Sunny\n";
    std::cout << "2. Cloudy\n";
    std::cout << "3. Rainy\n";
    std::cout << "4. Snowy\n";
    std::cout << "5. Windy\n";
    std::cout << "6. Foggy\n";

    int weatherInput = readInt("Choose: ", 1, 6);

    WeatherConditions weather =
        static_cast<WeatherConditions>(weatherInput - 1);

    int membersCount = readInt(
        "Number of additional climbers: ",
        0,
        static_cast<int>(climbers.size()) - 1
    );

    std::vector<int> memberIds;

    for (int i = 0; i < membersCount; i++) {
        int climberId = readInt("Climber ID: ", 1, 1000000);

        memberIds.push_back(climberId);
    }

    clubManager.registerClimb(
        selectedRoute,
        *selectedClimber,
        date,
        weather,
        memberIds
    );

    std::cout << "Ascent registered successfully!\n";
}

void ConsoleUI::showClimberInfoUI() {
    std::cout << "\n========== SHOW CLIMBER'S INFO ==========\n";

    int id = readInt("Enter id number: ", 1, 1000000);

    const Climber* climber = clubManager.findClimberById(id);

    if (climber == nullptr) {
        std::cout << "Climber not found!\n";
        return;
    }

    showClimberInfo(*climber);
}

void ConsoleUI::run() {
    int choice;

    do {
        printMenu();

        choice = readInt("Enter your choice: ", 0, 8);

        try {
            switch (choice) {
                case 1:
                    addRouteUI();
                    break;

                case 2:
                    addClimberUI();
                    break;

                case 3:
                    registerClimbUI();
                    break;

                case 4:
                    showRoutesUI();
                    break;

                case 5:
                    showClimbersUI();
                    break;

                case 6:
                    showClimberInfoUI();
                    break;

                case 7:
                    filterByDifficultyUI();
                    break;

                case 8:
                    filterByMountainUI();
                    break;

                case 0:
                    std::cout << "Exiting...\n";
                    break;
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }

    } while (choice != 0);
}