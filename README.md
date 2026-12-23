# Secure Edge-Intelligent Embedded IoT Healthcare Prototype

**Live Wokwi Simulation:** [Run ESP32 Edge AI Demo](https://wokwi.com/projects/484200376827669505)

A student research prototype comparing **Edge-only** vs. **Cloud-only** physiological anomaly detection on an **ESP32**, built and benchmarked using **Wokwi** and **Python**.

> **Disclaimer:** This is a student engineering prototype using simulated/replayed physiological values for architectural benchmarking—**not** a clinical diagnostic device.

---

## Architecture
`Physiological Readings (HR, SpO2, Temp)` → `ESP32 Edge Node` → `Hybrid ML + Safety Threshold` → `Local OLED / LED Alert` → `Compact Anomaly-Only Payload`

## Benchmark Results (5-Sample Test Cycle)

| Metric | Cloud-Only (Baseline) | Edge-Only (ESP32 Wokwi) | Notes |
| :--- | :---: | :---: | :--- |
| **Inference / Response Latency** | ~120.0 ms *(est. HTTP RTT)* | **6–7 µs (0.006 ms)** *(measured)* | Measured on ESP32 via `micros()` |
| **Data Transmitted (5 samples)** | 640 B *(all raw JSON)* | **72 B** *(alerts only)* | **~88.8% bandwidth saved** |
| **Model Footprint** | Cloud server | Lightweight C++ (`model.h`) | Logistic Regression + safety threshold |
| **Offline Capability** | No | **Yes** | Local OLED + LED alert works offline |

![Edge vs Cloud Benchmark](results/edge_vs_cloud_benchmark.png)

## Key Engineering Finding
During testing, the pure **Logistic Regression** model caught high heart rate / low SpO2 / fever (`HR: 132, SpO2: 88.5, Temp: 38.7`), but missed **bradycardia** (`HR: 46, SpO2: 90.1`) due to linear decision boundaries. Adding a lightweight **hybrid clinical safety-threshold layer** inside `model.h` resolved the false negative while keeping inference at **~6–7 µs**.

## Repository Structure
- `ml_pipeline/train_and_export.py` — Trains the baseline model and exports C++ weights to `firmware/model.h`.
- `firmware/` — Wokwi ESP32 simulation (`sketch.ino`, `diagram.json`, `model.h`).
- `cloud_baseline/benchmark.py` — Compares payload size and latency, and generates the benchmark chart.
- `results/` — Generated comparison plots.
- `docs/` — Project research demo paper PDF.

## How to Run
1. **ML Export:** `python ml_pipeline/train_and_export.py`
2. **Benchmark & Chart:** `python cloud_baseline/benchmark.py`
3. **Wokwi Simulation:** Load `firmware/diagram.json`, `sketch.ino`, and `model.h` in [Wokwi](https://wokwi.com) with `Adafruit SSD1306` and `Adafruit GFX Library`.

## Future Work
- Replace replayed test arrays with public PhysioNet/Kaggle ECG & PPG datasets and TensorFlow Lite Micro (`INT8`).
- Measure true hardware power draw (`mJ/inference`) and real-world Wi-Fi TLS handshake overhead on a physical ESP32 + MAX30102.
- Explore federated learning for privacy-preserving multi-node updates.


## Wokwi Simulation Demo
![Wokwi ESP32 Anomaly Demo](results/wokwi_anomaly_demo.png)

