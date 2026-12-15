#ifndef OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_CHUNK_H
#define OPENBLOOD_INCLUDE_ENGINE_ZSTDLIB_CHUNK_H

#include "openblood/engine_types.h"

class CHUNKFILE {
    struct __attribute__((aligned(4))) PackedWord {
        uint8 byte0;
        uint8 byte1;
        uint8 byte2;
        uint8 byte3;

        uint32 Value() const {
            return byte3 << 24 | (byte1 << 8 | byte2 << 16) | byte0;
        }
    };
    struct TYPE1 {
        PackedWord DataOffset;
        PackedWord NrDataPieces;
        PackedWord PieceSizes[1];
    };
    struct TYPE2 {
        PackedWord DataOffset;
        PackedWord NrChunks;
    };
    struct TYPE3 {
        PackedWord DataOffset;
        PackedWord NrChunks;
        PackedWord NrDataPieces;
        PackedWord PieceSizes[1];
    };
    PackedWord Name;
    PackedWord m_lTotalSize;
    enum EType {
        TypeMask = 0xc0000000,
        SizeMask = 0x3fffffff,
        DataPieces = 0x40000000,
        ChildChunks = 0x80000000,
        ChildChunksAndData = 0xc0000000
    };
    union {
        TYPE1 Type1;
        TYPE2 Type2;
        TYPE3 Type3;
    };

public:
    uint32 GetTotalSize() const {
        return m_lTotalSize.byte3 << 24 | (m_lTotalSize.byte1 << 8 | m_lTotalSize.byte2 << 16) | m_lTotalSize.byte0;
    }
    uint32 GetSize() const {
        return GetTotalSize() & SizeMask;
    }
    int32 GetName() const {
        return Name.Value();
    }
    CHUNKFILE *FirstChild() {
        if (GetTotalSize() & ChildChunks) {
            if (GetTotalSize() & DataPieces) {
                int32 lPieces = (Type3.NrDataPieces.byte3 << 24 | Type3.NrDataPieces.byte0) | (Type3.NrDataPieces.byte1 << 8 | Type3.NrDataPieces.byte2 << 16);
                return reinterpret_cast<CHUNKFILE *>(&Type3.PieceSizes[lPieces]);
            }
            return reinterpret_cast<CHUNKFILE *>(&Type3.NrDataPieces);
        }
        return 0;
    }
    CHUNKFILE *Next() {
        return reinterpret_cast<CHUNKFILE *>(reinterpret_cast<char *>(this) + (GetTotalSize() & SizeMask));
    }
    int32 DataSize() const {
        const PackedWord *pSize;
        if (GetTotalSize() & ChildChunks) {
            pSize = &Type3.NrDataPieces;
            if (GetTotalSize() & DataPieces)
                pSize = &Type3.PieceSizes[pSize->Value()];
        } else {
            pSize = 0;
        }
        return pSize->Value();
    }
    int32 CountDataPieces() const {
        int32 NrEles = 1;
        switch (GetTotalSize() & TypeMask) {
        case DataPieces:
            NrEles = Type2.NrChunks.byte3 << 24 | (Type2.NrChunks.byte1 << 8 | Type2.NrChunks.byte2 << 16) | Type2.NrChunks.byte0;
            break;
        case ChildChunksAndData:
            NrEles = Type3.NrDataPieces.byte3 << 24 | (Type3.NrDataPieces.byte1 << 8 | Type3.NrDataPieces.byte2 << 16) | Type3.NrDataPieces.byte0;
            break;
        }
        return NrEles;
    }
    int32 CountData() const {
        if (!GetFileLen())
            return 0;
        return CountDataPieces();
    }
    int32 GetFileLen() const {
        uint32 lTotalSize = GetTotalSize();
        switch (lTotalSize & TypeMask) {
        case DataPieces:
            return (lTotalSize & SizeMask) - ((Type1.DataOffset.byte3 << 24 | Type1.DataOffset.byte1 << 8) | (Type1.DataOffset.byte0 | Type1.DataOffset.byte2 << 16));
        case ChildChunks:
            return (lTotalSize & SizeMask) - ((Type1.DataOffset.byte3 << 24 | Type1.DataOffset.byte1 << 8) | (Type1.DataOffset.byte0 | Type1.DataOffset.byte2 << 16));
        case ChildChunksAndData:
            return (lTotalSize & SizeMask) - ((Type1.DataOffset.byte3 << 24 | Type1.DataOffset.byte1 << 8) | (Type1.DataOffset.byte0 | Type1.DataOffset.byte2 << 16));
        default:
            return GetTotalSize() - 8;
        }
    }
    int32 ChildCount() const {
        if (GetTotalSize() & ChildChunks) {
            if (GetTotalSize() & DataPieces)
                return Type3.NrChunks.byte3 << 24 | (Type3.NrChunks.byte1 << 8 | Type3.NrChunks.byte2 << 16) | Type3.NrChunks.byte0;
            return Type2.NrChunks.byte3 << 24 | (Type2.NrChunks.byte1 << 8 | Type2.NrChunks.byte2 << 16) | Type2.NrChunks.byte0;
        }
        return 0;
    }
    void *Data() {
        switch (((m_lTotalSize.byte3 << 24 | (m_lTotalSize.byte1 << 8 | m_lTotalSize.byte2 << 16)) | m_lTotalSize.byte0) & TypeMask) {
        case DataPieces:
            return reinterpret_cast<char *>(this) + ((Type1.DataOffset.byte3 << 24 | Type1.DataOffset.byte1 << 8) | (Type1.DataOffset.byte0 | Type1.DataOffset.byte2 << 16));
        case ChildChunks:
            return reinterpret_cast<char *>(this) + ((Type1.DataOffset.byte3 << 24 | Type1.DataOffset.byte1 << 8) | (Type1.DataOffset.byte0 | Type1.DataOffset.byte2 << 16));
        case ChildChunksAndData:
            return reinterpret_cast<char *>(this) + ((Type1.DataOffset.byte3 << 24 | Type1.DataOffset.byte1 << 8) | (Type1.DataOffset.byte0 | Type1.DataOffset.byte2 << 16));
        default:
            return &Type1;
        }
    }
    void *GetData(int32 Name, int32 *NrDataPieces);
    CHUNKFILE *FindChild(int32 Name);
};

