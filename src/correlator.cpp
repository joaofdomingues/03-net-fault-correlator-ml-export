#include "faultdiag/correlator.hpp"
#include <algorithm>
#include <iomanip>
#include <sstream>

namespace faultdiag {

std::string FaultCorrelator::csv_header() {
    return "onu_serial,link_flaps,auth_failures,rx_power_dbm,utilization_pct,risk_score,root_cause";
}

FaultDiagnosis FaultCorrelator::diagnose(const LinkWindowMetrics& m) {
    FaultDiagnosis diag;
    diag.onu_serial = m.onu_serial;

    double score = 0.05;
    if (m.rx_power_dbm < -26.0) {
        score += 0.45;
        diag.probable_root_cause = "OPTICAL_ATTENUATION_OR_CONNECTOR_FAULT";
    } else if (m.auth_failures >= 3) {
        score += 0.40;
        diag.probable_root_cause = "PON_AUTH_OR_PROVISIONING_MISMATCH";
    } else if (m.link_flaps >= 4) {
        score += 0.35;
        diag.probable_root_cause = "INTERFACE_FLAPPING_OR_POWER_INSTABILITY";
    } else if (m.utilization_pct >= 85.0) {
        score += 0.25;
        diag.probable_root_cause = "UPSTREAM_CONGESTION_DBA_PRESSURE";
    } else {
        diag.probable_root_cause = "NOMINAL";
    }

    diag.risk_score = std::clamp(score, 0.0, 1.0);

    std::ostringstream csv_oss;
    csv_oss << std::fixed << std::setprecision(2);
    csv_oss << m.onu_serial << ","
            << m.link_flaps << ","
            << m.auth_failures << ","
            << m.rx_power_dbm << ","
            << m.utilization_pct << ","
            << diag.risk_score << ","
            << diag.probable_root_cause;
    diag.ml_feature_csv_row = csv_oss.str();

    std::ostringstream json_oss;
    json_oss << std::fixed << std::setprecision(2);
    json_oss << "{\"onu_serial\":\"" << m.onu_serial << "\","
             << "\"link_flaps\":" << m.link_flaps << ","
             << "\"auth_failures\":" << m.auth_failures << ","
             << "\"rx_power_dbm\":" << m.rx_power_dbm << ","
             << "\"utilization_pct\":" << m.utilization_pct << ","
             << "\"risk_score\":" << diag.risk_score << ","
             << "\"root_cause\":\"" << diag.probable_root_cause << "\"}";
    diag.json_report = json_oss.str();
    return diag;
}

std::vector<FaultDiagnosis> FaultCorrelator::diagnose_batch(const std::vector<LinkWindowMetrics>& items) {
    std::vector<FaultDiagnosis> out;
    out.reserve(items.size());
    for (const auto& item : items) {
        out.push_back(diagnose(item));
    }
    return out;
}

std::string FaultCorrelator::to_json_array(const std::vector<FaultDiagnosis>& items) {
    std::ostringstream oss;
    oss << "[";
    for (std::size_t i = 0; i < items.size(); ++i) {
        if (i > 0) oss << ",";
        oss << items[i].json_report;
    }
    oss << "]";
    return oss.str();
}

} // namespace faultdiag
