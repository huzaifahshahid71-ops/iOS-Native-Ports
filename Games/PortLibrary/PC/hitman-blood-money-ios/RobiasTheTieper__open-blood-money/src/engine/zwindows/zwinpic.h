#ifndef OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZWINPIC_H
#define OPENBLOOD_INCLUDE_ENGINE_ZWINDOWS_ZWINPIC_H

#include "engine/zwindows/interface.h"

class ZWINPIC : public ZWINOBJ {
    friend struct cProperties;
    friend class ZGUIBase;
public:
    ZWINPIC(const char *Name = 0, ZBaseGeom *pBaseGeom = 0);
    virtual ~ZWINPIC();
    virtual bool PostLoad(ISerializerStream &stream);
    virtual const ZPropertyInfo &GetProperties() const;
    virtual TypeID GetObjectId() const;
    virtual void GetObjectIdAndMask(TypeID &id, TypeID &mask) const;
    virtual ZGEOMCLASSINFO *GetOldClassInfo() const;
    virtual void LoadSaveGeometry(ISerializerStream &stream, const bool saving);
    virtual void SetUV(float fUMin, float fUMax, float fVMin, float fVMax);
    virtual void Mirror(bool bInX);
    uint32 GetOriginalSizeX() const { return m_iOriginalSizeX; }
    uint32 GetOriginalSizeY() const { return m_iOriginalSizeY; }
    static TypeID m_Id;
    static TypeID m_Mask;
    static ZGEOMCLASSINFO &m_OldClassInfo;
    static ZPropertyInfo Info;

private:
    void GetPicResourcePrim(uint32 &p);
    void SetPicResourcePrim(const uint32 &lPrimData);
    void ConvertIndicesToPtrs();

protected:
    uint32 m_iOriginalSizeX;
    uint32 m_iOriginalSizeY;
    uint32 m_dwModifications;
    float m_v4UVModified[4];
};

typedef char check_zwinpic_size[(sizeof(void *) != 4 || (sizeof(ZWINPIC) == 0xa4)) ? 1 : -1];

#endif
