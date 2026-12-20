#include "faultdiag/correlator.hpp"
#include <cassert>
#include <iostream>

int main() {
    const auto d_opt = faultdiag::FaultCorrelator::diagnose({"ONU-A", 0, 0, -28.0, 10.0});
    assert(d_opt.probable_root_cause == "OPTICAL_ATTENUATION_OR_CONNECTOR_FAULT");
    assert(d_opt.risk_score >= 0.45);
    assert(d_opt.json_report.find("\"onu_serial\":\"ONU-A\"") != std::string::npos);

    const auto batch = faultdiag::FaultCorrelator::diagnose_batch({
        {"ONU-B", 0, 0, -18.0, 20.0},
        {"ONU-C", 0, 4, -19.0, 15.0}
    });
    const std::string json_arr = faultdiag::FaultCorrelator::to_json_array(batch);
    assert(json_arr.front() == '[' && json_arr.back() == ']');

    std::cout << "All fault correlator CSV & JSON tests passed!" << std::endl;
    return 0;
}
