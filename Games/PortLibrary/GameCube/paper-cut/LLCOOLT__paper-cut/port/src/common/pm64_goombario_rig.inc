/* Made by tools/port/pm64_poses.py write from the disc's c_kurio: don't edit. The rig's numbers the poses' tables
 * need (pm64_poses_pc.cpp makes them on the device from port/assets/luigi/pm64_goombario_poses.json and the
 * player's ROM): each joint's shape, visibility index, texture slot (-1 none) and texture area, and the rest a
 * quad following a joint starts from. */

static const char* const kPm64GoombarioRigTops[] = {"locator1"};
static const Pm64RigJoint kPm64GoombarioRigJoints[] = {
    {"pPlane6", 0, 0, 0, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane5", 1, 1, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane12", 2, 2, 2, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane13", 3, 3, 3, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane7", 4, 4, 4, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane10", 5, 5, 5, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane11", 6, 6, 6, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"group2", -1, 7, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane9", 7, 8, 7, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane8", 8, 9, 8, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"group1", -1, 10, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane4", 9, 11, 9, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane2", 10, 12, 10, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane3", 11, 13, 11, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator2", -1, 14, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator1", -1, 15, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
};
static const Pm64RigRest kPm64GoombarioRigRests[] = {
    {"pPlane2", "Z_1", 0.0, 12, {{1.0f, 0.0f, 0.0f, -0.0f}, {0.0f, 1.0f, 0.0f, -0.0f}, {0.0f, 0.0f, 1.0f, -0.0f}}},
};
static const Pm64Rig kPm64GoombarioRig = {kPm64GoombarioRigTops, 1, kPm64GoombarioRigJoints, 16, kPm64GoombarioRigRests, 1};
