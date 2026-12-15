#include "engine/enginedata/loader_sequence_script.h"
#include "engine/zstdlib/simplexml.h"
#include "engine/system/debugbreak.h"
#include "openblood/crt.h"

static inline uint32 Picture_Value_Bits(const float *pValue) {
    return *reinterpret_cast<const uint32 *>(pValue);
}

// 0x0014e464: ZLoader_Sequence_Script_Reader::ZLoader_Sequence_Info::ZLoader_Sequence_Info (28 bytes)
ZLoader_Sequence_Script_Reader::ZLoader_Sequence_Info::ZLoader_Sequence_Info() {
    m_iNr_Key_Frames = 0;
    m_iPicture_Name_Count = 0;
    m_pPicture_Name_Buffer = 0;
    m_pPicture_Name_Offsets_Buffer = 0;
    m_pKey_Frame_Info_Table = 0;
    m_pPicture_Info_Table = 0;
}

// 0x0014e480: ZLoader_Sequence_Script_Reader::ZLoader_Sequence_Info::~ZLoader_Sequence_Info (60 bytes)
ZLoader_Sequence_Script_Reader::ZLoader_Sequence_Info::~ZLoader_Sequence_Info() {
    delete m_pPicture_Name_Buffer;
    delete m_pPicture_Name_Offsets_Buffer;
    delete m_pKey_Frame_Info_Table;
    delete m_pPicture_Info_Table;
}

// 0x0014e4bc: ZLoader_Sequence_Script_Reader::ZLoader_Sequence_Script_Reader (112 bytes)
ZLoader_Sequence_Script_Reader::ZLoader_Sequence_Script_Reader() {
    m_eRead_Mode = eNOTHING;
    m_iNr_Key_Frames = 0;
    m_iPicture_Name_Count = 0;
    m_pPicture_Name_Buffer = 0;
    m_iPicture_Name_Buffer_Size_Total = 0;
    m_iPicture_Name_Buffer_Size_Used = 0;
    m_pPicture_Name_Offsets_Buffer = 0;
    m_iPicture_Name_Offsets_Buffer_Size = 0;
    m_fCurrent_Time = -1.0f;
    m_iCurrent_Key_Frame_Nr = 0;
    m_pLoader_Sequence_Info = 0;
    m_fLast_KeyFrame_Time = 0.0f;
    m_fScreen_Size_X = 640.0f;
    m_fScreen_Size_Y = 400.0f;
    m_fFull_Progress_Time = -1.0f;
}

// 0x0014e52c: ZLoader_Sequence_Script_Reader::~ZLoader_Sequence_Script_Reader (32 bytes)
ZLoader_Sequence_Script_Reader::~ZLoader_Sequence_Script_Reader() {
    Clear();
}

// 0x0014e54c: ZLoader_Sequence_Script_Reader::Clear (144 bytes)
void ZLoader_Sequence_Script_Reader::Clear() {
    delete m_pPicture_Name_Buffer;
    delete m_pPicture_Name_Offsets_Buffer;
    m_eRead_Mode = eNOTHING;
    m_iNr_Key_Frames = 0;
    m_iPicture_Name_Count = 0;
    m_pPicture_Name_Buffer = 0;
    m_iPicture_Name_Buffer_Size_Total = 0;
    m_iPicture_Name_Buffer_Size_Used = 0;
    m_pPicture_Name_Offsets_Buffer = 0;
    m_iPicture_Name_Offsets_Buffer_Size = 0;
    m_fCurrent_Time = -1.0f;
    m_iCurrent_Key_Frame_Nr = 0;
    m_pLoader_Sequence_Info = 0;
    m_fLast_KeyFrame_Time = 0.0f;
    m_fScreen_Size_X = 640.0f;
    m_fScreen_Size_Y = 400.0f;
    m_fFull_Progress_Time = -1.0f;
}

