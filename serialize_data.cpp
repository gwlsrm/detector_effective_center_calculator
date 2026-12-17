#include "serialize_data.h"

#include <algorithm>
#include <fstream>
#include <numeric>
#include <stdexcept>


namespace {

void Require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

}

namespace serialize_data {

void openDataFromFile(const std::string& filename, double& r1, double& r2,
    std::vector<double>& energies, std::vector<double>& n1, std::vector<double>& n2)
{
    std::ifstream file(filename);
    if (!file.is_open()){
        throw std::runtime_error("Failed to open file " + filename);
    }
    file >> r1 >> r2;
    Require(r1 > 0 && r2 > 0, "r1 and r2 must be positive");
    double e, cnt1, cnt2;
    while (file >> e >> cnt1 >> cnt2){
        Require(e > 0 && cnt1 > 0 && cnt2 > 0, "energy, cnt1 and cnt2 must be positive");
        energies.push_back(e);
        n1.push_back(cnt1);
        n2.push_back(cnt2);
    }
    file.close();
}

void saveDataToFile(const std::string& filename, const std::vector<double>& energies, const std::vector<double>& n1, const std::vector<double>& n2, double r1, double r2) {
    std::ofstream file(filename);
    if (!file.is_open()){
        throw std::runtime_error("Failed to open file " + filename);
    }
    file << r1 << " " << r2 << '\n';
    for (size_t i = 0; i < energies.size(); ++i){
        file << energies[i] << " " << n1[i] << " " << n2[i] << '\n';
    }
    file.close();
}

void saveEfdToFile(const std::string& filename, const std::vector<double>& energies, const std::vector<double>& efd) {
    constexpr double KEV_TO_MEV = 0.001;
    std::ofstream file(filename);
    if (!file.is_open()){
        throw std::runtime_error("Failed to open file " + filename);
    }
    for (size_t i = 0; i < energies.size(); ++i){
        file << energies[i] * KEV_TO_MEV  << ", " << efd[i] << '\n';
    }
    file.close();
}

void sortByEnergy(std::vector<double>& energies, std::vector<double>& efd) {
    std::vector<double> energies_copy = energies;
    std::vector<double> efd_copy = efd;
    std::vector<size_t> indices(energies.size());
    std::iota(indices.begin(), indices.end(), 0);
    std::sort(indices.begin(), indices.end(), [&](size_t i, size_t j){return energies[i] < energies[j];});
    for (size_t i = 0; i < energies_copy.size(); ++i){
        energies[i] = energies_copy[indices[i]];
        efd[i] = efd_copy[indices[i]];
    }
}

void sortAndCheck(std::vector<double>& energies, std::vector<double>& efd) {
    Require(energies.size() == efd.size(), "energies and efd must have the same size");

    sortByEnergy(energies, efd);

    for (size_t i = 1; i < energies.size(); ++i) {
        Require(energies[i] > energies[i - 1], "table contains equal energies");
    }
}

} // namespace serialize_data
