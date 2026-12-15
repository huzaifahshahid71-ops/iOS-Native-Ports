#include "engine/system/sysfile.h"
#include "engine/zstdlib/reftab.h"
#include "engine/zstdlib/filesystem.h"
#include "engine/zstdlib/iozip.h"
#include "engine/system/sysinterface.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/ccom.h"
#include "openblood/crt.h"
#include "common/zstl/zstlstring.h"
#include "engine/enginedata/enginedatabase.h"

// 0x00128484: ZSysFile::ZSysFile (68 bytes)
ZSysFile::ZSysFile() {
    m_pBigFiles = 0;
    m_pLoadFilter = 0;
}

// 0x001284c8: ZSysFile::~ZSysFile (92 bytes)
ZSysFile::~ZSysFile() {
    RemoveAllBigs();
    delete m_pLoadFilter;
}

// 0x00128524: ZSysFile::~ZSysFile (92 bytes)

// 0x00128580: ZSysFile::~ZSysFile (96 bytes)

// 0x001285e0: ZSysFile::MakeDirNested (284 bytes)
void ZSysFile::MakeDirNested(const char *DirName) {
    char *my_dir_name = new char[strlen(DirName) + 1];
    strcpy(my_dir_name, DirName);
    if (my_dir_name[strlen(DirName) - 1] == '\\' || my_dir_name[strlen(DirName) - 1] == '/')
        my_dir_name[strlen(DirName) - 1] = 0;
    char *parent_dir = my_dir_name;
    while ((parent_dir = strpbrk(parent_dir, "/\\")) != 0) {
        *parent_dir = 0;
        if (strpbrk(my_dir_name, "/\\"))
            MakeDir(my_dir_name);
        *parent_dir++ = '/';
    }
    MakeDir(my_dir_name);
    delete my_dir_name;
}

// 0x001286fc: ZSysFile::IsLoadedByLoadfilter (252 bytes)
bool ZSysFile::IsLoadedByLoadfilter(const char *pFileName) {
    if (m_pLoadFilter) {
        const char *pExt = strrchr(pFileName, '.');
        if (!pExt)
            return false;
        if (m_pLoadFilter) {
            RefRun RRun;
            m_pLoadFilter->RunInitNxtRef(&RRun);
            REF Ref = m_pLoadFilter->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                const char *filter = reinterpret_cast<const char *>(Ref);
                if (strchr(filter, '*')) {
                    if (!striwcmp(pFileName, filter))
                        return true;
                } else if (!strcasecmp(pExt, filter)) {
                    return true;
                }
                Ref = m_pLoadFilter->RunNxtRef(&RRun);
            }
        }
    }
    return false;
}

// 0x001287f8: ZSysFile::RemoveSysPath (404 bytes)
const char *ZSysFile::RemoveSysPath(const char *pFileName) {
    if (m_pLoadFilter) {
        SetFilenameMangling(true);
        const char *pExt = strrchr(pFileName, '.');
        if (!pExt)
            return 0;
        if (m_pLoadFilter) {
            RefRun RRun;
            m_pLoadFilter->RunInitNxtRef(&RRun);
            REF Ref = m_pLoadFilter->RunNxtRef(&RRun);
            while (RRun._RunPtr) {
                const char *filter = reinterpret_cast<const char *>(Ref);
                if (strchr(filter, '*')) {
                    if (!striwcmp(pFileName, filter))
                        return 0;
                } else if (!strcasecmp(pExt, filter)) {
                    SetFilenameMangling(false);
                    return 0;
                }
                Ref = m_pLoadFilter->RunNxtRef(&RRun);
            }
        }
    }
    const char *pWorkPath = g_pSysInterface->m_sProjectPath;
    if (!pWorkPath || !*pWorkPath)
        return pFileName;
    uint32 lLength = strlen(pWorkPath);
    if (strlen(pFileName) >= lLength && !memicmp(pWorkPath, pFileName, lLength)) {
        pFileName += lLength;
        if (*pFileName == '\\')
            ++pFileName;
    }
    return pFileName;
}

