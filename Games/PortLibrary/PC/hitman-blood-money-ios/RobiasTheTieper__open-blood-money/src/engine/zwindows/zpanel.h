#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZPANEL_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZPANEL_H

#include "engine/zwindows/interface.h"

class ZPANEL : public ZWINGROUP {
public:
    ZPANEL(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZPANEL();
    virtual int32 ClassCommand(ZMSG Msg, void *pData);
    void CopyData(const ZGEOM *Source);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
};

typedef char check_zpanel_size[(sizeof(void *) != 4 || (sizeof(ZPANEL) == 0x50)) ? 1 : -1];

// ZFRAME starts at 0x88 in the original, after the partial ZWINOBJ.
class ZFRAME : public ZWINOBJ {
    friend struct cProperties;
public:
    ZFRAME(const char *pName = 0, ZBaseGeom *pBaseGeom = 0);
    virtual void PostClassInit();
    virtual void CopyData(const ZGEOM *pSourceGeom);
    virtual void SetSize(int32 lx, int32 ly);
    virtual void SetOuterSize(int32 lx, int32 ly);
    virtual void CreateGeometry();
    void GetPieces(REFTAB32 &pieces);
    void SetPieces(const REFTAB32 &pieces);
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
protected:
    uint32 m_aPieces[9];                          // 0x88
    uint32 m_lTextSize;                           // 0xac
    int32 m_lWidth;                               // 0xb0
    int32 m_lHeight;                              // 0xb4
};

typedef char check_zframe_size[(sizeof(void *) != 4 || (sizeof(ZFRAME) == 0xb8)) ? 1 : -1];

class ZCUSTOMFRAME : public ZFRAME {
    friend struct cProperties;
public:
    ZCUSTOMFRAME(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZCUSTOMFRAME();
    virtual void CopyData(const ZGEOM *pSourceGeom);
    virtual void SetOuterSize(int32 lx, int32 ly);
    virtual void CreateGeometry();
    void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    TypeID GetObjectId() const;
    static TypeID m_Id;
    static TypeID m_Mask;
    ZGEOMCLASSINFO *GetOldClassInfo() const;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    const ZPropertyInfo &GetProperties() const;
    static ZPropertyInfo Info;
    void GetOuterSize(int32 &lx, int32 &ly) const;
private:
    int32 m_aWidths[3];                           // 0xb8
    int32 m_aHeights[3];                          // 0xc4
};

typedef char check_zcustomframe_size[(sizeof(void *) != 4 || (sizeof(ZCUSTOMFRAME) == 0xd0)) ? 1 : -1];

#endif
