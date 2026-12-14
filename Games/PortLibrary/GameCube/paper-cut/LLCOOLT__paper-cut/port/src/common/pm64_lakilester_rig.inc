/* Made by tools/port/pm64_poses.py write from the disc's c_pokopi: don't edit. The rig's numbers the poses' tables
 * need (pm64_poses_pc.cpp makes them on the device from port/assets/luigi/pm64_lakilester_poses.json and the
 * player's ROM): each joint's shape, visibility index, texture slot (-1 none) and texture area, and the rest a
 * quad following a joint starts from. */

static const char* const kPm64LakilesterRigTops[] = {"locator1"};
static const Pm64RigJoint kPm64LakilesterRigJoints[] = {
    {"pPlane5", 0, 0, 0, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane4", 1, 1, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane8", 2, 2, 2, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane7", 3, 3, 3, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane9", 4, 4, 4, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator3", -1, 5, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane6", 5, 6, 5, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane3", 6, 7, 6, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane2", 7, 8, 7, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator2", -1, 9, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator1", -1, 10, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
};
static const Pm64RigRest kPm64LakilesterRigRests[] = {
    {"pPlane2", "Z_1", 0.0, 8, {{1.0f, 0.0f, 0.0f, -0.0f}, {0.0f, 1.0f, 0.0f, -0.0f}, {0.0f, 0.0f, 1.0f, -0.0f}}},
    {"pPlane9", "Z_1", 0.0, 4, {{1.0f, 0.0f, 0.0f, -0.0f}, {0.0f, 1.0f, 0.0f, -0.0f}, {0.0f, 0.0f, 1.0f, -0.0f}}},
    {"locator1", "Z_1", 0.0, 10, {{1.0f, 0.0f, 0.0f, -0.0f}, {0.0f, 1.0f, 0.0f, -0.0f}, {0.0f, 0.0f, 1.0f, -0.0f}}},
};
static const Pm64Rig kPm64LakilesterRig = {kPm64LakilesterRigTops, 1, kPm64LakilesterRigJoints, 11, kPm64LakilesterRigRests, 3};
