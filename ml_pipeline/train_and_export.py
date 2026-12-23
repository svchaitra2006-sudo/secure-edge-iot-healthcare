import numpy as np
import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.linear_model import LogisticRegression
from sklearn.metrics import classification_report, f1_score

# 1. Generate realistic physiological baseline (replace with Kaggle CSV later)
np.random.seed(42)
n_samples = 1000

# Normal readings: HR 60-100, SpO2 95-100, Temp 36.1-37.2
normal = np.column_stack([
    np.random.normal(78, 8, n_samples),
    np.random.normal(97.5, 1.0, n_samples),
    np.random.normal(36.7, 0.25, n_samples),
    np.zeros(n_samples)
])

# Anomaly readings: tachycardia/bradycardia, low SpO2, or fever
anomaly = np.column_stack([
    np.concatenate([np.random.normal(125, 12, n_samples // 2), np.random.normal(45, 5, n_samples // 2)]),
    np.random.normal(89.0, 2.5, n_samples),
    np.random.normal(38.5, 0.6, n_samples),
    np.ones(n_samples)
])

data = np.vstack([normal, anomaly])
np.random.shuffle(data)

X = data[:, :3]
y = data[:, 3]

X_train, X_test, y_train, y_test = train_test_split(X, y, test_size=0.2, random_state=42)

# 2. Train lightweight Logistic Regression (tiny footprint, fast C++ inference)
model = LogisticRegression()
model.fit(X_train, y_train)

preds = model.predict(X_test)
print(f"F1-Score: {f1_score(y_test, preds):.4f}")
print(classification_report(y_test, preds))

# 3. Export weights to C++ header for ESP32
w = model.coef_[0]
b = model.intercept_[0]

header_content = f"""#ifndef EDGE_MODEL_H
#define EDGE_MODEL_H

// Lightweight Logistic Regression weights (HR, SpO2, Temp)
const float WEIGHTS[3] = {{{w[0]:.6f}f, {w[1]:.6f}f, {w[2]:.6f}f}};
const float BIAS = {b:.6f}f;

inline int predict_anomaly(float hr, float spo2, float temp) {{
  float z = (WEIGHTS[0] * hr) + (WEIGHTS[1] * spo2) + (WEIGHTS[2] * temp) + BIAS;
  return (z >= 0.0f) ? 1 : 0; // 1 = ANOMALY, 0 = NORMAL
}}

#endif
"""

with open("firmware/model.h", "w") as f:
    f.write(header_content)

print("Saved firmware/model.h successfully!")