// 0x0014e5dc: ZLoader_Sequence_Script_Reader::Load_Script (436 bytes)
void ZLoader_Sequence_Script_Reader::Load_Script(ZLoader_Sequence_Info *pLoader_Sequence_Info,
    const char *pScript_Text_Orig,
    uint32 iScript_Text_Size) {
    Clear();
    m_pLoader_Sequence_Info = pLoader_Sequence_Info;
    char *pScript_Text = new char[iScript_Text_Size];
    memcpy(pScript_Text, pScript_Text_Orig, iScript_Text_Size);
    m_eRead_Mode = eGATHER_INFO;
    m_fCurrent_Time = -1.0f;
    XML_Parse(pScript_Text, iScript_Text_Size, 0);

    m_pLoader_Sequence_Info->m_iNr_Key_Frames = m_iNr_Key_Frames;
    m_pLoader_Sequence_Info->m_iPicture_Name_Count = m_iPicture_Name_Count;
    m_pLoader_Sequence_Info->m_pKey_Frame_Info_Table = new SKeyFrame_Info[m_iNr_Key_Frames];
    memset(m_pLoader_Sequence_Info->m_pKey_Frame_Info_Table, 0xFF,
        m_iNr_Key_Frames * sizeof(SKeyFrame_Info));
    m_pLoader_Sequence_Info->m_pPicture_Info_Table =
        new SPicture_Info[m_iNr_Key_Frames * m_iPicture_Name_Count];
    memset(m_pLoader_Sequence_Info->m_pPicture_Info_Table, 0xFF,
        m_iNr_Key_Frames * m_iPicture_Name_Count * sizeof(SPicture_Info));
    m_pLoader_Sequence_Info->m_pPicture_Name_Buffer = new char[m_iPicture_Name_Buffer_Size_Used];
    memcpy(m_pLoader_Sequence_Info->m_pPicture_Name_Buffer, m_pPicture_Name_Buffer,
        m_iPicture_Name_Buffer_Size_Used);
    m_pLoader_Sequence_Info->m_pPicture_Name_Offsets_Buffer = new uint32[m_iPicture_Name_Count];
    memcpy(m_pLoader_Sequence_Info->m_pPicture_Name_Offsets_Buffer, m_pPicture_Name_Offsets_Buffer,
        m_iPicture_Name_Count * sizeof(uint32));

    m_eRead_Mode = eFILL_STRUCTS;
    m_fCurrent_Time = -1.0f;
    memcpy(pScript_Text, pScript_Text_Orig, iScript_Text_Size);
    XML_Parse(pScript_Text, iScript_Text_Size, 0);
    Fill_Keys_Not_Entered();
    delete pScript_Text;
}

