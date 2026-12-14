/* Made by tools/port/pm64_poses.py write from the disc's c_resaresa: don't edit. The rig's numbers the poses' tables
 * need (pm64_poses_pc.cpp makes them on the device from port/assets/luigi/pm64_bow_poses.json and the
 * player's ROM): each joint's shape, visibility index, texture slot (-1 none) and texture area, and the rest a
 * quad following a joint starts from. */

static const char* const kPm64BowRigTops[] = {"locator1"};
static const Pm64RigJoint kPm64BowRigJoints[] = {
    {"pPlane7", 0, 0, 0, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane2", 1, 1, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane5", 2, 2, 2, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane6", 3, 3, 3, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane3", 4, 4, 4, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane4", 5, 5, 5, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane11", 6, 6, 6, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane10", 7, 7, 7, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane8", 8, 8, 8, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane12", 9, 9, 9, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane9", 10, 10, 10, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane13", 11, 11, 11, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane14", 12, 12, 12, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator2", -1, 13, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator1", -1, 14, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
};
static const Pm64RigRest kPm64BowRigRests[] = {
    {"locator1", "Z_1", 0.0, 14, {{1.0f, 0.0f, 0.0f, -0.0f}, {0.0f, 1.0f, 0.0f, -0.0f}, {0.0f, 0.0f, 1.0f, -0.0f}}},
};
static const Pm64Rig kPm64BowRig = {kPm64BowRigTops, 1, kPm64BowRigJoints, 15, kPm64BowRigRests, 1};
