#pragma once

#include <vector>


std::vector<double> calculateDetectorEffectiveCenter(
    const std::vector<double>& energies, const std::vector<double>& n1,
    const std::vector<double>& n2, double r1, double r2);
