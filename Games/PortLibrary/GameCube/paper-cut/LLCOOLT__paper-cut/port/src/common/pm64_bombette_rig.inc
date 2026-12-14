/* Made by tools/port/pm64_poses.py write from the disc's c_pinky: don't edit. The rig's numbers the poses' tables
 * need (pm64_poses_pc.cpp makes them on the device from port/assets/luigi/pm64_bombette_poses.json and the
 * player's ROM): each joint's shape, visibility index, texture slot (-1 none) and texture area, and the rest a
 * quad following a joint starts from. */

static const char* const kPm64BombetteRigTops[] = {"locator1"};
static const Pm64RigJoint kPm64BombetteRigJoints[] = {
    {"pPlane9", 0, 0, 0, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator5", -1, 1, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane10", 1, 2, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator4", -1, 3, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane8", 2, 4, 2, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator3", -1, 5, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane3", 3, 6, 3, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane2", 4, 7, 4, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"group1", -1, 8, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane6", 5, 9, 5, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane4", 6, 10, 6, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane5", 7, 11, 7, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane7", 8, 12, 8, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator2", -1, 13, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator1", -1, 14, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
};
static const Pm64RigRest kPm64BombetteRigRests[] = {
    {"locator1", "Z_1", 0.0, 14, {{1.0f, 0.0f, 0.0f, -0.0f}, {0.0f, 1.0f, 0.0f, -0.0f}, {0.0f, 0.0f, 1.0f, -0.0f}}},
};
static const Pm64Rig kPm64BombetteRig = {kPm64BombetteRigTops, 1, kPm64BombetteRigJoints, 15, kPm64BombetteRigRests, 1};
