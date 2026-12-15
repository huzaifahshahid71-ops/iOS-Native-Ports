#ifndef OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_LOADER_SEQUENCE_SCRIPT_H
#define OPENBLOOD_INCLUDE_ENGINE_ENGINEDATA_LOADER_SEQUENCE_SCRIPT_H

#include "openblood/engine_types.h"
#include "engine/zstdlib/simplexml.h"

enum eREAD_MODE {
    eNOTHING = 0,
    eGATHER_INFO = 1,
    eFILL_STRUCTS = 2
};

struct SPicture_Info {                          // 0x1c
    const char *m_Picture_Name;                 // 0x0
    uint32 m_iPicture_Nr;                       // 0x4
    float m_fPosX;                              // 0x8
    float m_fPosY;                              // 0xc
    float m_fOpacity;                           // 0x10
    float m_fMultiply;                          // 0x14
    static const uint32 eTime = 0;
    static const uint32 eProgress = 1;
    uint32 m_iPosition_Interpolation;           // 0x18
};

struct SKeyFrame_Info {                         // 0x4
    float m_fTime;                              // 0x0
};

class ZLoader_Sequence_Script_Reader : public SimpleXML {
public:
    struct ZLoader_Sequence_Info {
        ZLoader_Sequence_Info();
        ~ZLoader_Sequence_Info();

        uint32 m_iNr_Key_Frames;                        // 0x0
        uint32 m_iPicture_Name_Count;                   // 0x4
        char *m_pPicture_Name_Buffer;                   // 0x8
        uint32 *m_pPicture_Name_Offsets_Buffer;         // 0xc
        SKeyFrame_Info *m_pKey_Frame_Info_Table;        // 0x10
        SPicture_Info *m_pPicture_Info_Table;           // 0x14
    };

    ZLoader_Sequence_Script_Reader();
    ~ZLoader_Sequence_Script_Reader();

    void Clear();
    void Load_Script(ZLoader_Sequence_Info *pLoader_Sequence_Info,
        const char *pScript_Text_Orig, uint32 iScript_Text_Size);
    virtual void startElement(const char *name, const char **atts);
    uint32 Nr_Key_Frames();
    uint32 Nr_Pictures();
    // Inline accessors: the loader reads the two timing values straight out of
    // the parsed reader (the original inlined these to a single lwc1).
    float Full_Progress_Time() const { return m_fFull_Progress_Time; }
    float Last_KeyFrame_Time() const { return m_fLast_KeyFrame_Time; }

private:
    void Add_Picture_Name(const char *pPictureName);
    uint32 Get_Picture_Nr(const char *pPictureName);
    void Fill_Keys_Not_Entered();
    void Get_Cds(float &x, float &y, const char *pszValue);

    float m_fLast_KeyFrame_Time;                    // 0x1ac
    float m_fScreen_Size_X;                         // 0x1b0
    float m_fScreen_Size_Y;                         // 0x1b4
    float m_fFull_Progress_Time;                    // 0x1b8
    eREAD_MODE m_eRead_Mode;                        // 0x1bc
    uint32 m_iNr_Key_Frames;                        // 0x1c0
    uint32 m_iPicture_Name_Count;                   // 0x1c4
    char *m_pPicture_Name_Buffer;                   // 0x1c8
    uint32 m_iPicture_Name_Buffer_Size_Total;       // 0x1cc
    uint32 m_iPicture_Name_Buffer_Size_Used;        // 0x1d0
    uint32 *m_pPicture_Name_Offsets_Buffer;         // 0x1d4
    uint32 m_iPicture_Name_Offsets_Buffer_Size;     // 0x1d8
    float m_fCurrent_Time;                          // 0x1dc
    uint32 m_iCurrent_Key_Frame_Nr;                 // 0x1e0
    ZLoader_Sequence_Info *m_pLoader_Sequence_Info; // 0x1e4
};

#endif
