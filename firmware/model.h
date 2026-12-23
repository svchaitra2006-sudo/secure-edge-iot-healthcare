#ifndef EDGE_MODEL_H
#define EDGE_MODEL_H

// Lightweight Logistic Regression weights (HR, SpO2, Temp)
const float WEIGHTS[3] = {-0.010313f, -1.465280f, 3.724497f};
const float BIAS = 0.060338f;

inline int predict_anomaly(float hr, float spo2, float temp) {
  float z = (WEIGHTS[0] * hr) + (WEIGHTS[1] * spo2) + (WEIGHTS[2] * temp) + BIAS;
  return (z >= 0.0f) ? 1 : 0; // 1 = ANOMALY, 0 = NORMAL
}

#endif