// 0x0012898c: ZSysFile::SetLoadFilter (236 bytes)
void ZSysFile::SetLoadFilter(const char *pLoadFilter) {
    if (!m_pLoadFilter)
        m_pLoadFilter = new STRREFTAB(8, 0);
    MYSTR sFilter = pLoadFilter;
    char *pFilter = sFilter;
    while (*pFilter) {
        char *pFilterEnd = strchr(pFilter, ';');
        if (!pFilterEnd) {
            m_pLoadFilter->AddStr(pFilter);
            break;
        }
        *pFilterEnd = 0;
        m_pLoadFilter->AddStr(pFilter);
        pFilter = pFilterEnd + 1;
    }
}

// 0x00128a78: ZSysFile::RemoveLoadFilter (48 bytes)
void ZSysFile::RemoveLoadFilter(const char *pExtension) {
    if (m_pLoadFilter)
        m_pLoadFilter->RemoveStr(pExtension);
}

// 0x00128aa8: ZSysFile::LoadWholeSceneZip (44 bytes)
void ZSysFile::LoadWholeSceneZip(const char *pFileName) {
    g_pSysFile->UseBig(pFileName, true);
}

// 0x00128ad4: ZSysFile::CreateZipFile (212 bytes)
FsZip_t *ZSysFile::CreateZipFile(const char *name) {
    FsZip_t *pZip = new FsZip_t;
    char *pathname = new char[strlen(name) + 1];
    strcpy(pathname, name);
    char *lastslash = strrchr(pathname, '\\');
    if (!lastslash)
        lastslash = strrchr(pathname, '/');
    if (lastslash) {
        *lastslash = 0;
        MakeDirNested(pathname);
    }
    delete pathname;
    pZip->initFS(name, IOFS_CREATE);
    return pZip;
}

// 0x00128ba8: ZSysFile::CloseZipFile (64 bytes)
void ZSysFile::CloseZipFile(IOFilesystem_t *pZfs) {
    pZfs->unloadFS();
    delete pZfs;
}

// 0x00128be8: ZSysFile::AddToZipFile (44 bytes)
void ZSysFile::AddToZipFile(IOFilesystem_t *pZipfs, const char *name, const void *pData, uint32 lSize) {
    pZipfs->Add(name, 0, const_cast<void *>(pData), lSize);
}

// 0x00128c14: ZSysFile::CheckOtherZipExt (608 bytes)
bool ZSysFile::CheckOtherZipExt(const char *pName, const char *extList) {
    MYSTR sFileName = pName;
    uint32 lLength = sFileName.Length();
    for (uint32 a = 0; a != lLength; a++) {
        if (static_cast<char *>(sFileName)[a] == '/')
            static_cast<char *>(sFileName)[a] = '\\';
    }
    IOFilesystem_t *pZfs = 0;
    RefRun RRun;
    if (m_pBigFiles) {
        m_pBigFiles->RunInitNxtRef(&RRun);
        for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
            pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
            IOFilesystem_t *pzipfs = reinterpret_cast<IOFilesystem_t *>(*pRef);
            if (!strcasecmp(pzipfs->fsName, sFileName)) {
                pZfs = pzipfs;
                break;
            }
        }
    }
    if (!pZfs)
        return false;
    STRREFTAB rtFiles(0x100, 0);
    pZfs->GetDirectory(&rtFiles);
    const char *ptrSep;
    REF *pRefString;
    char buffer[1024];
    rtFiles.RunInitNxtRef(&RRun);
    for (pRefString = rtFiles.RunNxtRefPtr(&RRun); pRefString != 0;
        pRefString = rtFiles.RunNxtRefPtr(&RRun)) {
        strcpy(buffer, "*.");
        const char *ptr = extList;
        const char *pStr = reinterpret_cast<const char *>(*pRefString);
        while (ptr) {
            ptrSep = strchr(ptr, ',');
            if (ptrSep) {
                strncpy(buffer + 2, ptr, ptrSep - ptr);
                buffer[2 + (ptrSep - ptr)] = 0;
                ptr = ptrSep + 1;
            } else {
                strcpy(buffer + 2, ptr);
                if (striwcmp(pStr, buffer))
                    ptr = 0;
                break;
            }
            if (striwcmp(pStr, buffer))
                continue;
            break;
        }
        if (ptr)
            continue;
        return true;
    }
    return false;
}

