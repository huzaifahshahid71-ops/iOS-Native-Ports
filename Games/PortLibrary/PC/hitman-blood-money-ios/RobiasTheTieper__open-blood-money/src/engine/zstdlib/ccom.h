#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_CCOM_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_CCOM_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/reftab.h"
#include "engine/system/offsetalloc.h"

// Value type and storage format are separate: one value can be read through
// several formats. The enumerator values come from the debug records.
enum CCOMType {
    CCOM_TYPE_INVALID = -1,
    CCOM_TYPE_BOOL = 0,
    CCOM_TYPE_CHAR = 1,
    CCOM_TYPE_INT32 = 2,
    CCOM_TYPE_FLOAT = 3,
    CCOM_TYPE_REF = 4,
    CCOM_TYPE_PTR = 5,
    CCOM_TYPE_V3 = 6,
    CCOM_TYPE_FV3 = 7,
    CCOM_TYPE_DV3 = 8,
    CCOM_TYPE_M33 = 9,
    CCOM_TYPE_FM33 = 10,
    CCOM_TYPE_DM33 = 11,
    CCOM_TYPE_STRING = 12,
    CCOM_TYPE_BLOCK = 13,
    CCOM_TYPE_FILE = 14,
    CCOM_TYPE_DATA = 15,
    CCOM_TYPE_GEOMREF = 16,
    CCOM_TYPE_GEOMREFTAB = 17,
    CCOM_TYPE_ZMSG = 18,
    CCOM_TYPE_AUDIOREF = 19
};

enum CCOMFormat {
    CCOM_FORMAT_BOOL = 1,
    CCOM_FORMAT_CHAR = 2,
    CCOM_FORMAT_int32 = 4,
    CCOM_FORMAT_FLOAT = 8,
    CCOM_FORMAT_CLASS = 32
};

struct CCOMTypeCast {
    union {
        char bLetters[4];
        int32 lLetters;
    };
    int32 lTypeLen;
    CCOMType eCComType;
    int32 eLen;
    int32 eCComFormat;
};

struct ComValueInfo {
    int32 lNameLen;
    CCOMTypeCast *lType;
    int32 lDataLen;

    char *Name() { return reinterpret_cast<char *>(this + 1); }
    const char *Name() const { return reinterpret_cast<const char *>(this + 1); }
    char *Data() { return reinterpret_cast<char *>(this) + lNameLen + sizeof(ComValueInfo); }
    const char *Data() const { return reinterpret_cast<const char *>(this) + lNameLen + sizeof(ComValueInfo); }
#if !defined(OPENBLOOD_TARGET_PS2)
    // CCom allocates these records from a byte buffer with four-byte
    // alignment. The native pointer member would require eight, so the record
    // is packed; its size shrinks from 24 to 16 and every access stays legal.
} __attribute__((packed));
#else
};
#endif

struct REFTAB;
class CSharedCom;

// Read handle returned by CSharedCom::Get and CSharedCom::operator[]; the
// conversion operators are inline and were not emitted in the reference image.
class CComRead {
public:
    CComRead(const CSharedCom *pCom, const char *pName) : m_pCom(pCom), m_pName(pName) {}
    operator bool() const;
    operator int32() const;
    operator REF() const;
#if !defined(OPENBLOOD_TARGET_PS2)
    operator uint32() const { return static_cast<uint32>(operator REF()); }
#endif
    operator float() const;
    operator char *() const;
private:
    const CSharedCom *m_pCom;
    const char *m_pName;
};

