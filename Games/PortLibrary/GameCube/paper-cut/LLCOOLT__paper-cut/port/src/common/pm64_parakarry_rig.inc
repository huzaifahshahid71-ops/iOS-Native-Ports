/* Made by tools/port/pm64_poses.py write from the disc's c_paretta: don't edit. The rig's numbers the poses' tables
 * need (pm64_poses_pc.cpp makes them on the device from port/assets/luigi/pm64_parakarry_poses.json and the
 * player's ROM): each joint's shape, visibility index, texture slot (-1 none) and texture area, and the rest a
 * quad following a joint starts from. */

static const char* const kPm64ParakarryRigTops[] = {"locator1"};
static const Pm64RigJoint kPm64ParakarryRigJoints[] = {
    {"pPlane17", 0, 0, 0, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane18", 1, 1, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane3", 2, 2, 2, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane2", 3, 3, 2, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane8", 4, 4, 3, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane16", 5, 5, 4, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane15", 6, 6, 5, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane21", 7, 7, 6, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane22", 8, 8, 7, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"group1", -1, 9, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane9", 9, 10, 8, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane14", 10, 11, 9, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator4", -1, 12, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane19", 11, 13, 10, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane10", 12, 14, 11, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane20", 13, 15, 12, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane5", 14, 16, 13, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane4", 15, 17, 14, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"group2", -1, 18, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"pPlane11", 16, 19, 15, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane6", 17, 20, 16, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane13", 18, 21, 17, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane12", 19, 22, 18, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"locator3", -1, 23, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator2", -1, 24, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator1", -1, 25, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
};
static const Pm64RigRest kPm64ParakarryRigRests[] = {
    {"", "", 0.0, -1, {{0.0f}}},
};
static const Pm64Rig kPm64ParakarryRig = {kPm64ParakarryRigTops, 1, kPm64ParakarryRigJoints, 26, kPm64ParakarryRigRests, 0};
