#ifndef OPENBLOOD_REFCAST_H
#define OPENBLOOD_REFCAST_H

#include "openblood/engine_types.h"

class ZGEOM;

class ZWaterBox;
class ZItemWeapon;
class ZLNKOBJ;
class ZGROUP;
class ZActor;
class ZHM3Actor;
class ZItem;
class ZHM3Item;
class ZHM3ItemContainer;
class ZSNDOBJ;
class ZBoxPrimitive;
class ZHitman3;
class ZHM3CameraClassBase;
class ZHM3ItemTemplateWeapon;
class ZMardiGrassFloat;
class ZROOM;
class ZCar;

template <class T>
T *geom_cast(ZGEOM *p);

template <class T>
const T *geom_cast(const ZGEOM *p);

template <class T>
T *ref_cast(REF ref);

#endif
