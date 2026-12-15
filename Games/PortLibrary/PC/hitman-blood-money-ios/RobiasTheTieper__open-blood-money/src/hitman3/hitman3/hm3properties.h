#ifndef OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_HM3PROPERTIES_H
#define OPENBLOOD_INCLUDE_HITMAN3_HITMAN3_HM3PROPERTIES_H

#include "openblood/engine_types.h"
#include "engine/serializerlib/serializerstream.h"
#include "engine/geomsbase/zpropertyinfo.h"
#include "engine/zstdlib/zstackarray.h"
#include "engine/zstdlib/zrtstring.h"
#include "engine/enginedata/geombuffer.h"
#include "engine/geomsextend/zitem.h"
#include "hitman3/characters/zhitman3.h"
#include "hitman3/characters/hm3items.h"
#include "engine/animation/animation.h"
#include "hitman3/background/elevator.h"
#include "hitman3/background/FriskBox.h"

struct REFTAB;
struct SDualWeapons;
struct ZHM3CameraColi;
struct ZHM3CameraSpring;
struct sFollower;
struct SPartyEntity;
struct SPartyWaypoint;
struct ZCutSequenceListSequence;
class ZHM3ItemBomb;
template <class T> struct ZArray;
template <class T> struct ZSimpleArray;

struct ZCOLOR;
struct ZAUDIOREF;
struct ZMESHVARIANT;
struct ZANIM;
struct ZFILENAME;

struct ZGEOMREF {
};

struct ZMsg {
};

struct ZAnimVariationHandle;

namespace RTP {

struct cNode {
    cNode *m_Next;
    const char *m_Name;
    uint32 m_Filter;
};

template <class T>
struct tVirtualTable {
    void (*Load)(T &self, ISerializerStream &stream, ZSerializableBase &object);
    void (*Save)(T &self, ISerializerStream &stream, ZSerializableBase &object);
};

void LoadConstString(ISerializerStream &stream, const char *name, ZRTString &string);
void SaveConstString(ISerializerStream &stream, const char *name, ZRTString &string);

template <class T>
struct Exchanger {
    static void Load(ISerializerStream &stream, const char *name, T &data);
    static void Save(ISerializerStream &stream, const char *name, T &data);
};

template <int N, class T>
struct Exchanger<ZStackArray<N, T> > {
    static void Load(ISerializerStream &stream, const char *name, ZStackArray<N, T> &data);
    static void Save(ISerializerStream &stream, const char *name, ZStackArray<N, T> &data);
};

template <class T>
struct ZPropertyStorage {
    typedef T Type;
};

template <>
struct ZPropertyStorage<ZCOLOR> {
    typedef uint32 Type;
};

template <>
struct ZPropertyStorage<ZAUDIOREF> {
    typedef uint32 Type;
};

template <>
struct ZPropertyStorage<ZMESHVARIANT> {
    typedef uint32 Type;
};

template <>
struct ZPropertyStorage<ZGEOMREF> {
    typedef REF Type;
};

template <int N>
struct ZPropertyStorage<ZGEOMREF[N]> {
    typedef REF Type[N];
};

template <>
struct ZPropertyStorage<ZANIM> {
    typedef ZRTString Type;
};

template <>
struct ZPropertyStorage<ZFILENAME> {
    typedef ZRTString Type;
};

template <>
struct ZPropertyStorage<ZMsg> {
    typedef uint16 Type;
};

template <>
struct Exchanger<ZMsg> {
    static void Load(ISerializerStream &stream, const char *name, uint16 &msg);
};

template <class T>
struct ZVirtualProperty {
    cNode m_Node; // 0x00
    tVirtualTable<ZVirtualProperty<T> > *m_VirtualTable; // 0x0c
    void (ZSerializableBase::*m_Get)(T &value); // 0x10
    void (ZSerializableBase::*m_Set)(const T &value); // 0x18

    static void Load(ZVirtualProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZVirtualProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object);
};

template <class T>
struct ZDataProperty {
    cNode m_Node; // 0x00
    tVirtualTable<ZDataProperty<T> > *m_VirtualTable; // 0x0c
    typename ZPropertyStorage<T>::Type ZSerializableBase::*m_Offset; // 0x10

    static void Load(ZDataProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZDataProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object);
};

template <class T, int N>
struct ZVirtualProperty<T[N]> {
    cNode m_Node; // 0x00
    tVirtualTable<ZVirtualProperty<T[N]> > *m_VirtualTable; // 0x0c
    void (ZSerializableBase::*m_Get)(T (&value)[N]); // 0x10
    void (ZSerializableBase::*m_Set)(const T (&value)[N]); // 0x18

    static void Load(ZVirtualProperty<T[N]> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZVirtualProperty<T[N]> &self, ISerializerStream &stream, ZSerializableBase &object);
};

template <>
struct ZVirtualProperty<ZGEOMREF> {
    cNode m_Node; // 0x00
    tVirtualTable<ZVirtualProperty<ZGEOMREF> > *m_VirtualTable; // 0x0c
    void (ZSerializableBase::*m_Get)(REF &value); // 0x10
    void (ZSerializableBase::*m_Set)(const REF &value); // 0x18