// 0x0014e790: ZLoader_Sequence_Script_Reader::Fill_Keys_Not_Entered (1524 bytes)
void ZLoader_Sequence_Script_Reader::Fill_Keys_Not_Entered() {
    if (!m_pLoader_Sequence_Info->m_iNr_Key_Frames)
        return;
    if (!m_pLoader_Sequence_Info->m_iPicture_Name_Count)
        return;
    if (m_fFull_Progress_Time < 0.0f)
        m_fFull_Progress_Time = m_fLast_KeyFrame_Time;

    uint32 iPicture_Count = m_pLoader_Sequence_Info->m_iPicture_Name_Count;
    for (uint32 iPicture_Nr = 0; iPicture_Nr != iPicture_Count; iPicture_Nr++) {
        SPicture_Info *pKeyFrame_Picture_Info_Table_1 =
            &m_pLoader_Sequence_Info->m_pPicture_Info_Table[iPicture_Nr];
        if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_1->m_fPosX) == 0xFFFFFFFF)
            pKeyFrame_Picture_Info_Table_1->m_fPosX = 0.0f;
        if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_1->m_fPosY) == 0xFFFFFFFF)
            pKeyFrame_Picture_Info_Table_1->m_fPosY = 0.0f;
        if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_1->m_fOpacity) == 0xFFFFFFFF)
            pKeyFrame_Picture_Info_Table_1->m_fOpacity = 1.0f;
        if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_1->m_fMultiply) == 0xFFFFFFFF)
            pKeyFrame_Picture_Info_Table_1->m_fMultiply = 1.0f;
        if (pKeyFrame_Picture_Info_Table_1->m_iPosition_Interpolation == 0xFFFFFFFF)
            pKeyFrame_Picture_Info_Table_1->m_iPosition_Interpolation = SPicture_Info::eTime;

        {
            SPicture_Info *pKeyFrame_Picture_Info_Table_1 =
                &m_pLoader_Sequence_Info->m_pPicture_Info_Table[iPicture_Nr];
            uint32 iPosition_Interpolation =
                pKeyFrame_Picture_Info_Table_1->m_iPosition_Interpolation;
            for (uint32 iKeyFrame_Nr = 0;
                iKeyFrame_Nr < m_pLoader_Sequence_Info->m_iNr_Key_Frames;
                iKeyFrame_Nr++, pKeyFrame_Picture_Info_Table_1 += iPicture_Count) {
                if (pKeyFrame_Picture_Info_Table_1->m_iPosition_Interpolation == 0xFFFFFFFF)
                    pKeyFrame_Picture_Info_Table_1->m_iPosition_Interpolation =
                        iPosition_Interpolation;
                else
                    iPosition_Interpolation =
                        pKeyFrame_Picture_Info_Table_1->m_iPosition_Interpolation;
            }
        }

        {
            float fVal = pKeyFrame_Picture_Info_Table_1->m_fPosX;
            float fTime = 0.0f;
            SPicture_Info *pKeyFrame_Picture_Info_Table_1 =
                &m_pLoader_Sequence_Info->m_pPicture_Info_Table[iPicture_Nr];
            SPicture_Info *pKeyFrame_Picture_Info_Table_2 = pKeyFrame_Picture_Info_Table_1;
            float fTime2 = fTime;
            float fVal2 = fVal;
            for (uint32 iKeyFrame_Nr = 0;
                iKeyFrame_Nr < m_pLoader_Sequence_Info->m_iNr_Key_Frames;
                iKeyFrame_Nr++, pKeyFrame_Picture_Info_Table_1 += iPicture_Count) {
                float fTime1 =
                    m_pLoader_Sequence_Info->m_pKey_Frame_Info_Table[iKeyFrame_Nr].m_fTime;
                if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_1->m_fPosX) == 0xFFFFFFFF) {
                    if (pKeyFrame_Picture_Info_Table_2 && pKeyFrame_Picture_Info_Table_1 >= pKeyFrame_Picture_Info_Table_2) {
                        pKeyFrame_Picture_Info_Table_2 =
                            pKeyFrame_Picture_Info_Table_1 + iPicture_Count;
                        uint32 iKeyFrame_Nr2 = iKeyFrame_Nr + 1;
                        for (; iKeyFrame_Nr2 < m_pLoader_Sequence_Info->m_iNr_Key_Frames;
                            iKeyFrame_Nr2++,
                            pKeyFrame_Picture_Info_Table_2 += iPicture_Count) {
                            if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_2->m_fPosX) != 0xFFFFFFFF) {
                                fTime2 = m_pLoader_Sequence_Info
                                             ->m_pKey_Frame_Info_Table[iKeyFrame_Nr2]
                                             .m_fTime;
                                fVal2 = pKeyFrame_Picture_Info_Table_2->m_fPosX;
                                break;
                            }
                        }
                        if (iKeyFrame_Nr2 >= m_pLoader_Sequence_Info->m_iNr_Key_Frames)
                            pKeyFrame_Picture_Info_Table_2 = 0;
                    }
                    if (pKeyFrame_Picture_Info_Table_1 < pKeyFrame_Picture_Info_Table_2) {
                        fVal = fVal * ((fTime2 - fTime1) / (fTime2 - fTime));
                        fVal = fVal + fVal2 * (fTime1 - fTime) / (fTime2 - fTime);
                        fTime = fTime1;
                    }
                    pKeyFrame_Picture_Info_Table_1->m_fPosX = fVal;
                } else {
                    fVal = pKeyFrame_Picture_Info_Table_1->m_fPosX;
                    fTime = fTime1;
                }
            }
        }
        {
            float fVal = pKeyFrame_Picture_Info_Table_1->m_fPosY;
            float fTime = 0.0f;
            SPicture_Info *pKeyFrame_Picture_Info_Table_1 =
                &m_pLoader_Sequence_Info->m_pPicture_Info_Table[iPicture_Nr];
            SPicture_Info *pKeyFrame_Picture_Info_Table_2 = pKeyFrame_Picture_Info_Table_1;
            float fTime2 = fTime;
            float fVal2 = fVal;
            for (uint32 iKeyFrame_Nr = 0;
                iKeyFrame_Nr < m_pLoader_Sequence_Info->m_iNr_Key_Frames;
                iKeyFrame_Nr++, pKeyFrame_Picture_Info_Table_1 += iPicture_Count) {
                float fTime1 =
                    m_pLoader_Sequence_Info->m_pKey_Frame_Info_Table[iKeyFrame_Nr].m_fTime;
                if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_1->m_fPosY) == 0xFFFFFFFF) {
                    if (pKeyFrame_Picture_Info_Table_2 && pKeyFrame_Picture_Info_Table_1 >= pKeyFrame_Picture_Info_Table_2) {
                        pKeyFrame_Picture_Info_Table_2 =
                            pKeyFrame_Picture_Info_Table_1 + iPicture_Count;
                        uint32 iKeyFrame_Nr2 = iKeyFrame_Nr + 1;
                        for (; iKeyFrame_Nr2 < m_pLoader_Sequence_Info->m_iNr_Key_Frames;
                            iKeyFrame_Nr2++,
                            pKeyFrame_Picture_Info_Table_2 += iPicture_Count) {
                            if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_2->m_fPosY) != 0xFFFFFFFF) {
                                fTime2 = m_pLoader_Sequence_Info
                                             ->m_pKey_Frame_Info_Table[iKeyFrame_Nr2]
                                             .m_fTime;
                                fVal2 = pKeyFrame_Picture_Info_Table_2->m_fPosY;
                                break;
                            }
                        }
                        if (iKeyFrame_Nr2 >= m_pLoader_Sequence_Info->m_iNr_Key_Frames)
                            pKeyFrame_Picture_Info_Table_2 = 0;
                    }
                    if (pKeyFrame_Picture_Info_Table_1 < pKeyFrame_Picture_Info_Table_2) {
                        fVal = fVal * ((fTime2 - fTime1) / (fTime2 - fTime));
                        fVal = fVal + fVal2 * (fTime1 - fTime) / (fTime2 - fTime);
                        fTime = fTime1;
                    }
                    pKeyFrame_Picture_Info_Table_1->m_fPosY = fVal;
                } else {
                    fVal = pKeyFrame_Picture_Info_Table_1->m_fPosY;
                    fTime = fTime1;
                }
            }
        }
        {
            float fVal = pKeyFrame_Picture_Info_Table_1->m_fOpacity;
            float fTime = 0.0f;
            SPicture_Info *pKeyFrame_Picture_Info_Table_1 =
                &m_pLoader_Sequence_Info->m_pPicture_Info_Table[iPicture_Nr];
            SPicture_Info *pKeyFrame_Picture_Info_Table_2 = pKeyFrame_Picture_Info_Table_1;
            float fTime2 = fTime;
            float fVal2 = fVal;
            for (uint32 iKeyFrame_Nr = 0;
                iKeyFrame_Nr < m_pLoader_Sequence_Info->m_iNr_Key_Frames;
                iKeyFrame_Nr++, pKeyFrame_Picture_Info_Table_1 += iPicture_Count) {
                float fTime1 =
                    m_pLoader_Sequence_Info->m_pKey_Frame_Info_Table[iKeyFrame_Nr].m_fTime;
                if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_1->m_fOpacity) == 0xFFFFFFFF) {
                    if (pKeyFrame_Picture_Info_Table_2 && pKeyFrame_Picture_Info_Table_1 >= pKeyFrame_Picture_Info_Table_2) {
                        pKeyFrame_Picture_Info_Table_2 =
                            pKeyFrame_Picture_Info_Table_1 + iPicture_Count;
                        uint32 iKeyFrame_Nr2 = iKeyFrame_Nr + 1;
                        for (; iKeyFrame_Nr2 < m_pLoader_Sequence_Info->m_iNr_Key_Frames;
                            iKeyFrame_Nr2++,
                            pKeyFrame_Picture_Info_Table_2 += iPicture_Count) {
                            if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_2->m_fOpacity) != 0xFFFFFFFF) {
                                fTime2 = m_pLoader_Sequence_Info
                                             ->m_pKey_Frame_Info_Table[iKeyFrame_Nr2]
                                             .m_fTime;
                                fVal2 = pKeyFrame_Picture_Info_Table_2->m_fOpacity;
                                break;
                            }
                        }
                        if (iKeyFrame_Nr2 >= m_pLoader_Sequence_Info->m_iNr_Key_Frames)
                            pKeyFrame_Picture_Info_Table_2 = 0;
                    }
                    if (pKeyFrame_Picture_Info_Table_1 < pKeyFrame_Picture_Info_Table_2) {
                        fVal = fVal * ((fTime2 - fTime1) / (fTime2 - fTime));
                        fVal = fVal + fVal2 * (fTime1 - fTime) / (fTime2 - fTime);
                        fTime = fTime1;
                    }
                    pKeyFrame_Picture_Info_Table_1->m_fOpacity = fVal;
                } else {
                    fVal = pKeyFrame_Picture_Info_Table_1->m_fOpacity;
                    fTime = fTime1;
                }
            }
        }
        {
            float fVal = pKeyFrame_Picture_Info_Table_1->m_fMultiply;
            float fTime = 0.0f;
            SPicture_Info *pKeyFrame_Picture_Info_Table_1 =
                &m_pLoader_Sequence_Info->m_pPicture_Info_Table[iPicture_Nr];
            SPicture_Info *pKeyFrame_Picture_Info_Table_2 = pKeyFrame_Picture_Info_Table_1;
            float fTime2 = fTime;
            float fVal2 = fVal;
            for (uint32 iKeyFrame_Nr = 0;
                iKeyFrame_Nr < m_pLoader_Sequence_Info->m_iNr_Key_Frames;
                iKeyFrame_Nr++, pKeyFrame_Picture_Info_Table_1 += iPicture_Count) {
                float fTime1 =
                    m_pLoader_Sequence_Info->m_pKey_Frame_Info_Table[iKeyFrame_Nr].m_fTime;
                if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_1->m_fMultiply) == 0xFFFFFFFF) {
                    if (pKeyFrame_Picture_Info_Table_2 && pKeyFrame_Picture_Info_Table_1 >= pKeyFrame_Picture_Info_Table_2) {
                        pKeyFrame_Picture_Info_Table_2 =
                            pKeyFrame_Picture_Info_Table_1 + iPicture_Count;
                        uint32 iKeyFrame_Nr2 = iKeyFrame_Nr + 1;
                        for (; iKeyFrame_Nr2 < m_pLoader_Sequence_Info->m_iNr_Key_Frames;
                            iKeyFrame_Nr2++,
                            pKeyFrame_Picture_Info_Table_2 += iPicture_Count) {
                            if (Picture_Value_Bits(&pKeyFrame_Picture_Info_Table_2->m_fMultiply) != 0xFFFFFFFF) {
                                fTime2 = m_pLoader_Sequence_Info
                                             ->m_pKey_Frame_Info_Table[iKeyFrame_Nr2]
                                             .m_fTime;
                                fVal2 = pKeyFrame_Picture_Info_Table_2->m_fMultiply;
                                break;
                            }
                        }
                        if (iKeyFrame_Nr2 >= m_pLoader_Sequence_Info->m_iNr_Key_Frames)
                            pKeyFrame_Picture_Info_Table_2 = 0;
                    }
                    if (pKeyFrame_Picture_Info_Table_1 < pKeyFrame_Picture_Info_Table_2) {
                        fVal = fVal * ((fTime2 - fTime1) / (fTime2 - fTime));
                        fVal = fVal + fVal2 * (fTime1 - fTime) / (fTime2 - fTime);
                        fTime = fTime1;
                    }
                    pKeyFrame_Picture_Info_Table_1->m_fMultiply = fVal;
                } else {
                    fVal = pKeyFrame_Picture_Info_Table_1->m_fMultiply;
                    fTime = fTime1;
                }
            }
        }
    }
}

