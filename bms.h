// Pure BMS logic (no hardware calls), so it can be tested on a PC.
#pragma once
enum { F_OV = 1, F_UV = 2, F_OT = 4, F_OC = 8 };
const float CAPACITY_AH = 2.2f;

// Set a fault at the trip limit; clear it only after recovery (hysteresis).
inline int updateFaults(int f, const float c[3], float amps, float tempC) {
  float hi = c[0], lo = c[0];
  for (int i = 1; i < 3; i++) { if (c[i] > hi) hi = c[i]; if (c[i] < lo) lo = c[i]; }
  float a = amps < 0 ? -amps : amps;
  if (hi > 4.20f) f |= F_OV; else if (hi < 4.10f) f &= ~F_OV;
  if (lo < 3.00f) f |= F_UV; else if (lo > 3.10f) f &= ~F_UV;
  if (tempC > 55)  f |= F_OT; else if (tempC < 50)  f &= ~F_OT;
  if (a > 3.0f)    f |= F_OC; else if (a < 2.5f)    f &= ~F_OC;
  return f;
}

// Approximate open-circuit-voltage to SoC table for a Li-ion cell.
inline float socFromVoltage(float v) {
  const float V[] = {3.0f, 3.5f, 3.6f, 3.7f, 3.8f, 3.95f, 4.2f};
  const float S[] = {0, 10, 25, 45, 60, 80, 100};
  if (v <= V[0]) return 0;
  for (int i = 1; i < 7; i++)
    if (v <= V[i]) return S[i-1] + (S[i]-S[i-1]) * (v-V[i-1]) / (V[i]-V[i-1]);
  return 100;
}

// Bit i set = bleed cell i. Balance only near full charge and when safe.
inline int balanceMask(const float c[3], int faults) {
  if (faults & (F_UV | F_OT)) return 0;
  float lo = c[0];
  for (int i = 1; i < 3; i++) if (c[i] < lo) lo = c[i];
  int m = 0;
  for (int i = 0; i < 3; i++) if (c[i] > 3.90f && c[i] - lo > 0.05f) m |= 1 << i;
  return m;
}

// Coulomb counting. Positive current = discharge.
inline float countCoulombs(float soc, float amps, float dtSec) {
  soc -= amps * dtSec / (CAPACITY_AH * 3600.0f) * 100.0f;
  return soc < 0 ? 0 : (soc > 100 ? 100 : soc);
}
