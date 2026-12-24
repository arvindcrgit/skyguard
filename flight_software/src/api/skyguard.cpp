#include "skyguard/skyguard.h"

#include <algorithm>
#include <array>
#include <cmath>

namespace {

struct FlightSoftware {
  std::array<SgWaypoint, SG_MAX_WAYPOINTS> route{};
  int32_t route_length = 0;
};

FlightSoftware g_flight_software;

bool is_finite(const SgWaypoint& waypoint) {
  return std::all_of(std::begin(waypoint.position_ned_m), std::end(waypoint.position_ned_m),
                     [](double value) { return std::isfinite(value); });
}

}  // namespace

void sg_init(void) { g_flight_software = FlightSoftware{}; }

int32_t sg_set_route(const SgWaypoint* waypoints, int32_t count) {
  if (waypoints == nullptr) return SG_ERROR_NULL_POINTER;
  if (count < 1 || count > SG_MAX_WAYPOINTS) return SG_ERROR_BAD_ROUTE;
  if (!std::all_of(waypoints, waypoints + count, is_finite)) return SG_ERROR_BAD_ROUTE;

  std::copy(waypoints, waypoints + count, g_flight_software.route.begin());
  g_flight_software.route_length = count;
  return SG_OK;
}

int32_t sg_step(const SgInput* input, SgOutput* output) {
  if (input == nullptr || output == nullptr) return SG_ERROR_NULL_POINTER;

  // TODO: call safety, navigation and control here. Until then the motors stay off.
  *output = SgOutput{};
  output->mode = SG_MODE_IDLE;
  output->failed_motor = -1;
  return SG_OK;
}