// 0x00128e74: ZSysFile::AddExclusiveAllFiles (1016 bytes)
void ZSysFile::AddExclusiveAllFiles(CHUNK *pChunk, const char *exclusiveList) {
    if (!m_pBigFiles)
        return;
    if (m_pBigFiles) {
        RefRun RRun;
        m_pBigFiles->RunInitNxtRef(&RRun);
        for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
            pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
            IOFilesystem_t *pzipfs = reinterpret_cast<IOFilesystem_t *>(*pRef);
            STRREFTAB rtFiles(0x100, 0);
            pzipfs->GetDirectory(&rtFiles);
            if (!exclusiveList) {
                ZDebugBreak();
            } else {
                char buffer[1024];
                RefRun RRun;
                REF *pRefString;
                const char *ptrSep;
                rtFiles.RunInitNxtRef(&RRun);
                for (pRefString = rtFiles.RunNxtRefPtr(&RRun); pRefString != 0;
                    pRefString = rtFiles.RunNxtRefPtr(&RRun)) {
                    const char *ptr = exclusiveList;
                    const char *pStr = reinterpret_cast<const char *>(*pRefString);
                    strcpy(buffer, "*.");
                    while (ptr) {
                        ptrSep = strchr(ptr, ',');
                        uint32 lExtLength = ptrSep - ptr;
                        if (ptrSep) {
                            strncpy(buffer + 2, ptr, lExtLength);
                            ptr = ptrSep + 1;
                            buffer[2 + lExtLength] = 0;
                        } else {
                            strcpy(buffer + 2, ptr);
                            ptr = 0;
                        }
                        if (!striwcmp(pStr, buffer)) {
                            pStr = 0;
                            break;
                        }
                    }
                    if (!pStr)
                        continue;
                    bool bLoadFromZip = true;
                    if (!RemoveSysPath(pStr)) {
                        MYSTR sFileName = ConvertFileNameFromZipToHD(pStr);
                        int32 lSize = GetSize(sFileName, true);
                        if (lSize != -1) {
                            char *pBuf = new char[lSize];
                            if (lSize == Load(sFileName, pBuf, lSize, 0, true)) {
                                CHUNK *pFileChunk = pChunk->AddChunk(1);
                                uint32 lFileNameLength = strlen(pStr);
                                char NormalizedFileName[512];
                                for (uint32 i = 0; i != lFileNameLength + 1; i++) {
                                    if (pStr[i] == '/')
                                        NormalizedFileName[i] = '\\';
                                    else
                                        NormalizedFileName[i] = pStr[i];
                                }
                                pFileChunk->AddString(NormalizedFileName);
                                bLoadFromZip = false;
                                CHUNK *pFileData = pFileChunk->AddChunk(lSize);
                                pFileData->AddData(pBuf, lSize);
                            }
                            delete pBuf;
                        }
                    }
                    if (!bLoadFromZip)
                        continue;
                    int32 fsize = pzipfs->GetSize(pStr);
                    char *pBuf = new char[fsize];
                    pzipfs->Load(pStr, pBuf, fsize, 0);
                    CHUNK *pFileChunk = pChunk->AddChunk(1);
                    uint32 lFileNameLength = strlen(pStr);
                    char NormalizedFileName[512];
                    for (uint32 i = 0; i != lFileNameLength + 1; i++) {
                        if (pStr[i] == '/')
                            NormalizedFileName[i] = '\\';
                        else
                            NormalizedFileName[i] = pStr[i];
                    }
                    pFileChunk->AddString(NormalizedFileName);
                    CHUNK *pFileData = pFileChunk->AddChunk(fsize);
                    pFileData->AddData(pBuf, fsize);
                    delete pBuf;
                }
            }
        }
    }
}