// Named value container. Only the vptr is stored in the object. The virtual
// declarations follow the reference vtable at 0x0054f598, where the two
// destructor entries precede Clear and GetValPtr sits in slot 35.
class CSharedCom {
public:
    CSharedCom();
    virtual ~CSharedCom();
    virtual void Clear() = 0;
    virtual void SetVal(const char *pValName, bool Val, CCOMType CCT);
    virtual void SetVal(const char *pValName, char Val, CCOMType CCT);
    virtual void SetVal(const char *pValName, uint32 Val, CCOMType CCT);
#if !defined(OPENBLOOD_TARGET_PS2)
    void SetVal(const char *pValName, REF Val, CCOMType CCT) { SetVal(pValName, static_cast<uint32>(Val), CCT); }
#endif
    virtual void SetVal(const char *pValName, int32 Val, CCOMType CCT);
    virtual void SetVal(const char *pValName, float Val, CCOMType CCT);
    virtual void SetVal(const char *pValName, bool Val);
    virtual void SetVal(const char *pValName, char Val);
    virtual void SetVal(const char *pValName, int32 Val);
    virtual void SetVal(const char *pValName, float Val);
    virtual void SetVal(const char *pValName, REFTAB *pRefTab, CCOMType CCT);
    virtual void SetVal(const char *pValName, const char *Val, CCOMType CCT);
    virtual void SetVal(const char *pValName, const int32 *Val, CCOMType CCT);
    virtual void SetVal(const char *pValName, const char *Val, int32 lNrVals, CCOMType CCT);
    virtual void SetVal(const char *pValName, const int32 *Val, int32 lNrVals, CCOMType CCT);
    virtual void SetVal(const char *pValName, const float *Val, int32 lNrVals, CCOMType CCT);
    virtual void SetVal(const char *pValName, const char *Val, int32 lNrVals);
    virtual void SetVal(const char *pValName, const int32 *Val, int32 lNrVals);
    virtual void SetVal(const char *pValName, const float *Val, int32 lNrVals);
    virtual void SetVal(const char *pValName, const char *Val);
    virtual void SetVal(const char *pValName, const int32 *Val);
    virtual void SetVal(const char *pValName, const float *Val);
    virtual int32 GetVal(const char *pValName, bool *Dst) const;
    virtual int32 GetVal(const char *pValName, char *Dst) const;
    virtual int32 GetVal(const char *pValName, int32 *Dst) const;
    virtual int32 GetVal(const char *pValName, float *Dst) const;
    virtual CComRead Get(const char *szName) const;
    virtual CComRead operator[](const char *szName) const;
    virtual int32 GetVal(const char *pValName, bool **Dst) const;
    virtual int32 GetVal(const char *pValName, char **Dst) const;
    virtual int32 GetVal(const char *pValName, int32 **Dst) const;
    virtual int32 GetVal(const char *pValName, float **Dst) const;
    virtual char *GetVal(const char *pValName) const;
    virtual char *GetValPtr(const char *pValName, CCOMFormat eFormat) const;
    virtual bool RemoveVal(const char *pValName, int32 lValNameLen) = 0;
    virtual bool Exists(const char *pValName, int32 lValNameLen) const = 0;
    virtual int32 GetDataLen(const char *pValName) const;
    virtual void SetVal(const char *pValName, int32 lValNameLen, const char *Val, int32 lLen);
    virtual int32 GetVal(char *pDst, const char *pValName, int32 lValNameLen) const;
    void AddValOfType(const char *pValName, CCOMFormat eFormat, CCOMType eCComType, const char *pVal, int32 lDataLen);
    void AddVal(const char *pValName, CCOMFormat eFormat, const char *pVal, int32 lDataLen);
    int32 GetVal(char *pDst, const char *pValName, CCOMFormat eFormat) const;
    void AddValOfType(const char *pValName, const int32 lValNameLen, const CCOMType CCTType, const int32 lDataLen, const char *pData);
    bool SameName(const char *pValName, const int32 lValNameLen, ComValueInfo *pVal) const;
    CCOMTypeCast *GetTypeCast(const char *pValName) const;
    CCOMTypeCast *GetTypeCast(const CCOMType eCComType) const;
protected:
    virtual void AddValOfType(const char *pValName, int32 lValNameLen, CCOMTypeCast *CCTCType, int32 lDataLen, const char *pData) = 0;
    virtual ComValueInfo *GetpVal(const char *pValName, int32 lValNameLen) const = 0;
};

