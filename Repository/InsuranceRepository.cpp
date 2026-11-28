#include "InsuranceRepository.h"
#include <fstream>
#include "InsuranceAlreadyExistsException.h"
#include "CouldNotOpenFileException.h"
#include "CouldNotSaveInsuranceException.h"
#include <sstream>
#include "FileUtils.h"
#include "InvalidInsuranceDataException.h"
#include "DuplicateInsuranceIdInFileException.h"

const std::vector<Insurance>&
InsuranceRepository::getInsurances() const {
    return insurances;
}

const Insurance* InsuranceRepository::findInsuranceById(
    int insuranceId) const {

    for (const Insurance& insurance : insurances) {
        if (insurance.getInsuranceId() == insuranceId) {
            return &insurance;
        }
    }

    return nullptr;
}

void InsuranceRepository::addInsurance(const Insurance& insurance) {
    for (const Insurance& existing : insurances) {
        if (existing.getInsuranceId() == insurance.getInsuranceId()) {
            throw InsuranceAlreadyExistsException();
        }
    }

    std::ofstream file("insurances.csv", std::ios::app);

    if (!file.is_open()) {
        throw CouldNotOpenFileException("insurances.csv");
    }

    file << insurance.getInsuranceId() << ","
         << insurance.getStartDate() << ","
         << insurance.getExpiryDate() << "\n";

    file.flush();

    if (!file) {
        throw CouldNotSaveInsuranceException();
    }

    insurances.push_back(insurance);
}

void InsuranceRepository::loadFromFile() {
    insurances.clear();

    std::ifstream insuranceFile("insurances.csv");
    std::string line;

    if (insuranceFile.is_open()) {
        while (std::getline(insuranceFile, line)) {
            if (line.empty()) {
                continue;
            }

            std::stringstream ss(line);

            std::string id = readField(ss, ',');
            std::string startDate = readField(ss, ',');

            std::string expiryDate;

            if (!std::getline(ss, expiryDate, ',') || expiryDate.empty()) {
                throw InvalidInsuranceDataException();
            }

            Insurance insurance(
                std::stoi(id),
                startDate,
                expiryDate
            );

            for (const Insurance& existing : insurances) {
                if (existing.getInsuranceId() == insurance.getInsuranceId()) {
                    throw DuplicateInsuranceIdInFileException();
                }
            }

            insurances.push_back(insurance);
        }
    }
}