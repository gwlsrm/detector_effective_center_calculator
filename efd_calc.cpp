#include "efd_calc.h"

#include <cmath>
#include <stdexcept>


std::vector<double> calculateDetectorEffectiveCenter(
    const std::vector<double>& energies, const std::vector<double>& n1,
    const std::vector<double>& n2, double r1, double r2)
{
    // efd_i (E_i) = \frac{r_1 - r_2 \sqrt{n_{1i} / n_{2i}}}{\sqrt{n_{1i} / n_{2i}} - 1}
    if (energies.size() != n1.size() || energies.size() != n2.size()) {
        throw std::runtime_error("energies, n1 and n2 must have the same size");
    }
    std::vector<double> efd;
    efd.reserve(energies.size());
    for (size_t i = 0; i < energies.size(); ++i) {
        if (n1[i] == 0 || n2[i] == 0) {
            throw std::runtime_error("n1 or n2 is zero");
        }
        double sqrt_n1_to_n2 = std::sqrt(n1[i] / n2[i]);
        efd.push_back((r2 - r1 * sqrt_n1_to_n2) / (sqrt_n1_to_n2 - 1));
    }
    return efd;
}
