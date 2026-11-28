#pragma once

#include <deque>
#include "AscentLog.h"
#include "ClimberRepository.h"
#include "RouteRepository.h"

class AscentRepository {
private:
    std::deque<AscentLog> storedAscents;

public:
    AscentRepository() = default;

    const std::deque<AscentLog>& getStoredAscents() const;

    const AscentLog* findAscentById(int id) const;

    bool ascentExists(int id) const;

    void addAscent(const AscentLog& ascentLog);

    void loadFromFile(
        const RouteRepository& routeRepository,
        const ClimberRepository& climberRepository
    );
};