inline CComRead::operator REF() const {
    REF rValue = 0;
    m_pCom->GetVal(m_pName, reinterpret_cast<int32 *>(&rValue));
    return rValue;
}

inline CComRead::operator int32() const {
    int32 lValue = 0;
    m_pCom->GetVal(m_pName, &lValue);
    return lValue;
}

inline CComRead::operator bool() const {
    bool bValue = false;
    m_pCom->GetVal(m_pName, &bValue);
    return bValue;
}

inline CComRead::operator float() const {
    float fValue = 0.0f;
    m_pCom->GetVal(m_pName, &fValue);
    return fValue;
}

inline CComRead::operator char *() const {
    return m_pCom->GetValPtr(m_pName, CCOM_FORMAT_CHAR);
}

struct CGlobalComMemInfo {
    uint32 size;
    bool used;

    ComValueInfo *Value() { return reinterpret_cast<ComValueInfo *>(this + 1); }
    const ComValueInfo *Value() const { return reinterpret_cast<const ComValueInfo *>(this + 1); }
};

class CGlobalCom : public CSharedCom {
public:
    CGlobalCom(void *pBuffer, int lBufferSize);
    virtual ~CGlobalCom();
    virtual void Clear();
    virtual bool RemoveVal(const char *pValName, int32 lValNameLen);
    virtual bool Exists(const char *pValName, int32 lValNameLen) const;
    virtual bool EnumKeys(char *output, int maxlen, uint32 index);
protected:
    virtual void AddValOfType(const char *pValName, int32 lValNameLen, CCOMTypeCast *CCTCType, int32 lDataLen, const char *pData);
    virtual ComValueInfo *GetpVal(const char *pValName, int32 lValNameLen) const;
private:
    CGlobalComMemInfo *Find(const char *pValName, int32 lValNameLen) const;
    void Append(ComValueInfo *pNewVal);
    void Defrag();
    /* 0x4 */ uint32 maxSize;
    /* 0x8 */ unsigned char *memory;
    /* 0xc */ uint32 memoryWritePtr;
};

extern CCOMTypeCast CCOMTypeTable[18];

// Scene value store: a 16 KiB arena addressed through m_pMemory, followed by the
// reference table and offset allocator that manage it.
// Virtual slots follow _ZTV4CCom; CopyAll is slot 43.
class CCom : public CSharedCom {
public:
    CCom();
    virtual ~CCom();
    virtual void Clear();
    virtual bool RemoveVal(const char *pValName, int32 lValNameLen);
    virtual bool Exists(const char *pValName, int32 lValNameLen) const;
    virtual void CopyAll(CCom *pCopyFrom);
protected:
    virtual void AddValOfType(const char *pValName, int32 lValNameLen, CCOMTypeCast *CCTCType, int32 lDataLen, const char *pData);
    virtual ComValueInfo *GetpVal(const char *pValName, int32 lValNameLen) const;
    void *Alloc(uint32 lSize);
    void Free(void *pMemory);
    /* 0x4 */ char m_Memory[16384];
    /* 0x4004 */ char *m_pMemory;
private:
    /* 0x4008 */ REFTAB32 m_ComDat;
    /* 0x40b4 */ ZOffsetAlloc::ZLink m_OffsetAllocLinks[16];
    /* 0x4134 */ ZOffsetAlloc m_OffsetAlloc;
};

typedef char check_cglobalcom_size[(sizeof(void *) != 4 || (sizeof(CGlobalCom) == 0x10)) ? 1 : -1];
typedef char check_ccom_size[(sizeof(void *) != 4 || (sizeof(CCom) == 0x4148)) ? 1 : -1];
typedef char check_csharedcom_size[(sizeof(void *) != 4 || (sizeof(CSharedCom) == 4)) ? 1 : -1];
typedef char check_ccomtypecast_size[(sizeof(void *) != 4 || (sizeof(CCOMTypeCast) == 0x14)) ? 1 : -1];
typedef char check_comvalueinfo_size[(sizeof(void *) != 4 || (sizeof(ComValueInfo) == 0xc)) ? 1 : -1];

#endif
