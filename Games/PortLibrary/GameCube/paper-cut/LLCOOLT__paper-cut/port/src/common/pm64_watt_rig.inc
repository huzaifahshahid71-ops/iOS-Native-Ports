/* Made by tools/port/pm64_poses.py write from the disc's c_akarin: don't edit. The rig's numbers the poses' tables
 * need (pm64_poses_pc.cpp makes them on the device from port/assets/luigi/pm64_watt_poses.json and the
 * player's ROM): each joint's shape, visibility index, texture slot (-1 none) and texture area, and the rest a
 * quad following a joint starts from. */

static const char* const kPm64WattRigTops[] = {"locator1"};
static const Pm64RigJoint kPm64WattRigJoints[] = {
    {"pPlane1", 0, 0, 0, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator4", -1, 1, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane5", 1, 2, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane2", 2, 3, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane3", 3, 4, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane4", 4, 5, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"group1", -1, 6, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane7", 5, 7, 2, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane6", 6, 8, 3, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane8", 7, 9, 4, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane9", 8, 10, 5, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator3", -1, 11, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator2", -1, 12, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator1", -1, 13, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
};
static const Pm64RigRest kPm64WattRigRests[] = {
    {"pPlane8", "Z_1", 0.0, 9, {{1.0f, 0.0f, 0.0f, -0.0f}, {0.0f, 1.0f, 0.0f, -0.0f}, {0.0f, 0.0f, 1.0f, -0.0f}}},
};
static const Pm64Rig kPm64WattRig = {kPm64WattRigTops, 1, kPm64WattRigJoints, 14, kPm64WattRigRests, 1};