// 0x0014ed84: ZLoader_Sequence_Script_Reader::Add_Picture_Name (416 bytes)
void ZLoader_Sequence_Script_Reader::Add_Picture_Name(const char *pPictureName) {
    for (uint32 i = 0; i != m_iPicture_Name_Count; i++) {
        if (!strcasecmp(m_pPicture_Name_Buffer + m_pPicture_Name_Offsets_Buffer[i], pPictureName))
            return;
    }

    if (m_iPicture_Name_Offsets_Buffer_Size == m_iPicture_Name_Count) {
        if (m_iPicture_Name_Offsets_Buffer_Size == 0) {
            m_iPicture_Name_Offsets_Buffer_Size = 128;
            m_pPicture_Name_Offsets_Buffer = new uint32[m_iPicture_Name_Offsets_Buffer_Size];
        } else {
            uint32 iNew_Size = m_iPicture_Name_Offsets_Buffer_Size * 2;
            uint32 *pPicture_Name_Offsets_Buffer = new uint32[iNew_Size];
            memcpy(pPicture_Name_Offsets_Buffer, m_pPicture_Name_Offsets_Buffer,
                m_iPicture_Name_Offsets_Buffer_Size * sizeof(uint32));
            delete m_pPicture_Name_Offsets_Buffer;
            m_pPicture_Name_Offsets_Buffer = pPicture_Name_Offsets_Buffer;
            m_iPicture_Name_Offsets_Buffer_Size = iNew_Size;
        }
    }

    m_pPicture_Name_Offsets_Buffer[m_iPicture_Name_Count] = m_iPicture_Name_Buffer_Size_Used;
    m_iPicture_Name_Count++;

    if (m_iPicture_Name_Buffer_Size_Used + strlen(pPictureName) + 1 > m_iPicture_Name_Buffer_Size_Total) {
        if (m_iPicture_Name_Buffer_Size_Total == 0) {
            m_iPicture_Name_Buffer_Size_Total = 1024;
            m_pPicture_Name_Buffer = new char[1024];
        } else {
            uint32 iNew_Size = m_iPicture_Name_Buffer_Size_Total * 2;
            char *pPicture_Name_Buffer = new char[iNew_Size];
            memcpy(pPicture_Name_Buffer, m_pPicture_Name_Buffer, m_iPicture_Name_Buffer_Size_Used);
            delete m_pPicture_Name_Buffer;
            m_pPicture_Name_Buffer = pPicture_Name_Buffer;
            m_iPicture_Name_Buffer_Size_Total = iNew_Size;
        }
    }

    strcpy(m_pPicture_Name_Buffer + m_iPicture_Name_Buffer_Size_Used, pPictureName);
    m_iPicture_Name_Buffer_Size_Used += strlen(pPictureName) + 1;
}