typedef char check_chunkfile_align[__alignof__(CHUNKFILE) == 4 ? 1 : -1];

typedef char check_chunkfile_size[sizeof(CHUNKFILE) == 0x18 ? 1 : -1];

class CHUNK;

class CHUNKDATA {
protected:
    CHUNK *Parent;
    CHUNKDATA *Prev;
    CHUNKDATA *Next;
    char *Data;
    int32 Size;

    CHUNKDATA(void *pData, int lSize, CHUNK *pParent, CHUNKDATA *pPrev);
    ~CHUNKDATA();
    void ReplaceData(const void *pData, int lSize);
};

class CHUNK {
protected:
    int32 TotalSize;
    int32 HeaderSize;
    int32 *Header;
    int32 DataListCount;
    CHUNKDATA **DataList;
    CHUNKDATA *DataFirst;
    CHUNKDATA *DataLast;

public:
    int32 Name;
    CHUNK *ChildFirst;
    CHUNK *ChildLast;
    CHUNK *Parent;
    CHUNK *Next;
    CHUNK *Prev;

private:
    virtual void BaseToDerived(CHUNK *pChunk);
    virtual void DerivedToBase(CHUNK *pChunk);
    CHUNKDATA *GetDataPtr(int lIndex);

protected:
    virtual CHUNK *NewChunk(int lName);
    virtual void AddToMem(char **ppMem);
    virtual int32 BuildHeaders(bool bRecursive);

public:
    CHUNK(CHUNK *pParent, CHUNK *pSource);
    CHUNK(int lName, CHUNK *pParent, int lPosition);
    virtual ~CHUNK();
    virtual CHUNK *AddChunk(int lName);
    virtual void AddData(const void *pData, int lSize);
    virtual void AddString(const char *pString);
    virtual void CopyData(CHUNK *pSource, int lIndex);
    virtual int32 CountChildren();
    virtual int32 CountData();
    virtual int32 FindChild(CHUNK *pChild);
    virtual CHUNK *FindChild(int lName);
    virtual CHUNK *GetChild(int lIndex);
    virtual void *GetData(int lIndex);
    virtual int32 GetDataSize(int lIndex);
    virtual int32 GetFileLen();
    virtual int32 GetLong(int lIndex);
    virtual float GetFloat(int lIndex);
    virtual double GetDouble(int lIndex);
    virtual char *GetString(int lIndex);
    virtual char GetChar(int lIndex);
    virtual void InsertData(int lIndex, void *pData, int lSize);
    virtual void Print(int lIndent);
    virtual void RemoveData(int lIndex);
    virtual void ReplaceData(int lIndex, const void *pData, int lSize);
    virtual void SaveToMem(void *pMem, bool bRecursive);
    virtual void SetPosition(CHUNK *pParent, int lPosition);
};

#if defined(OPENBLOOD_TARGET_PS2)
typedef char check_chunkdata_size[sizeof(CHUNKDATA) == 0x14 ? 1 : -1];
typedef char check_chunk_size[sizeof(CHUNK) == 0x38 ? 1 : -1];
#endif

#endif
