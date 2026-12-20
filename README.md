# 03 — Network Fault Correlator, JSON/CSV Exporter & Analytics Companion (C++17)

Correlaciona métricas de ligação e potência ótica por ONU em C++17, exportando resultados em CSV e JSON (`to_json_array`) para integração com ferramentas externas ou *scripts* auxiliares em Python (`analytics/summarize_features.py`).

## Build & Testes
```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/fault_diag
```

## Validation & Testing
Validated locally in WSL2 (Ubuntu, GCC 13.3.0) using CMake, Ninja, and CTest:
- Release build (build): Built faultdiag_tests — 100% tests passed, 0 tests failed out of 1 (FaultCorrelatorTests, 0.01 sec).
- ASan/UBSan build (build-asan): Built fault_diag — 100% tests passed, 0 tests failed out of 1 (FaultCorrelatorTests, 0.02 sec).