// 0x0014ef24: ZLoader_Sequence_Script_Reader::Get_Picture_Nr (132 bytes)
uint32 ZLoader_Sequence_Script_Reader::Get_Picture_Nr(const char *pPictureName) {
    for (uint32 i = 0; i != m_iPicture_Name_Count; i++) {
        if (!strcasecmp(m_pPicture_Name_Buffer + m_pPicture_Name_Offsets_Buffer[i], pPictureName))
            return i;
    }
    ZDebugBreak();
    return 0;
}

// 0x0014efa8: ZLoader_Sequence_Script_Reader::startElement (1028 bytes)
void ZLoader_Sequence_Script_Reader::startElement(const char *name, const char **atts) {
    const char *pszValue;

    if (m_eRead_Mode == eGATHER_INFO) {
        if (!strcmp("Loader_Sequence_Script", name))
            return;

        if (!strcmp("Key_Frame", name)) {
            pszValue = GetAttr(atts, "Time");
            if (!pszValue) {
                m_fCurrent_Time = -1.0f;
                return;
            }
            float fTime = atof(pszValue);
            m_fCurrent_Time = fTime;
            if (m_iNr_Key_Frames == 0) {
                if (fTime != 0.0f)
                    m_iNr_Key_Frames = 1;
            }
            m_iNr_Key_Frames++;
        } else if (!strcmp("Picture_Settings", name)) {
            if (m_fCurrent_Time == -1.0f)
                return;
            pszValue = GetAttr(atts, "Picture");
            if (!pszValue)
                return;
            Add_Picture_Name(pszValue);
        }
    } else if (m_eRead_Mode == eFILL_STRUCTS) {
        if (!strcmp("Loader_Sequence_Script", name))
            return;

        if (!strcmp("Key_Frame", name)) {
            pszValue = GetAttr(atts, "Time");
            if (!pszValue) {
                m_fCurrent_Time = -1.0f;
                return;
            }
            float fTime = atof(pszValue);
            m_fCurrent_Time = fTime;
            if (m_fLast_KeyFrame_Time < fTime)
                m_fLast_KeyFrame_Time = fTime;
            if (m_iCurrent_Key_Frame_Nr == 0) {
                if (m_fCurrent_Time != 0.0f) {
                    m_iCurrent_Key_Frame_Nr = 1;
                    m_pLoader_Sequence_Info->m_pKey_Frame_Info_Table[0].m_fTime = 0.0f;
                }
            }
            m_pLoader_Sequence_Info->m_pKey_Frame_Info_Table[m_iCurrent_Key_Frame_Nr].m_fTime =
                m_fCurrent_Time;
            m_iCurrent_Key_Frame_Nr++;
        } else if (!strcmp("Picture_Settings", name)) {
            if (m_fCurrent_Time == -1.0f)
                return;
            pszValue = GetAttr(atts, "Picture");
            if (!pszValue)
                return;
            uint32 iPicture_Nr = Get_Picture_Nr(pszValue);
            SPicture_Info *pPicture_Info = &m_pLoader_Sequence_Info->m_pPicture_Info_Table[(m_iCurrent_Key_Frame_Nr - 1) * m_iPicture_Name_Count + iPicture_Nr];
            pPicture_Info->m_iPicture_Nr = iPicture_Nr;
            pszValue = GetAttr(atts, "Position");
            if (pszValue) {
                float fPosX = 0.0f;
                float fPosY = 0.0f;
                Get_Cds(fPosX, fPosY, pszValue);
                pPicture_Info->m_fPosX = fPosX;
                pPicture_Info->m_fPosY = fPosY;
            }
            pszValue = GetAttr(atts, "Opacity");
            if (pszValue)
                pPicture_Info->m_fOpacity = atof(pszValue);
            pszValue = GetAttr(atts, "Multiply");
            if (pszValue)
                pPicture_Info->m_fMultiply = atof(pszValue);
            pszValue = GetAttr(atts, "Position_Interpolation");
            if (pszValue) {
                if (!strcmp(pszValue, "Time"))
                    pPicture_Info->m_iPosition_Interpolation = SPicture_Info::eTime;
                else if (!strcmp(pszValue, "Progress"))
                    pPicture_Info->m_iPosition_Interpolation = SPicture_Info::eProgress;
            }
        } else if (!strcmp("Screen", name)) {
            pszValue = GetAttr(atts, "Screen_Size");
            if (pszValue)
                Get_Cds(m_fScreen_Size_X, m_fScreen_Size_Y, pszValue);
            pszValue = GetAttr(atts, "Full_Progress_Time");
            if (pszValue)
                m_fFull_Progress_Time = atof(pszValue);
        }
    }
}

// 0x0014f3ac: ZLoader_Sequence_Script_Reader::Get_Cds (236 bytes)
void ZLoader_Sequence_Script_Reader::Get_Cds(float &x, float &y, const char *pszValue) {
    uint32 len = strlen(pszValue);
    char *Pos = static_cast<char *>(__builtin_alloca(len + 1));
    memcpy(Pos, pszValue, len + 1);
    char *PosX = Pos;
    char *PosY = Pos;
    for (uint32 i = 0; i != len; i++) {
        if (Pos[i] == ',') {
            Pos[i] = 0;
            PosY = &Pos[i + 1];
            break;
        }
    }
    x = atof(PosX);
    y = atof(PosY);
}

// 0x0043d1c4: SimpleXML::endElement (8 bytes)
void SimpleXML::endElement(const char *name) {}

