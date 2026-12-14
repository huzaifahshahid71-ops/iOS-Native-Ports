/* Made by tools/port/pm64_poses.py write from the disc's c_kameki: don't edit. The rig's numbers the poses' tables
 * need (pm64_poses_pc.cpp makes them on the device from port/assets/luigi/pm64_kooper_poses.json and the
 * player's ROM): each joint's shape, visibility index, texture slot (-1 none) and texture area, and the rest a
 * quad following a joint starts from. */

static const char* const kPm64KooperRigTops[] = {"locator1"};
static const Pm64RigJoint kPm64KooperRigJoints[] = {
    {"pPlane14", 0, 0, 0, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator5", -1, 1, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane13", 1, 2, 0, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator4", -1, 3, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane5", 2, 4, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane2", 3, 5, 2, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane4", 4, 6, 3, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane6", 5, 7, 4, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane3", 6, 8, 5, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane12", 7, 9, 6, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane15", 8, 10, 7, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane10", 9, 11, 8, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane11", 10, 12, 9, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane7", 11, 13, 10, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane8", 12, 14, 11, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane9", 13, 15, 12, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator3", -1, 16, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator2", -1, 17, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator1", -1, 18, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
};
static const Pm64RigRest kPm64KooperRigRests[] = {
    {"pPlane3", "Z_1", 0.0, 8, {{1.0f, 0.0f, 0.0f, -0.0f}, {0.0f, 1.0f, 0.0f, -0.0f}, {0.0f, 0.0f, 1.0f, -0.0f}}},
};
static const Pm64Rig kPm64KooperRig = {kPm64KooperRigTops, 1, kPm64KooperRigJoints, 19, kPm64KooperRigRests, 1};