// 0x0012926c: ZSysFile::SyncCloseBig (304 bytes)
void ZSysFile::SyncCloseBig(const char *pName) {
    if (!m_pBigFiles)
        return;
    MYSTR sFilter = pName;
    for (uint32 a = 0; a != sFilter.Length(); a++) {
        if (static_cast<char *>(sFilter)[a] == '\\')
            static_cast<char *>(sFilter)[a] = '/';
    }
    if (m_pBigFiles) {
        RefRun RRun;
        m_pBigFiles->RunInitNxtRef(&RRun);
        for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
            pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
            IOFilesystem_t *pzipfs = reinterpret_cast<IOFilesystem_t *>(*pRef);
            if (!strcasecmp(pzipfs->fsName, sFilter))
                pzipfs->SyncClose();
        }
    }
}

// 0x0012939c: ZSysFile::SyncOpenBig (304 bytes)
void ZSysFile::SyncOpenBig(const char *pName) {
    if (!m_pBigFiles)
        return;
    MYSTR sFilter = pName;
    for (uint32 a = 0; a != sFilter.Length(); a++) {
        if (static_cast<char *>(sFilter)[a] == '\\')
            static_cast<char *>(sFilter)[a] = '/';
    }
    if (m_pBigFiles) {
        RefRun RRun;
        m_pBigFiles->RunInitNxtRef(&RRun);
        for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
            pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
            IOFilesystem_t *pzipfs = reinterpret_cast<IOFilesystem_t *>(*pRef);
            if (!strcasecmp(pzipfs->fsName, sFilter))
                pzipfs->SyncOpen();
        }
    }
}

// 0x001294cc: ZSysFile::CreateListOfBigFileSizes (288 bytes)
void ZSysFile::CreateListOfBigFileSizes(REFTAB *prtBigFilesSizes) {
    if (!m_pBigFiles)
        return;
    RefRun RRun;
    m_pBigFiles->RunInitNxtRef(&RRun);
    for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
        pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
        MYSTR sName;
        sName = reinterpret_cast<IOFilesystem_t *>(*pRef)->fsName;
        long int lFileSize = g_pSysFile->GetSize(sName, false);
        prtBigFilesSizes->Add(lFileSize < 0 ? 0 : lFileSize);
    }
}

// 0x001295ec: ZSysFile::UseBig (40 bytes)
bool ZSysFile::UseBig(const char *pFileName, bool bLoadWhole) {
    AddBig(pFileName, bLoadWhole);
    return true;
}

// 0x00129614: ZSysFile::UseBig (160 bytes)
bool ZSysFile::UseBig(CHUNKFILE *pChunkBigFile, const char *pName) {
    if (!m_pBigFiles)
        m_pBigFiles = new LINKREFTAB(4, 1);
    ZBigFile *pBigFile = new ZBigFile(pChunkBigFile, pName);
    m_pBigFiles->AddStart(reinterpret_cast<REF>(pBigFile));
    return true;
}

// 0x001296b4: ZSysFile::BigLoaded (296 bytes)
bool ZSysFile::BigLoaded(const char *pFileName) {
    MYSTR sFileName = pFileName;
    for (uint32 a = 0; a != sFileName.Length(); a++) {
        if (static_cast<char *>(sFileName)[a] == '\\')
            static_cast<char *>(sFileName)[a] = '/';
    }
    if (m_pBigFiles) {
        RefRun RRun;
        m_pBigFiles->RunInitNxtRef(&RRun);
        for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
            pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
            char *pBigFileName = reinterpret_cast<IOFilesystem_t *>(*pRef)->fsName;
            if (!strcasecmp(sFileName, pBigFileName))
                return true;
        }
    }
    return false;
}

