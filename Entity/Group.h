#pragma once

#include <set>
#include "Climber.h"

class Group {
    Climber leader;
    std::set<Climber> climbers;

public:
    Group();

    Group(Climber leader, std::set<Climber> climbers);

    ~Group();

    Climber getLeader() const;
    std::set<Climber> getClimbers() const;
};
