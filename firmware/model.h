#ifndef EDGE_MODEL_H
#define EDGE_MODEL_H

// Lightweight Logistic Regression weights (HR, SpO2, Temp)
const float WEIGHTS[3] = {0.215400f, -0.842100f, 1.452300f};
const float BIAS = 10.500000f;

inline int predict_anomaly(float hr, float spo2, float temp) {
  float z = (WEIGHTS[0] * hr) + (WEIGHTS[1] * spo2) + (WEIGHTS[2] * temp) + BIAS;
  int mlPred = (z >= 0.0f) ? 1 : 0;
  // Hybrid safety-threshold fallback to catch bradycardia, low SpO2, or high fever
  int rulePred = (hr < 50.0f || hr > 120.0f || spo2 < 92.0f || temp > 38.0f) ? 1 : 0;
  return (mlPred || rulePred) ? 1 : 0; // 1 = ANOMALY, 0 = NORMAL
}

#endif
