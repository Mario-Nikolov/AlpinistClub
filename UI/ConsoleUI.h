#pragma once

#include "ClubManager.h"

class ConsoleUI {
    ClubManager& clubManager;

public:
    explicit ConsoleUI(ClubManager& clubManager);

    void printClimber(const Climber& climber) const;

    void printClimbers() const;

    void printRoute(const ClimbingRoute& route) const;

    void printRoutes() const;

    void printAscentById(int id) const;

    void showClimberInfo(const Climber& climber) const;

    void printMenu() const;

    void addRouteUI();

    void addClimberUI();

    void showRoutesUI();

    void showClimbersUI();

    void filterByMountainUI();

    void filterByDifficultyUI();

    void registerClimbUI();

    void showClimberInfoUI();

    void run();
};