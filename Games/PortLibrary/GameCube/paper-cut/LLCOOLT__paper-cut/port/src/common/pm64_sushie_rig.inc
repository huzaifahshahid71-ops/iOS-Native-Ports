/* Made by tools/port/pm64_poses.py write from the disc's c_opuku: don't edit. The rig's numbers the poses' tables
 * need (pm64_poses_pc.cpp makes them on the device from port/assets/luigi/pm64_sushie_poses.json and the
 * player's ROM): each joint's shape, visibility index, texture slot (-1 none) and texture area, and the rest a
 * quad following a joint starts from. */

static const char* const kPm64SushieRigTops[] = {"locator3"};
static const Pm64RigJoint kPm64SushieRigJoints[] = {
    {"pPlane13", 0, 0, 0, 1, {0.40741f, 0.0f, 0.66667f, 0.54545f}},
    {"pPlane12", 1, 1, 1, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane11", 2, 2, 2, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane8", 3, 3, 0, 1, {0.88889f, 0.0f, 1.0f, 0.63636f}},
    {"pPlane10", 4, 4, 3, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane9", 5, 5, 4, 1, {0.0f, 0.0f, 1.0f, 1.0f}},
    {"pPlane7", 6, 6, 0, 1, {0.66667f, 0.0f, 0.88889f, 0.59091f}},
    {"pPlane6", 7, 7, 0, 1, {0.62963f, 0.59091f, 0.81481f, 0.90909f}},
    {"pPlane4", 8, 8, 0, 1, {0.40741f, 0.0f, 0.66667f, 0.54545f}},
    {"pPlane3", 9, 9, 0, 1, {0.0f, 0.0f, 0.40741f, 1.0f}},
    {"pPlane2", 10, 10, 0, 1, {0.40741f, 0.54545f, 0.62963f, 1.0f}},
    {"locator1", -1, 11, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator2", -1, 12, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
    {"locator3", -1, 13, -1, 0, {0.0f, 0.0f, 0.0f, 0.0f}},
};
static const Pm64RigRest kPm64SushieRigRests[] = {
    {"locator3", "Z_1", 0.0, 13, {{1.0f, 0.0f, 0.0f, -0.0f}, {0.0f, 1.0f, 0.0f, -0.0f}, {0.0f, 0.0f, 1.0f, -0.0f}}},
};
static const Pm64Rig kPm64SushieRig = {kPm64SushieRigTops, 1, kPm64SushieRigJoints, 14, kPm64SushieRigRests, 1};