    static void Load(ZVirtualProperty<ZGEOMREF> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZVirtualProperty<ZGEOMREF> &self, ISerializerStream &stream, ZSerializableBase &object);
};

template <>
struct ZVirtualProperty<ZCOLOR> {
    cNode m_Node; // 0x00
    tVirtualTable<ZVirtualProperty<ZCOLOR> > *m_VirtualTable; // 0x0c
    void (ZSerializableBase::*m_Get)(uint32 &value); // 0x10
    void (ZSerializableBase::*m_Set)(const uint32 &value); // 0x18

    static void Load(ZVirtualProperty<ZCOLOR> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZVirtualProperty<ZCOLOR> &self, ISerializerStream &stream, ZSerializableBase &object);
};

template <>
struct ZVirtualProperty<ZANIM> {
    cNode m_Node; // 0x00
    tVirtualTable<ZVirtualProperty<ZANIM> > *m_VirtualTable; // 0x0c
    void (ZSerializableBase::*m_Get)(ZRTString &value); // 0x10
    void (ZSerializableBase::*m_Set)(const ZRTString &value); // 0x18

    static void Load(ZVirtualProperty<ZANIM> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZVirtualProperty<ZANIM> &self, ISerializerStream &stream, ZSerializableBase &object);
};

template <>
struct ZVirtualProperty<ZFILENAME> {
    cNode m_Node; // 0x00
    tVirtualTable<ZVirtualProperty<ZFILENAME> > *m_VirtualTable; // 0x0c
    void (ZSerializableBase::*m_Get)(ZRTString &value); // 0x10
    void (ZSerializableBase::*m_Set)(const ZRTString &value); // 0x18

    static void Load(ZVirtualProperty<ZFILENAME> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZVirtualProperty<ZFILENAME> &self, ISerializerStream &stream, ZSerializableBase &object);
};

template <class T>
struct ZVirtualEnumProperty {
    cNode m_Node; // 0x00
    tVirtualTable<ZVirtualEnumProperty<T> > *m_VirtualTable; // 0x0c
    void (ZSerializableBase::*m_Get)(T &value); // 0x10
    void (ZSerializableBase::*m_Set)(const T &value); // 0x18
    const ZEnumInfo *m_EnumInfo; // 0x20

    static void Load(ZVirtualEnumProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZVirtualEnumProperty<T> &self, ISerializerStream &stream, ZSerializableBase &object);
};

template <class T, int N>
struct ZDataProperty<T[N]> {
    cNode m_Node; // 0x00
    tVirtualTable<ZDataProperty<T[N]> > *m_VirtualTable; // 0x0c
    typename ZPropertyStorage<T[N]>::Type ZSerializableBase::*m_Offset; // 0x10

    static void Load(ZDataProperty<T[N]> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZDataProperty<T[N]> &self, ISerializerStream &stream, ZSerializableBase &object);
};

template <class T, int N, int M>
struct ZDataProperty<T[N][M]> {
    cNode m_Node; // 0x00
    tVirtualTable<ZDataProperty<T[N][M]> > *m_VirtualTable; // 0x0c
    typename ZPropertyStorage<T[N][M]>::Type ZSerializableBase::*m_Offset; // 0x10

    static void Load(ZDataProperty<T[N][M]> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZDataProperty<T[N][M]> &self, ISerializerStream &stream, ZSerializableBase &object);
};

template <class T, int N>
struct ZDataProperty<T *[N]> {
    cNode m_Node; // 0x00
    tVirtualTable<ZDataProperty<T *[N]> > *m_VirtualTable; // 0x0c
    typename ZPropertyStorage<T *[N]>::Type ZSerializableBase::*m_Offset; // 0x10

    static void Load(ZDataProperty<T *[N]> & self, ISerializerStream & stream, ZSerializableBase & object);
    static void Save(ZDataProperty<T *[N]> & self, ISerializerStream & stream, ZSerializableBase & object);
};

template <class T>
struct ZDataProperty<T *> {
    cNode m_Node; // 0x00
    tVirtualTable<ZDataProperty<T *> > *m_VirtualTable; // 0x0c
    typename ZPropertyStorage<T *>::Type ZSerializableBase::*m_Offset; // 0x10

    static void Load(ZDataProperty<T *> &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZDataProperty<T *> &self, ISerializerStream &stream, ZSerializableBase &object);
};

union EnumValue {
    char Data_1;
    int16 Data_2;
    int32 Data_4;
};

struct ZEnumProperty {
    cNode m_Node; // 0x00
    tVirtualTable<ZEnumProperty> *m_VirtualTable; // 0x0c
    EnumValue ZSerializableBase::*m_Offset; // 0x10
    ZEnumInfo *m_Info; // 0x14

    static void Load(ZEnumProperty &self, ISerializerStream &stream, ZSerializableBase &object);
    static void Save(ZEnumProperty &self, ISerializerStream &stream, ZSerializableBase &object);
};

}

#endif
