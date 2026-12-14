#ifndef OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_CHARACTERTYPE_H
#define OPENBLOOD_INCLUDE_HITMAN3_INTERFACES_CHARACTERTYPE_H

enum _eCharacterType {
    eCharacterType_Civilian = 0,
    eCharacterType_Enemy = 1,
    eCharacterType_VIP = 2,
    eCharacterType_Target = 3,
    eCharacterType_Animal = 4,
    eCharacterType_Policeman = 5,
    eCharacterType_OptionalTarget = 6
};

typedef _eCharacterType eCharacterType;

#endif
