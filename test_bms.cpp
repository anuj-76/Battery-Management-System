#include <cassert>
#include <cstdio>
#include "bms.h"
int main() {
  float ok[3] = {3.7f,3.7f,3.7f}, ov[3] = {4.25f,3.7f,3.7f}, mid[3] = {4.15f,3.7f,3.7f}, uv[3] = {3.7f,2.9f,3.7f};
  assert(updateFaults(0, ok, 1, 30) == 0);
  assert(updateFaults(0, ov, 1, 30) == F_OV);
  assert(updateFaults(F_OV, mid, 1, 30) == F_OV);  // hysteresis holds
  assert(updateFaults(F_OV, ok, 1, 30) == 0);
  assert(updateFaults(0, uv, 1, 30) == F_UV);
  assert(updateFaults(0, ok, -3.5f, 60) == (F_OT | F_OC));
  assert(socFromVoltage(2.8f) == 0 && socFromVoltage(4.3f) == 100);
  float s = countCoulombs(50, 2.2f, 360);  // 1C for 6 min = -10%
  assert(s > 39.9f && s < 40.1f);
  float un[3] = {4.10f,3.95f,3.95f}, low[3] = {3.8f,3.6f,3.6f};
  assert(balanceMask(un, 0) == 1 && balanceMask(low, 0) == 0 && balanceMask(un, F_OT) == 0);
  puts("All tests passed");
}
