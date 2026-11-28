#pragma once

#include <vector>
#include "Insurance.h"

class InsuranceRepository {
    std::vector<Insurance> insurances;

public:
    InsuranceRepository() = default;

    void addInsurance(const Insurance& insurance);

    const std::vector<Insurance>& getInsurances() const;

    const Insurance* findInsuranceById(int insuranceId) const;

    void loadFromFile();
};