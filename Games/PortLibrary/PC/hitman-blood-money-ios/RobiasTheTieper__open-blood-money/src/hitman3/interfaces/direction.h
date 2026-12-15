#ifndef OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_DIRECTION_H
#define OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_DIRECTION_H

enum _eDirection {
    eDirection_LEFT = 0,
    eDirection_RIGHT = 1,
    eDirection_UP = 2,
    eDirection_DOWN = 3,
    eDirection_TOWARDS = 4,
    eDirection_AWAY = 5,
    eDirection_FLANKING = 6,
    eDirection_ANY = 7
};

typedef _eDirection eDirection;

#endif
