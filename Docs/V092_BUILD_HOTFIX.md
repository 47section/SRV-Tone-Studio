# v0.9.2 — Windows build hotfix

Reported error: `Tests/bench_v091.cpp(1,10): error C1083: Cannot open include file: 'RigEngine.h'`.

The new performance benchmark uses a bare include so the same source can be compiled against different DSP directories for before/after profiling. The original CMake target omitted its DSP include directory. v0.9.2 adds the explicit target include directory and marks the benchmark EXCLUDE_FROM_ALL, since the benchmark is not required by the VST3 or CTest. The ten existing DSP tests remain in the normal build.

## Build

Extract to a new directory and run `build-windows-x64.bat`. To run the optional benchmark after configuration:
```bat
cmake --build build --config Release --target srv_bench_v091
build\Release\srv_bench_v091.exe
```

## Validation

- Audited local header resolution for all 12 standalone CMake executable targets (ten tests, benchmark, calibration).
- Compiled benchmark successfully with g++ C++17 -O2 and the same explicit DSP include directory; executed all four configurations with exit code 0.
- Compared every file in DSP, Tests and Calibration to v0.9.1 byte-for-byte: unchanged. Ten earlier portable DSP suite results are retained; this build-only hotfix does not change DSP or presets.
- CMake project version and displayed UI version updated to v0.9.2; plugin identifiers/state unchanged.
- Native Windows MSVC, CMake generation and full JUCE VST3 linking were not available in this environment. Verify on the target Windows PC.

Benchmark smoke-test output (Linux; timings vary):
```text
mode=0 cpu_s=0.9205 cpu_pct=23.0115 wall_s=0.9206 median_ms=1.0386 p95_ms=2.1405 max_ms=10.3447 late=3 checksum=5.3966
mode=1 cpu_s=2.1080 cpu_pct=52.7001 wall_s=2.1180 median_ms=2.2965 p95_ms=4.8561 max_ms=51.0015 late=23 checksum=6.1117
mode=2 cpu_s=0.9856 cpu_pct=24.6396 wall_s=0.9908 median_ms=1.1277 p95_ms=2.1376 max_ms=47.8661 late=1 checksum=0.3446
mode=3 cpu_s=3.6542 cpu_pct=91.3542 wall_s=3.7057 median_ms=4.3061 p95_ms=6.4674 max_ms=71.9278 late=97 checksum=6.1117
```
