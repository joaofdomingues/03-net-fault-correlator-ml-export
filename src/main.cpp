#include "faultdiag/correlator.hpp"
#include <iostream>
#include <vector>

int main() {
    const std::vector<faultdiag::LinkWindowMetrics> batch = {
        {"ONU-101", 0, 0, -18.4, 30.0},
        {"ONU-102", 1, 0, -27.5, 20.0},
        {"ONU-103", 0, 4, -19.1, 15.0},
        {"ONU-104", 5, 0, -20.0, 40.0},
        {"ONU-105", 0, 0, -19.5, 92.0},
    };

    const auto results = faultdiag::FaultCorrelator::diagnose_batch(batch);
    std::cout << "--- CSV ---" << std::endl;
    std::cout << faultdiag::FaultCorrelator::csv_header() << std::endl;
    for (const auto& d : results) {
        std::cout << d.ml_feature_csv_row << std::endl;
    }
    std::cout << "--- JSON ---" << std::endl;
    std::cout << faultdiag::FaultCorrelator::to_json_array(results) << std::endl;
    return 0;
}
