#pragma once

#include <vector>
#include <string>
#include "ClimbingRoute.h"

class RouteRepository {
    std::vector<ClimbingRoute> routes;

public:
    RouteRepository() = default;

    void addRoute(const ClimbingRoute& route);

    const std::vector<ClimbingRoute>& getRoutes() const;

    const ClimbingRoute* findRouteByName(
        const std::string& name
    ) const;

    void loadFromFile();
};