// 0x001297dc: ZSysFile::InvalidateZipFile (184 bytes)
void ZSysFile::InvalidateZipFile(const char *pFileName) {
    if (!m_pBigFiles)
        return;
    RefRun RRun;
    m_pBigFiles->RunInitNxtRef(&RRun);
    for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
        pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
        const char *pName = RemoveSysPath(pFileName);
        if (pName) {
            IOFilesystem_t *pzipfs = reinterpret_cast<IOFilesystem_t *>(*pRef);
            pzipfs->InvalidateFile(pName);
        }
    }
}

// 0x00129894: ZSysFile::AddBig (568 bytes)
REF *ZSysFile::AddBig(const char *pFileName, bool bLoadWhole) {
    MYSTR sFileName = pFileName;
    uint32 lLength = sFileName.Length();
    for (uint32 a = 0; a != lLength; a++) {
        if (static_cast<char *>(sFileName)[a] == '\\')
            static_cast<char *>(sFileName)[a] = '/';
    }
    MYSTR sName(sFileName);
    char *pNameExt = strrchr(sName, '.');
    if (pNameExt) {
        memcpy(pNameExt, ".ZIP", sizeof(".ZIP") - 1);
        if (!BigLoaded(sName)) {
            if (Exists(sName, true)) {
                if (!m_pBigFiles)
                    m_pBigFiles = new LINKREFTAB(4, 1);
                FsZip_t *pZip = new FsZip_t;
                if (pZip->initFS(sName, bLoadWhole ? IOFS_PRECACHE : IOFS_READONLY)) {
                    REF *pRef;
                    RefRun RRun;
                    if (m_pBigFiles) {
                        m_pBigFiles->RunInitNxtRef(&RRun);
                        for (pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
                            pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
                            IOFilesystem_t *pIOFilesystem = reinterpret_cast<IOFilesystem_t *>(*pRef);
                            pIOFilesystem->invalidateRedundantFiles(*pZip);
                        }
                    }
                    pRef = m_pBigFiles->AddStart(reinterpret_cast<REF>(pZip));
                    return pRef;
                }
            }
        }
    }
    return 0;
}

// 0x00129acc: ZSysFile::RemoveBig (412 bytes)
// Copy-initialising the MYSTR keeps the copy temporary the reference
// constructs; the unit needs the per-function flag for it.
bool ZSysFile::RemoveBig(const char *pFileName) {
    MYSTR sFileName = pFileName;
    uint32 lLength = sFileName.Length();
    for (uint32 a = 0; a != lLength; a++) {
        if (static_cast<char *>(sFileName)[a] == '/')
            static_cast<char *>(sFileName)[a] = '\\';
    }
    if (m_pBigFiles) {
        RefRun RRun;
        m_pBigFiles->RunInitNxtRef(&RRun);
        for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
            pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
            if (!strcasecmp(sFileName, reinterpret_cast<IOFilesystem_t *>(*pRef)->fsName)) {
                IOFilesystem_t *pzipfs = reinterpret_cast<IOFilesystem_t *>(*pRef);
                pzipfs->unloadFS();
                delete pzipfs;
                m_pBigFiles->RunDelRef(&RRun);
                if (!m_pBigFiles->Count()) {
                    delete m_pBigFiles;
                    m_pBigFiles = 0;
                }
                return true;
            }
        }
    }
    return false;
}

// 0x00129c68: ZSysFile::RemoveAllBigs (252 bytes)
void ZSysFile::RemoveAllBigs() {
    if (m_pBigFiles) {
        RefRun RRun;
        m_pBigFiles->RunInitNxtRef(&RRun);
        for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
            pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
            IOFilesystem_t *pzipfs = reinterpret_cast<IOFilesystem_t *>(*pRef);
            pzipfs->unloadFS();
            delete pzipfs;
            m_pBigFiles->RunDelRef(&RRun);
        }
    }
    if (m_pBigFiles && !m_pBigFiles->Count()) {
        delete m_pBigFiles;
        m_pBigFiles = 0;
    }
}

