#pragma once

#include <string>
#include <vector>

namespace serialize_data {

void openDataFromFile(const std::string& filename, double& r1, double& r2,
    std::vector<double>& energies, std::vector<double>& n1, std::vector<double>& n2);

void saveDataToFile(const std::string& filename, const std::vector<double>& energies,
    const std::vector<double>& n1, const std::vector<double>& n2, double r1, double r2);

void saveEfdToFile(const std::string& filename, const std::vector<double>& energies, const std::vector<double>& efd);

void sortAndCheck(std::vector<double>& energies, std::vector<double>& efd);

} // namespace serialize_data
