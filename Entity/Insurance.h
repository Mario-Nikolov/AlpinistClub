#pragma once

#include <string>

class Insurance {
    int insuranceId;
    std::string startDate;
    std::string expiryDate;

public:
    Insurance() = default;

    Insurance(int insuranceId,
              std::string startDate,
              std::string expiryDate);

    int getInsuranceId() const;
    std::string getStartDate() const;
    std::string getExpiryDate() const;

    bool isValid(const std::string& climbingDate) const;
};