// 0x00129d64: ZSysFile::GetZipFile (168 bytes)
IOFilesystem_t *ZSysFile::GetZipFile(const char *pName) {
    if (!pName || !m_pBigFiles)
        return 0;
    RefRun RRun;
    m_pBigFiles->RunInitNxtRef(&RRun);
    for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
        pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
        IOFilesystem_t *pzipfs = reinterpret_cast<IOFilesystem_t *>(*pRef);
        if (pzipfs->Exists(pName))
            return pzipfs;
    }
    return 0;
}

// 0x00129e0c: ZSysFile::ExistsInZip (68 bytes)
bool ZSysFile::ExistsInZip(const char *pFileName) {
    return GetZipFile(RemoveSysPath(pFileName)) != 0;
}

// 0x00129e50: ZSysFile::PrintBigFiles (116 bytes)
void ZSysFile::PrintBigFiles() {
    if (!m_pBigFiles)
        return;
    RefRun RRun;
    m_pBigFiles->RunInitNxtRef(&RRun);
    for (REF *pRef = m_pBigFiles->RunNxtRefPtr(&RRun); pRef != 0;
        pRef = m_pBigFiles->RunNxtRefPtr(&RRun)) {
        IOFilesystem_t *pzipfs = reinterpret_cast<IOFilesystem_t *>(*pRef);
        pzipfs->Exists("Pack.*");
    }
}

// 0x00129ec4: ZSysFile::ConvertFilename (68 bytes)
MYSTR ZSysFile::ConvertFilename(const char *pszFilename) {
    MYSTR filename(pszFilename);
    return filename;
}

// 0x00129f08: ZSysFile::SetSaveGamePath (136 bytes)
void ZSysFile::SetSaveGamePath(const char *pszSaveGamePath) {
    m_sSaveGamePath = pszSaveGamePath;
    static_cast<CGlobalCom *>(g_pGlobalCom)->SetVal("SavePath", 8, m_sSaveGamePath, m_sSaveGamePath.Length());
}

// 0x00129f90: ZSysFile::SetSaveGameName (136 bytes)
void ZSysFile::SetSaveGameName(const char *pszSaveGameName) {
    m_sSaveGameName = pszSaveGameName;
    static_cast<CGlobalCom *>(g_pGlobalCom)->SetVal("SaveName", 8, m_sSaveGameName, m_sSaveGameName.Length());
}

// 0x0012a018: ZSysFile::RestoreSaveGamePath (148 bytes)
void ZSysFile::RestoreSaveGamePath() {
    char pszTempString[128];
    for (int32 i = 0; i < 128; i++)
        pszTempString[i] = 0;
    static_cast<CGlobalCom *>(g_pGlobalCom)->GetVal(pszTempString, "SavePath", 8);
    m_sSaveGamePath = pszTempString;
}

// 0x0012a0ac: ZSysFile::RestoreSaveGameName (148 bytes)
// Same two-register add-order difference as RestoreSaveGamePath.
void ZSysFile::RestoreSaveGameName() {
    char pszTempString[128];
    for (int32 i = 0; i < 128; i++)
        pszTempString[i] = 0;
    static_cast<CGlobalCom *>(g_pGlobalCom)->GetVal(pszTempString, "SaveName", 8);
    m_sSaveGameName = pszTempString;
}

// 0x0012a140: ZSysFile::PrepareSaveGame (8 bytes)
bool ZSysFile::PrepareSaveGame(const char *unitPath, const char *Name, char *outpath, int outpathlength, bool create) {
    return false;
}

// 0x0043a808: ZSysFile::SetFilenameMangling (8 bytes)
void ZSysFile::SetFilenameMangling(bool bMangle) {}

// 0x0043a810: ZSysFile::GetFilesInDir (8 bytes)
void ZSysFile::GetFilesInDir(STRREFTAB *psrtFileNames, const char *pszDirectory) {}

