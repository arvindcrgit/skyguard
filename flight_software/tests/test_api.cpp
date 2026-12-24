#include <gtest/gtest.h>

#include <limits>
#include <vector>

#include "skyguard/skyguard.h"

namespace {

class ApiTest : public ::testing::Test {
 protected:
  void SetUp() override { sg_init(); }
};

TEST_F(ApiTest, StepRejectsNullPointers) {
  SgInput input{};
  SgOutput output{};
  EXPECT_EQ(sg_step(nullptr, &output), SG_ERROR_NULL_POINTER);
  EXPECT_EQ(sg_step(&input, nullptr), SG_ERROR_NULL_POINTER);
}

// Replace this test when the first controller is added.
TEST_F(ApiTest, StarterLibraryKeepsMotorsOff) {
  SgInput input{};
  SgOutput output{};
  output.motor_command[3] = 0.7;
  ASSERT_EQ(sg_step(&input, &output), SG_OK);
  for (double command : output.motor_command) EXPECT_EQ(command, 0.0);
  EXPECT_EQ(output.mode, SG_MODE_IDLE);
  EXPECT_EQ(output.failed_motor, -1);
}

TEST_F(ApiTest, RouteAcceptsOneToMaximumWaypoints) {
  std::vector<SgWaypoint> route(SG_MAX_WAYPOINTS + 1);
  EXPECT_EQ(sg_set_route(route.data(), 0), SG_ERROR_BAD_ROUTE);
  EXPECT_EQ(sg_set_route(route.data(), 1), SG_OK);
  EXPECT_EQ(sg_set_route(route.data(), SG_MAX_WAYPOINTS), SG_OK);
  EXPECT_EQ(sg_set_route(route.data(), SG_MAX_WAYPOINTS + 1), SG_ERROR_BAD_ROUTE);
  EXPECT_EQ(sg_set_route(nullptr, 1), SG_ERROR_NULL_POINTER);
}

TEST_F(ApiTest, RouteRejectsNonFiniteCoordinates) {
  SgWaypoint waypoint{};
  waypoint.position_ned_m[1] = std::numeric_limits<double>::quiet_NaN();
  EXPECT_EQ(sg_set_route(&waypoint, 1), SG_ERROR_BAD_ROUTE);
}

}  // namespace
