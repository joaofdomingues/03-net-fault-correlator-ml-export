#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace faultdiag {

struct LinkWindowMetrics {
    std::string onu_serial;
    std::uint32_t link_flaps{0};
    std::uint32_t auth_failures{0};
    double rx_power_dbm{-19.0};
    double utilization_pct{25.0};
};

struct FaultDiagnosis {
    std::string onu_serial;
    std::string probable_root_cause;
    double risk_score{0.0};
    std::string ml_feature_csv_row;
    std::string json_report;
};

class FaultCorrelator {
public:
    [[nodiscard]] static FaultDiagnosis diagnose(const LinkWindowMetrics& m);
    [[nodiscard]] static std::vector<FaultDiagnosis> diagnose_batch(const std::vector<LinkWindowMetrics>& items);
    [[nodiscard]] static std::string csv_header();
    [[nodiscard]] static std::string to_json_array(const std::vector<FaultDiagnosis>& items);
};

} // namespace faultdiag
