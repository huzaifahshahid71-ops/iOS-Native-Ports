// The PC version's menu entries in the port. The PS2 disc's menu XML still
// carries the PC blocks; ZGUIXMLReader2 skips them because it reads only
// <Platform PS2="True">. These helpers take the PC blocks that hold the
// keyboard configuration (an Options > Controls entry and its two windows, with
// the list's scroll graphics) and the profile menu's Exit Game, plus the one
// PC template they use, and add Exit Game to the main menu.
//
// Blocks are numbered in document order before parsing; the reader asks at
// each <Platform> start, which comes in the same order (comments excluded).

#include "engine/zwindows/xmlinterface/readers/_sdl/pcmenublockssdl.h"
#include "engine/system/_sdl/clisdl.h"
#include "engine/system/_sdl/settingssdl.h"
#include "engine/system/_sdl/sysinputsdl.h"
#include "engine/system/_sdl/pcdata/pcdata.h"
#include <SDL3/SDL.h>

enum {
    PC_BLOCKS_MAX = 256,
    PC_BLOCK_NESTING_MAX = 32
};

// A PC block is taken when its text contains one of these.
static const char *const s_apszKeyboardBlockMarkers[] = {
    "Window=\"ButtonConfiguration\"",
    "Name=\"ButtonConfiguration\"",
    "Name=\"KbdButtonGraphicUp\"",
};

// Extra PC blocks taken when playing PC data (version=pc): Exit Game opening
// QuitGameMenu, Mouse Sensitivity slider, ControlsMenu's Accept/Cancel row
// (matched by SaveOptions="True" Cancel="True" so it does not match the
// 1024x768 / 640x480 top-level template block), and the premiss/postmiss/
// saveandc PC dialog/navigation blocks that share PS2 coordinates.
static const char *const s_apszPcDataBlockMarkers[] = {
    "Window=\"QuitGameMenu\"",
    "SaveOptions=\"True\" Cancel=\"True\"",
    "Type=\"CloseWindow\" Text=\"Buttons/Back\" Y=\"147\" X=\"15\"",
    "Type=\"StartMission\" Text=\"Buttons/Start\" Y=\"247\" X=\"335\"",
    "<Template Name=\"UDD_Options\">",
    "Window=\"LevelPerformance2\" Alignment=\"Right\"",
    "Window=\"MissionBreakdown\" Alignment=\"Right\"",
    "Type=\"ZBribesNavigator\" Alignment=\"Right\"",
    "Window=\"SC_SaveProfileMenu\" Template=\"SaveLoadButtonTop\"",
    "Window=\"SaveGameCheckMenu\" LimitSaveDialog=\"LimitSaveDialog\"",
};

// PS2-only blocks skipped when playing PC data (version=pc): Extras (Urban Chaos
// demo), Adjust Screen, Vibration / AutoAim / Controller Layout, Turn Speed,
// ControlsMenu's PS2 Legend4, ProfileMenu's PS2 SaveLoadLegend, and the PS2
// text-only / non-clickable blocks replaced above in premiss/postmiss/saveandc.
static const char *const s_apszPcDataSkipPs2Markers[] = {
    "Window=\"ExtrasMenu\"",
    "Window=\"AdjustScreenMenu\"",
    "Option=\"Vibration\"",
    "Text=\"Options/TurnSpeed\"",
    "Template=\"Legend4\"",
    "Template=\"SaveLoadLegend\"",
    "Type=\"TextBlock\" Text=\"Buttons/Back2\" Y=\"147\" X=\"15\"",
    "Type=\"StartMission\" Text=\"Buttons/Start\" Y=\"247\" X=\"335\"",
    "<Template Name=\"UDD_Options\">",
    "Window=\"LevelPerformance2\" Link=\"False\"",
    "Window=\"MissionBreakdown\" Link=\"False\"",
    "Type=\"ZBribesNavigator\" Link=\"False\"",
    "Type=\"TextBlock\" Text=\"Buttons/Select2\" Font=\"Menu\" Y=\"243\" X=\"10\"",
    "Window=\"SaveConfirmationMenu\" Template=\"SaveLoadButtonTop\"",
    "Window=\"SaveConfirmationMenu\" LimitSaveDialog=\"LimitSaveDialog\"",
};

// PC templates the taken blocks use, defined in the PC block of templates
// (most of which would replace the PS2 window layouts).
static const char *const s_apszTemplates[] = {
    "ButtonConfigurationLegend",
    // The press-new-button dialog's frame and background (ButtonConfigurationDialog);
    // without it the dialog drew nothing.
    "ButtonDialog",
};

// PC button graphics the port's PC mouse (pc_mouse) uses, defined in PC blocks:
// the weapon selector's detail buttons (the eye beside each weapon,
// pcmouseoverridesdl.cpp), from premiss.xml.
static const char *const s_apszButtonGraphics[] = {
    "ButtonGraphicUpgrade",
};

// The main menu's last entry, and the entry the PC main menu has after it.
static const char s_szMainMenuAnchor[] = "Text=\"ExitProfile\"";
static const char s_szExitGame[] = "\n\t\t<GuiElement Type=\"QuitGame\" Text=\"ExitGame\" Template=\"LeftPosX\" />";

// In frontend.xml the PC's CheckBoxOffset (X="23" Y="-16") is sized for the
// 1024x768 template (ToggleOption OptionOffset="25"). In the 512x448 template
// (OptionOffset="9", LeftPosX=198, RightPosX=207), X="12" Y="-14" aligns the
// checkbox right beside the label.
static const char s_szPcCheckBoxOffset[] = "<Template Name=\"CheckBoxOffset\" X=\"23\" Y=\"-16\" />";
static const char s_szPortCheckBoxOffset[] = "<Template Name=\"CheckBoxOffset\" X=\"12\" Y=\"-14\" />";

// PC clickable Legend..Legend6 templates spliced into the <Platform PS2="True">
// block (after BottomLeftPos/BottomRightPos are defined for 512x448 / 400x300).
static const char s_szPcFrontendLegends[] =
    "<Template Name=\"Legend\">"
    "<GuiElement Type=\"CloseWindow\" Text=\"Buttons/Back\" Font=\"Menu\" Template=\"BottomLeftPos\" />"
    "</Template>"
    "<Template Name=\"Legend2\">"
    "<GuiElement Template=\"Legend\" />"
    "</Template>"
    "<Template Name=\"Legend3\" />"
    "<Template Name=\"Legend4\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Type=\"CloseWindowOptions\" SaveOptions=\"True\" Text=\"Buttons/Accept\" Font=\"Menu\" Template=\"BottomLeftPos\" />"
    "<GuiElement Type=\"CloseWindow\" Cancel=\"True\" Text=\"Buttons/Cancel2\" Template=\"BottomRightPos\" />"
    "</Navigation>"
    "</Template>"
    "<Template Name=\"Legend5\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Type=\"CloseWindowOptions\" SaveOptions=\"True\" Text=\"Buttons/Accept\" Font=\"Menu\" Template=\"BottomLeftPos\" />"
    "<GuiElement Type=\"CloseWindow\" Cancel=\"True\" Text=\"Buttons/Cancel2\" Template=\"BottomRightPos\" />"
    "</Navigation>"
    "</Template>"
    "<Template Name=\"Legend6\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Type=\"CloseWindowOptions\" SaveOptions=\"True\" Text=\"Buttons/Accept\" Font=\"Menu\" Template=\"BottomLeftPos\" />"
    "<GuiElement Type=\"CloseWindow\" Cancel=\"True\" Text=\"Buttons/Cancel2\" Template=\"BottomRightPos\" />"
    "</Navigation>"
    "</Template>";

static const char s_szPcIngameLegends[] =
    "<Template Name=\"Legend\">"
    "<GuiElement Type=\"CloseWindow\" Text=\"Buttons/Back\" Font=\"Menu\" Template=\"BottomLeftPos\" ColorSet=\"IngameColorSet\" />"
    "</Template>"
    "<Template Name=\"Legend2\">"
    "<GuiElement Template=\"Legend\" />"
    "</Template>"
    "<Template Name=\"Legend3\" />"
    "<Template Name=\"Legend4\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Type=\"CloseWindowOptions\" SaveOptions=\"True\" Text=\"Buttons/Accept\" Font=\"Menu\" Template=\"BottomLeftPos\" ColorSet=\"IngameColorSet\" />"
    "<GuiElement Type=\"CloseWindow\" Cancel=\"True\" Text=\"Buttons/Cancel2\" Template=\"BottomRightPos\" />"
    "</Navigation>"
    "</Template>"
    "<Template Name=\"Legend5\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Type=\"CloseWindowOptions\" SaveOptions=\"True\" Text=\"Buttons/Accept\" Font=\"Menu\" Template=\"BottomLeftPos\" ColorSet=\"IngameColorSet\" />"
    "<GuiElement Type=\"CloseWindow\" Cancel=\"True\" Text=\"Buttons/Cancel2\" Template=\"BottomRightPos\" />"
    "</Navigation>"
    "</Template>"
    "<Template Name=\"Legend6\">"
    "<GuiElement Template=\"Legend\" />"
    "</Template>";

// PC clickable legends for briefing.xml (512x448 PS2 coordinates: Y="401").
static const char s_szPcBriefingLegends[] =
    "<Template Name=\"Legend1\">"
    "<GuiElement Type=\"CloseWindow\" Text=\"Buttons/Back\" Font=\"Menu\" X=\"98\" Y=\"401\" />"
    "<GuiElement Text=\"BriefingMoney\" X=\"216\" Y=\"401\" ColorSet=\"Yellow\" Type=\"ShowVar\" Alignment=\"Left\" />"
    "</Template>"
    "<Template Name=\"Legend2\">"
    "<GuiElement Type=\"CloseWindow\" Text=\"Buttons/Back\" Font=\"Menu\" X=\"98\" Y=\"401\" />"
    "<GuiElement Text=\"BriefingMoney\" X=\"216\" Y=\"401\" ColorSet=\"Yellow\" Type=\"ShowVar\" Alignment=\"Left\" />"
    "</Template>"
    "<Template Name=\"Legend3\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Text=\"BriefingMoney\" X=\"216\" Y=\"401\" ColorSet=\"Yellow\" Type=\"ShowVar\" Alignment=\"Left\" />"
    "<GuiElement Type=\"OpenWindow\" Text=\"Buttons/WeaponSelection\" Window=\"WeaponSelectMenu\" Alignment=\"Right\" X=\"460\" Y=\"401\" />"
    "</Navigation>"
    "</Template>"
    "<Template Name=\"Legend4\">"
    "<GuiElement Type=\"CloseWindow\" Text=\"Buttons/Back\" Font=\"Menu\" X=\"98\" Y=\"401\" />"
    "<GuiElement Text=\"BriefingMoney\" X=\"216\" Y=\"401\" ColorSet=\"Yellow\" Type=\"ShowVar\" Alignment=\"Left\" />"
    "<GuiElement Type=\"OpenWindow\" Text=\"Buttons/WeaponSelection\" Window=\"WeaponSelectMenu\" Alignment=\"Right\" X=\"460\" Y=\"401\" />"
    "</Template>";

// PC-style TrainingLegend for briefing.xml (512x448 PS2 coordinates: Y="233").
// PS2 gives both TrainingPrev and TrainingNext ReceiveAllInput="True", which on
// keyboard/mouse causes both to receive eZW_SELECT on every click/Enter and
// cancel each other out (--idx then ++idx). Linking only Prev and Next in a
// horizontal navigation row lets mouse clicks and Enter activate the focused
// button while controller Left/Right still steps in both directions.
static const char s_szPcTrainingLegend[] =
    "<Template Name=\"TrainingLegend\">"
    "<GuiElement Type=\"CloseWindow\" Text=\"Buttons/Back\" Font=\"Menu\" X=\"25\" Y=\"233\" TakeFocus=\"False\" Link=\"False\" />"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Type=\"TrainingPrev\" Text=\"Buttons/Prev\" ButtonGraphic=\"PrevButton\" Alignment=\"Right\" X=\"320\" Y=\"233\" TakeFocus=\"False\" />"
    "<GuiElement Type=\"TrainingNext\" Text=\"Buttons/NextRight\" ButtonGraphic=\"NextButton\" Alignment=\"Left\" X=\"400\" Y=\"233\" />"
    "</Navigation>"
    "</Template>";

// PC clickable WeaponSelectMenu right-hand legend (512x448 PS2 coordinates).
static const char s_szPcPremissWsLegend[] =
    "<GuiElement Text=\"Buttons/Back\" Type=\"CloseWindow\" MoveButton=\"Left\" MoveFocus=\"WeaponSelector\" Y=\"360\" Template=\"WSLegend\" />"
    "<GuiElement Text=\"Buttons/Upgrade\" Type=\"OpenWindow\" Name=\"Upgrade\" MoveButton=\"Left\" MoveFocus=\"WeaponSelector\" Window=\"CustomWeaponMenu\" Y=\"380\" Template=\"WSLegend\" />"
    "<GuiElement Text=\"Buttons/StartMissionPC\" Type=\"CheckForNonConcealableWeapons\" Window=\"NonConcealableDialog\" Name=\"StartMission\" MoveButton=\"Left\" MoveFocus=\"WeaponSelector\" Template=\"WSLegend\" Scene=\"NextScene\" />";

static const char s_szPcPremissDetailsLegend[] =
    "<Template Name=\"WeaponDetailsLegend\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Text=\"Buttons/Back\" Type=\"CloseWindow\" X=\"65\" Template=\"LegendPosY\" />"
    "<GuiElement Text=\"Buttons/Reset\" Type=\"ResetWeaponDetails\" X=\"457\" Template=\"LegendPosY\" Alignment=\"Right\" />"
    "</Navigation>"
    "</Template>";

static const char s_szPcPremissCustomWeaponLegend[] =
    "<Template Name=\"CustomWeaponLegend\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Type=\"CloseWindow\" Text=\"Buttons/Back\" X=\"65\" Template=\"LegendPosY\" />"
    "<GuiElement Type=\"CheckForNonConcealableWeapons\" Window=\"NonConcealableDialog\" Text=\"Buttons/StartMissionPC\" Scene=\"NextScene\" X=\"457\" Template=\"LegendPosY\" Alignment=\"Right\" />"
    "</Navigation>"
    "</Template>";

static const char s_szPcPremissUpgradeLegends[] =
    "<Template Name=\"UpgradeLegend\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Text=\"Buttons/Back\" Type=\"CloseWindow\" X=\"65\" Y=\"414\" />"
    "<GuiElement Text=\"Buttons/Discard2\" Cancel=\"True\" Type=\"CloseWindow\" X=\"256\" Y=\"414\" Alignment=\"Center\" />"
    "<GuiElement Text=\"Buttons/StartMissionPC\" Type=\"CheckForNonConcealableWeapons\" Window=\"NonConcealableDialog\" Scene=\"NextScene\" X=\"457\" Y=\"414\" Alignment=\"Right\" />"
    "</Navigation>"
    "</Template>"
    "<Template Name=\"CustomUpgradeLegend\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Text=\"Buttons/Back\" Type=\"CloseWindow\" X=\"65\" Template=\"LegendPosY\" />"
    "<GuiElement Text=\"Buttons/Discard2\" Cancel=\"True\" Type=\"CloseWindow\" X=\"196\" Template=\"LegendPosY\" Alignment=\"Center\" />"
    "<GuiElement Text=\"Buttons/Details\" Type=\"OpenWindow\" Window=\"WeaponDetailsMenu\" X=\"328\" Template=\"LegendPosY\" Alignment=\"Center\" />"
    "<GuiElement Text=\"Buttons/StartMissionPC\" Type=\"CheckForNonConcealableWeapons\" Window=\"NonConcealableDialog\" Scene=\"NextScene\" X=\"457\" Template=\"LegendPosY\" Alignment=\"Right\" />"
    "</Navigation>"
    "</Template>"
    "<Template Name=\"ItemUpgradeLegend\">"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Text=\"Buttons/Back\" Type=\"CloseWindow\" X=\"65\" Template=\"LegendPosY\" />"
    "<GuiElement Text=\"Buttons/Discard2\" Cancel=\"True\" Type=\"CloseWindow\" X=\"256\" Template=\"LegendPosY\" Alignment=\"Center\" />"
    "<GuiElement Text=\"Buttons/StartMissionPC\" Type=\"CheckForNonConcealableWeapons\" Window=\"NonConcealableDialog\" Scene=\"NextScene\" X=\"457\" Template=\"LegendPosY\" Alignment=\"Right\" />"
    "</Navigation>"
    "</Template>";

// PC clickable MissionBreakdown footer (without dead GameSpy UploadScores).
static const char s_szPcPostmissBreakdownFooter[] =
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement Type=\"CloseWindow\" Text=\"LevelStats/LS_BACK\" X=\"140\" Y=\"420\" TakeFocus=\"False\" />"
    "<GuiElement Type=\"LevelCompletedBeforeLoadNextScene\" Text=\"LevelStats/LS_CONTINUE\" Window=\"Bribes\" X=\"500\" Y=\"420\" Alignment=\"Right\" />"
    "</Navigation>";

// PC clickable legends for saveandc.xml (512x448 PS2 coordinates).
static const char s_szPcSaveAndCLegends[] =
    "<Template Name=\"SaveLoadDialogLegend\" />"
    "<Template Name=\"SaveLoadLegend\" />"
    "<Template Name=\"SaveLoadLegend2\">"
    "<GuiElement Type=\"CloseWindow\" Text=\"Buttons/Back\" Font=\"Menu\" Y=\"323\" X=\"90\" />"
    "</Template>";

// PC-style EnterProfileNameMenu using ZEnterProfileName (ZGUIEdit inline text
// input with blinking cursor) and ZCreateProfile in 512x448 SaveLoadWindow
// coordinates, paired with EnterProfileNamePadMenu (on-screen virtual keyboard)
// so MenuTextInputFrame() can switch dynamically between keyboard/mouse and
// controller/touch input. Back and Create Profile sit in the frame's bottom bar
// as on the PC: its block puts them at (240, 623) and (782, 623) right-aligned,
// 8 in from the left and 10 in from the right of its frame (232 to 792, bottom
// 630); the PS2 frame (SaveLoadBackground) is 76 to 436 with its bottom at 303.
static const char s_szPcEnterProfileNameMenu[] =
    "<Window Name=\"EnterProfileNameMenu\" Background=\"HitmanBackgroundFaded\" Template=\"SaveLoadWindow\" Navigation=\"Vertical\">"
    "<GuiElement Template=\"SaveLoadBackground\" />"
    "<GuiElement Template=\"SaveLoadHeader\" Text=\"Headers/ProfileManager\" />"
    "<GuiElement Type=\"TextBlock\" Text=\"Headers/CreateNewProfileMenu\" Template=\"SaveLoadSubHeader\" />"
    "<GuiElement Template=\"SaveLoadTop\" />"
    "<GuiElement Type=\"EnterProfileName\" InfoText=\"SaveLoad/EnterProfileName\" Cursor=\"OnlineKeyboardCursor00\" ColorSet=\"Profile\" Template=\"SaveLoadButtonTop\" CreateProfileMenu=\"CreateNewProfileCheckMenu\" EmptyProfileNameMenu=\"EmptyProfileNameMenu\" UseCharList=\"True\" TextLimit=\"20\" Name=\"EnterProfileName\" />"
    "<Navigation Navigation=\"Horizontal\">"
    "<GuiElement X=\"84\" Y=\"296\" Type=\"CloseWindow\" Text=\"Buttons/Back\" ColorSet=\"Profile\" />"
    "<GuiElement X=\"426\" Y=\"296\" Type=\"CreateProfile\" Text=\"CreateProfile\" Window=\"CreateNewProfileCheckMenu\" EmptyProfileNameMenu=\"EmptyProfileNameMenu\" Alignment=\"Right\" ColorSet=\"Profile\" />"
    "</Navigation>"
    "</Window>"
    "<Window Name=\"EnterProfileNamePadMenu\" Background=\"HitmanBackgroundFaded\" Template=\"Window\">"
    "<GuiElement Template=\"Top\" />"
    "<GuiElement X=\"96\" Template=\"SaveLoadHeader\" Text=\"Headers/EnterProfileName\" />"
    "<GuiElement Type=\"EnterProfileNameConsole\" EmptyProfileNameMenu=\"EmptyProfileNameMenu\" NextMenu=\"CreateNewProfileCheckMenu\" X=\"76\" Y=\"40\" />"
    "<GuiElement Template=\"SaveLoadLegend2\" />"
    "</Window>";

// The difficulty select's list with the PC block's spacing, in the PS2 window:
// the PC puts the list 75 below the header (HeaderElement Y 151, BrowserY 226)
// with 11 between rows (its Window template's LineSpace), where the PS2 has 30
// (Y 100, BrowserY 130) and 3. The PC fonts are as many units high as the
// PC's pixels, so the PC's numbers carry over.
static const char s_szPcDifficultySelectWindow[] =
    "<Template Name=\"DifficultySelectWindow\" Template=\"Window\" BrowserY=\"175\" LineSpace=\"11\" />";

// When skipping intros, LegalScreenMenu advances immediately to ProfileMenu
// (skipping the copyright delay and PressStartMenu's Continue screen).
static const char s_szSkipToProfileMenuTimer[] =
    "<GuiElement Type=\"OpenWindowTimer\" Window=\"ProfileMenu\" Time=\"-1\" PushOnStack=\"False\" Template=\"BottomLeftPos\" Link=\"False\" ActivateButton=\"ZW_SELECT\" ReceiveAllInput=\"True\" />";

static int8 s_alBlockAction[PC_BLOCKS_MAX];
static char *PortPcMenuPrepareBlocks(char *pBuffer, int32 *piSize);
static int32 s_lBlock;
static int32 s_lForcedDepth;
static bool s_bPcDataMenus;

static bool StartsWith(const char *p, const char *pEnd, const char *pszText)
{
    size_t lLength = SDL_strlen(pszText);
    return static_cast<size_t>(pEnd - p) >= lLength && SDL_memcmp(p, pszText, lLength) == 0;
}

static bool Contains(const char *p, const char *pEnd, const char *pszText)
{
    for (; p != pEnd; p++) {
        if (StartsWith(p, pEnd, pszText))
            return true;
    }
    return false;
}

static const char *FindText(const char *p, const char *pEnd, const char *pszText)
{
    for (; p < pEnd; p++) {
        if (StartsWith(p, pEnd, pszText))
            return p;
    }
    return 0;
}

// A copy of the text with [pStart, pEndSpan) replaced by pszRepl (*piSize
// updated), or pBuffer when there is no memory for it. bFreeOld frees pBuffer
// once copied.
static char *ReplaceSpan(char *pBuffer, int32 *piSize, const char *pStart, const char *pEndSpan, const char *pszRepl, bool bFreeOld)
{
    const char *pEnd = pBuffer + *piSize;
    const size_t lOld = static_cast<size_t>(pEndSpan - pStart);
    const size_t lNew = SDL_strlen(pszRepl);
    char *pCopy = static_cast<char *>(SDL_malloc(static_cast<size_t>(*piSize) - lOld + lNew));
    if (!pCopy)
        return pBuffer;
    const size_t lHead = static_cast<size_t>(pStart - pBuffer);
    SDL_memcpy(pCopy, pBuffer, lHead);
    SDL_memcpy(pCopy + lHead, pszRepl, lNew);
    SDL_memcpy(pCopy + lHead + lNew, pEndSpan, static_cast<size_t>(pEnd - pEndSpan));
    *piSize = static_cast<int32>(static_cast<size_t>(*piSize) - lOld + lNew);
    if (bFreeOld)
        SDL_free(pBuffer);
    return pCopy;
}

static void FindBlocks(const char *pText, int32 lSize)
{
    SDL_zeroa(s_alBlockAction);
    s_lBlock = 0;
    s_lForcedDepth = 0;
    s_bPcDataMenus = PcDataActive() && Settings().lVersion == GAME_VERSION_PC;
    const bool bKeyboard = InputHasKeyboard();
    const bool bMouse = InputHasMouse();
    int32 alOpen[PC_BLOCK_NESTING_MAX];
    const char *apOpen[PC_BLOCK_NESTING_MAX];
    int32 lDepth = 0;
    int32 lCount = 0;
    const char *pEnd = pText + lSize;
    for (const char *p = pText; p < pEnd; p++) {
        if (StartsWith(p, pEnd, "<!--")) {
            const char *pClose = p + 4;
            while (pClose < pEnd && !StartsWith(pClose, pEnd, "-->"))
                pClose++;
            p = pClose + 2;
            continue;
        }
        if (StartsWith(p, pEnd, "<Platform") && p + 9 < pEnd && (p[9] == ' ' || p[9] == '\t' || p[9] == '>')) {
            if (lDepth < PC_BLOCK_NESTING_MAX) {
                alOpen[lDepth] = lCount;
                apOpen[lDepth] = p;
            }
            lDepth++;
            lCount++;
            continue;
        }
        if (StartsWith(p, pEnd, "</Platform") && lDepth > 0) {
            lDepth--;
            if (lDepth >= PC_BLOCK_NESTING_MAX || alOpen[lDepth] >= PC_BLOCKS_MAX)
                continue;
            const char *pStart = apOpen[lDepth];
            const char *pOpenerEnd = pStart;
            while (pOpenerEnd < p && *pOpenerEnd != '>')
                pOpenerEnd++;
            const bool bHasPc = Contains(pStart, pOpenerEnd, "PC=\"True\"");
            const bool bHasPs2 = Contains(pStart, pOpenerEnd, "PS2=\"True\"");
            if (bHasPc) {
                if (Contains(pStart, p, "Type=\"QuitGame\"") ||
                    (s_bPcDataMenus && bMouse && Contains(pStart, p, "Option=\"MouseSensitivity\"")))
                    s_alBlockAction[alOpen[lDepth]] = 1;
                if (bKeyboard && !s_alBlockAction[alOpen[lDepth]]) {
                    for (const char *pszMarker : s_apszKeyboardBlockMarkers) {
                        if (Contains(pStart, p, pszMarker)) {
                            s_alBlockAction[alOpen[lDepth]] = 1;
                            break;
                        }
                    }
                }
                if (s_bPcDataMenus && !s_alBlockAction[alOpen[lDepth]]) {
                    for (uint32 i = 0; i != SDL_arraysize(s_apszPcDataBlockMarkers); i++) {
                        if (Contains(pStart, p, s_apszPcDataBlockMarkers[i])) {
                            s_alBlockAction[alOpen[lDepth]] = 1;
                            break;
                        }
                    }
                }
            } else if (s_bPcDataMenus && bHasPs2 &&
                !Contains(pStart, p, "<Template Name=\"Window\"") &&
                !Contains(pStart, p, "<Template Name=\"SaveLoadWindow\"")) {
                for (uint32 i = 0; i != SDL_arraysize(s_apszPcDataSkipPs2Markers); i++) {
                    if (Contains(pStart, p, s_apszPcDataSkipPs2Markers[i])) {
                        s_alBlockAction[alOpen[lDepth]] = -1;
                        break;
                    }
                }
            }
        }
    }
}

// The PC's briefing.xml gives its "mega" buttons (the briefing's big panels,
// ButtonGraphic BriefingMega*) MouseColiOnHiddenObjects="True", so the mouse
// hits the whole panel and not only its title; the PS2 blocks the port reads
// have the same buttons without it. With pc_mouse the port adds it to them.
static const char s_szMegaButton[] = "ButtonGraphic=\"BriefingMega";
static const char s_szHiddenColi[] = " MouseColiOnHiddenObjects=\"True\"";

static char *AddHiddenColi(char *pBuffer, int32 *piSize)
{
    const char *pEnd = pBuffer + *piSize;
    int32 lCount = 0;
    for (const char *p = pBuffer; p != pEnd; p++) {
        if (StartsWith(p, pEnd, s_szMegaButton))
            lCount++;
    }
    if (!lCount)
        return pBuffer;
    const size_t lInsert = SDL_strlen(s_szHiddenColi);
    char *pCopy = static_cast<char *>(SDL_malloc(static_cast<size_t>(*piSize) + lInsert * static_cast<size_t>(lCount)));
    if (!pCopy)
        return pBuffer;
    char *pOut = pCopy;
    const char *pTag = 0;
    for (const char *p = pBuffer; p != pEnd; p++) {
        if (*p == '<')
            pTag = p;
        // Insert after the tag's name (after "<GuiElement"), once per tag.
        if (StartsWith(p, pEnd, s_szMegaButton) && pTag) {
            const char *pName = pTag + 1;
            while (pName < p && *pName != ' ' && *pName != '\t')
                pName++;
            if (!Contains(pTag, p, "MouseColiOnHiddenObjects")) {
                const size_t lBefore = static_cast<size_t>(pName - pTag);
                char *pTagOut = pOut - (p - pTag);
                SDL_memmove(pTagOut + lBefore + lInsert, pTagOut + lBefore, static_cast<size_t>(p - pName));
                SDL_memcpy(pTagOut + lBefore, s_szHiddenColi, lInsert);
                pOut += lInsert;
            }
            pTag = 0;
        }
        *pOut++ = *p;
    }
    *piSize = static_cast<int32>(pOut - pCopy);
    return pCopy;
}

// The in-game keyboard configuration's key column: the PC block puts it at
// x 350 of its 600-wide window; in the PS2 in-game window, 400 wide, a mouse
// button's name ("Mouse wheel down") ran 40 past the frame. The port ends the
// column at the PS2 block's right edge (RightPosX, 385), as the front end's PC
// block does with its own RightPosX.
static const char s_szKeyColumn[] = "<GuiElement Type=\"TextBlock\" Y=\"0\" X=\"350\" />";
static const char s_szKeyColumnPort[] = "<GuiElement Type=\"TextBlock\" Y=\"0\" X=\"385\" Alignment=\"Right\" />";

static char *MoveKeyColumn(char *pBuffer, int32 *piSize)
{
    const char *pFound = FindText(pBuffer, pBuffer + *piSize, s_szKeyColumn);
    if (!pFound || !Contains(pBuffer, pFound, "Interface=\"ButtonConfigurationList\""))
        return pBuffer;
    return ReplaceSpan(pBuffer, piSize, pFound, pFound + SDL_strlen(s_szKeyColumn), s_szKeyColumnPort, false);
}

static char *PortPcMenuPrepareEdits(char *pBuffer, int32 *piSize);

char *PortPcMenuPrepare(char *pBuffer, int32 *piSize)
{
    char *pColumn = MoveKeyColumn(pBuffer, piSize);
    if (pColumn == pBuffer)
        return PortPcMenuPrepareEdits(pBuffer, piSize);
    char *pParsed = PortPcMenuPrepareEdits(pColumn, piSize);
    if (pParsed != pColumn)
        SDL_free(pColumn);
    return pParsed;
}

static char *PortPcMenuPrepareEdits(char *pBuffer, int32 *piSize)
{
    if (Settings().bPcMouse) {
        char *pHiddenColi = AddHiddenColi(pBuffer, piSize);
        if (pHiddenColi != pBuffer) {
            char *pParsed = PortPcMenuPrepareBlocks(pHiddenColi, piSize);
            if (pParsed != pHiddenColi)
                SDL_free(pHiddenColi);
            return pParsed;
        }
    }
    return PortPcMenuPrepareBlocks(pBuffer, piSize);
}

static char *AdjustCheckBoxOffset(char *pBuffer, int32 *piSize)
{
    const char *pFound = FindText(pBuffer, pBuffer + *piSize, s_szPcCheckBoxOffset);
    if (!pFound)
        return pBuffer;
    return ReplaceSpan(pBuffer, piSize, pFound, pFound + SDL_strlen(s_szPcCheckBoxOffset), s_szPortCheckBoxOffset, false);
}

static char *AddQuitToLauncher(char *pBuffer, int32 *piSize, const char *pOriginal)
{
    static const char szFrontendDialog[] = R"xml(<Window Name="QuitGameMenu" Template="SaveLoadDialog">
        <GuiElement Type="TextBlock" Text="Options/PC/AreYouSureExit" X="16" Y="50" Width="318" />
        <GuiElement Type="QuitGame" Text="Yes" X="16" Y="112" TakeFocus="False" />
        <GuiElement Type="CloseWindow" Text="No" X="16" Y="138" />
        <GuiElement Type="QuitToLauncher" Text="%QUIT TO LAUNCHER" X="16" Y="164" TakeFocus="False" />
    </Window>)xml";
    // The pause and mission-failed menus' Quit Game dialogs: their horizontal
    // Yes / No row becomes one choice per line. Quit to main menu is the
    // game's Yes (QuitLevel to the front end), Close game is the Exit Game
    // element (ZQuitGame), and Cancel takes the focus, as No did.
    static const char szIngameQuitChoices[] = R"xml(<GuiElement Type="QuitLevel" Text="%QUIT TO MAIN MENU" Scene="HitmanBloodMoney" ColorSet="IngameColorSet" TakeFocus="False" Template="LeftPosX" />
        <GuiElement Type="QuitToLauncher" Text="%QUIT TO LAUNCHER" ColorSet="IngameColorSet" TakeFocus="False" Template="LeftPosX" />
        <GuiElement Type="QuitGame" Text="%CLOSE GAME" ColorSet="IngameColorSet" TakeFocus="False" Template="LeftPosX" />
        <GuiElement Type="CloseWindow" Text="%CANCEL" ColorSet="IngameColorSet" Template="LeftPosX" />)xml";
    static const char szNavigationStart[] = "<Navigation Navigation=\"Horizontal\">";
    static const char szNavigationEnd[] = "</Navigation>";
    const char *pEnd = pBuffer + *piSize;
    const bool bIngame = FindText(pBuffer, pEnd, "<Window Name=\"IngameMenu\"") != 0;
    if (!bIngame && !FindText(pBuffer, pEnd, "<Window Name=\"MainMenu\""))
        return pBuffer;
    const char *pElement = pBuffer;
    while ((pElement = FindText(pElement, pEnd, "<GuiElement Type=\"")) != 0) {
        const char *pClose = FindText(pElement, pEnd, "/>");
        if (!pClose)
            break;
        const char *pNext = pClose + 2;
        const char *pszInsert = 0;
        if (Contains(pElement, pClose, "Text=\"ExitGame\"")) {
            // An Exit Game that opens QuitGameMenu reaches Quit to launcher
            // there. One that quits at once (the PS2 disc's form) gets its
            // own Quit to launcher entry beside it.
            if (!Contains(pElement, pClose, "Window=\"QuitGameMenu\"")) {
                pszInsert = Contains(pElement, pClose, "Template=\"SaveLoadButton\"")
                    ? "\n\t\t<GuiElement Type=\"QuitToLauncher\" Text=\"%QUIT TO LAUNCHER\" Template=\"SaveLoadButton\" />"
                    : "\n\t\t<GuiElement Type=\"QuitToLauncher\" Text=\"%QUIT TO LAUNCHER\" Template=\"LeftPosX\" />";
            }
        } else if (bIngame && Contains(pElement, pClose, "Type=\"QuitLevel\"") &&
            Contains(pElement, pClose, "Scene=\"HitmanBloodMoney\"")) {
            // The row this Yes sits in: the nearest horizontal Navigation
            // before it, within the same window, and its end after it.
            const char *pRow = 0;
            for (const char *p = pElement; p > pBuffer && !pRow; p--) {
                if (StartsWith(p, pElement, "</Window>"))
                    break;
                if (StartsWith(p, pElement, szNavigationStart))
                    pRow = p;
            }
            const char *pRowEnd = FindText(pNext, pEnd, szNavigationEnd);
            if (pRow && pRowEnd) {
                const size_t lRow = static_cast<size_t>(pRow - pBuffer);
                pBuffer = ReplaceSpan(pBuffer, piSize, pRow, pRowEnd + sizeof(szNavigationEnd) - 1, szIngameQuitChoices,
                    pBuffer != pOriginal);
                pEnd = pBuffer + *piSize;
                pElement = pBuffer + lRow + sizeof(szIngameQuitChoices) - 1;
                continue;
            }
            pszInsert = "\n\t\t\t<GuiElement Type=\"QuitToLauncher\" Text=\"%QUIT TO LAUNCHER\" ColorSet=\"IngameColorSet\" TakeFocus=\"False\" />";
        }
        size_t lNext = static_cast<size_t>(pNext - pBuffer);
        if (pszInsert) {
            int32 lPreviousSize = *piSize;
            pBuffer = ReplaceSpan(pBuffer, piSize, pNext, pNext, pszInsert, pBuffer != pOriginal);
            lNext += static_cast<size_t>(*piSize - lPreviousSize);
            pEnd = pBuffer + *piSize;
        }
        pElement = pBuffer + lNext;
    }
    if (bIngame)
        return pBuffer;
    if (const char *pDialog = FindText(pBuffer, pEnd, "<Window Name=\"QuitGameMenu\"")) {
        const char *pClose = FindText(pDialog, pEnd, "</Window>");
        if (pClose)
            pBuffer = ReplaceSpan(pBuffer, piSize, pDialog, pClose + sizeof("</Window>") - 1, szFrontendDialog, pBuffer != pOriginal);
    }
    return pBuffer;
}

// Replaces a span [pszFirst .. pszLast + pszLastEnd] inside any <Platform PS2="True"> block.
static char *ReplaceInPs2Platform(char *pBuffer, int32 *piSize, const char *pszFirst, const char *pszLast, const char *pszLastEnd,
    const char *pszRepl, bool bOwned)
{
    const char *pEnd = pBuffer + *piSize;
    const char *pPs2 = pBuffer;
    while ((pPs2 = FindText(pPs2, pEnd, "<Platform PS2=\"True\">")) != 0) {
        const char *pClose = FindText(pPs2, pEnd, "</Platform>");
        if (!pClose)
            break;
        const char *pStart = FindText(pPs2, pClose, pszFirst);
        const char *pTail = pStart ? FindText(pStart, pClose, pszLast) : 0;
        const char *pSpanEnd = pTail ? FindText(pTail, pClose, pszLastEnd) : 0;
        if (pStart && pSpanEnd)
            return ReplaceSpan(pBuffer, piSize, pStart, pSpanEnd + SDL_strlen(pszLastEnd), pszRepl, bOwned);
        pPs2 = pClose + 1;
    }
    return pBuffer;
}

// Replaces PlayStation 2 Memory Card locale keys in save/load dialogs with the
// PC SaveLoad equivalents (keeping all 512x448 dialog templates intact).
static char *ReplaceMemoryCardStrings(char *pBuffer, int32 *piSize, bool bOwned, bool bInGame)
{
    if (!FindText(pBuffer, pBuffer + *piSize, "MemoryCard/"))
        return pBuffer;
    struct SMcReplacement {
        const char *pszFrom;
        const char *pszTo;
    };
    const SMcReplacement aReplacements[] = {
        { "\"MemoryCard/SaveMessageIngame\"", "\"SaveLoad/SavingGame\"" },
        { "\"MemoryCard/Overwriting\"", "\"SaveLoad/SavingGame\"" },
        { "\"MemoryCard/12\"", "\"SaveLoad/SavingProfile\"" },
        { "\"MemoryCard/CreateProfileIngame\"", "\"SaveLoad/SavingProfile\"" },
        { "\"MemoryCard/Loading\"", bInGame ? "\"SaveLoad/LoadingGame\"" : "\"SaveLoad/LoadingProfile\"" },
        { "\"MemoryCard/21\"", bInGame ? "\"SaveLoad/EnumerateGames\"" : "\"SaveLoad/LookingForProfiles\"" },
        { "\"MemoryCard/32\"", "\"SaveLoad/DeletingProfile\"" },
        { "\"MemoryCard/10\"", "\"SaveLoad/SaveFailed\"" },
        { "\"MemoryCard/OverwriteFailed\"", "\"SaveLoad/SaveFailed\"" },
        { "\"MemoryCard/16\"", "\"SaveLoad/NoSaveData\"" },
        { "\"MemoryCard/17\"", "\"SaveLoad/LoadFailed\"" },
        { "\"MemoryCard/LoadFailed\"", "\"SaveLoad/LoadFailed\"" },
        { "\"MemoryCard/LoadGameFailed\"", "\"SaveLoad/LoadFailed\"" },
        { "\"MemoryCard/DeleteFailed\"", "\"SaveLoad/DeleteFailed\"" },
        { "\"MemoryCard/NoAvailableProfiles\"", "\"SaveLoad/NoAvailableProfiles\"" },
        { "\"MemoryCard/19\"", "\"SaveLoad/LoadSuccessful\"" },
        { "\"MemoryCard/SaveConfirmation\"", "\"MemoryCard/SaveProgress\"" },
        { "\"MemoryCard/MCChangedOverwriteSaveData\"", "\"MemoryCard/35\"" },
        { "\"MemoryCard/MCChangedWriteSaveData\"", "\"MemoryCard/SaveProgress\"" },
        { "\"MemoryCard/07\"", "\"SaveLoad/LoadFailed\"" },
        { "\"MemoryCard/NoMCFrontendSave\"", "\"SaveLoad/SaveFailed\"" },
        { "\"MemoryCard/LoadGameNoProfile\"", "\"SaveLoad/NoSaveData\"" },
        { "\"MemoryCard/LoadGameProfileCorrupt\"", "\"SaveLoad/LoadFailed\"" },
    };
    char *pCur = pBuffer;
    for (uint32 i = 0; i != SDL_arraysize(aReplacements); i++) {
        const size_t lFrom = SDL_strlen(aReplacements[i].pszFrom);
        size_t lPos = 0;
        for (;;) {
            const char *pEnd = pCur + *piSize;
            const char *pHit = FindText(pCur + lPos, pEnd, aReplacements[i].pszFrom);
            if (!pHit)
                break;
            lPos = static_cast<size_t>(pHit - pCur) + SDL_strlen(aReplacements[i].pszTo);
            pCur = ReplaceSpan(pCur, piSize, pHit, pHit + lFrom, aReplacements[i].pszTo, bOwned || pCur != pBuffer);
        }
    }
    return pCur;
}

// Replaces the PS2 text-only legends inside <Platform PS2="True"> with PC
// clickable buttons (keeping each menu's 512x448 PS2 coordinates).
static char *ReplacePs2Legends(char *pBuffer, int32 *piSize)
{
    char *pCur = pBuffer;
    const char *pEnd = pCur + *piSize;
    const bool bFrontEnd = FindText(pCur, pEnd, "Name=\"MainMenu\"") != 0;
    const bool bInGame = FindText(pCur, pEnd, "Name=\"IngameMenu\"") != 0;
    pCur = ReplaceMemoryCardStrings(pCur, piSize, false, bInGame);
    pEnd = pCur + *piSize;
    if (bFrontEnd) {
        pCur = ReplaceInPs2Platform(pCur, piSize, "<Window Name=\"EnterProfileNameMenu\"",
            "<Window Name=\"EnterProfileNameMenu\"", "</Window>", s_szPcEnterProfileNameMenu, pCur != pBuffer);
        pEnd = pCur + *piSize;
    }
    if (FindText(pCur, pEnd, "Name=\"TrainingBriefing\"") != 0) {
        pCur = ReplaceInPs2Platform(pCur, piSize, "<Template Name=\"TrainingLegend\">",
            "<Template Name=\"TrainingLegend\">", "</Template>", s_szPcTrainingLegend, pCur != pBuffer);
        pEnd = pCur + *piSize;
    }
    if (bFrontEnd && Settings().bSkipIntros) {
        const char *pszCliMenu = CliOptions().szMenu;
        const bool bWantPressStart = pszCliMenu[0] &&
            (SDL_strcasecmp(pszCliMenu, "press_start") == 0 || SDL_strcasecmp(pszCliMenu, "PressStartMenu") == 0);
        if (!bWantPressStart) {
            pCur = ReplaceInPs2Platform(pCur, piSize, "<GuiElement Type=\"OpenWindowTimer\" Window=\"PressStartMenu\"",
                "<GuiElement Type=\"OpenWindowTimer\" Window=\"PressStartMenu\"", "/>", s_szSkipToProfileMenuTimer, pCur != pBuffer);
            pEnd = pCur + *piSize;
        }
    }
    if (!(PcDataActive() && Settings().lVersion == GAME_VERSION_PC))
        return pCur;
    if (bFrontEnd) {
        pCur = ReplaceInPs2Platform(pCur, piSize, "<Template Name=\"DifficultySelectWindow\"",
            "<Template Name=\"DifficultySelectWindow\"", "/>", s_szPcDifficultySelectWindow, pCur != pBuffer);
        pEnd = pCur + *piSize;
    }
    if (bFrontEnd || bInGame) {
        pCur = ReplaceInPs2Platform(pCur, piSize, "<Template Name=\"Legend\">", "<Template Name=\"Legend6\">", "</Template>",
            bFrontEnd ? s_szPcFrontendLegends : s_szPcIngameLegends, pCur != pBuffer);
        return pCur;
    }
    if (FindText(pCur, pEnd, "Name=\"HM3Briefing\"") != 0) {
        return ReplaceInPs2Platform(pCur, piSize, "<Template Name=\"Legend1\">", "<Template Name=\"Legend4\">", "</Template>",
            s_szPcBriefingLegends, pCur != pBuffer);
    }
    if (FindText(pCur, pEnd, "Name=\"WeaponSelectMenu\"") != 0) {
        pCur = ReplaceInPs2Platform(pCur, piSize, "<GuiElement Text=\"Buttons/Back\" Type=\"TextBlock\"",
            "Type=\"CheckForNonConcealableWeapons\"", "/>", s_szPcPremissWsLegend, pCur != pBuffer);
        pCur = ReplaceInPs2Platform(pCur, piSize, "<Template Name=\"WeaponDetailsLegend\">",
            "<Template Name=\"WeaponDetailsLegend\">", "</Template>", s_szPcPremissDetailsLegend, pCur != pBuffer);
        pCur = ReplaceInPs2Platform(pCur, piSize, "<Template Name=\"CustomWeaponLegend\">",
            "<Template Name=\"CustomWeaponLegend\">", "</Template>", s_szPcPremissCustomWeaponLegend, pCur != pBuffer);
        pCur = ReplaceInPs2Platform(pCur, piSize, "<Template Name=\"UpgradeLegend\">",
            "<Template Name=\"ItemUpgradeLegend\">", "</Template>", s_szPcPremissUpgradeLegends, pCur != pBuffer);
        return pCur;
    }
    if (FindText(pCur, pEnd, "Name=\"MissionBreakdown\"") != 0) {
        return ReplaceInPs2Platform(pCur, piSize, "<GuiElement X=\"140\" Y=\"420\" Type=\"TextBlock\" Text=\"LevelStats/LS_BACK\"",
            "Type=\"LevelCompletedBeforeLoadNextScene\"", "/>", s_szPcPostmissBreakdownFooter, pCur != pBuffer);
    }
    if (FindText(pCur, pEnd, "Name=\"SaveLoadDialogLegend\"") != 0) {
        return ReplaceInPs2Platform(pCur, piSize, "<Template Name=\"SaveLoadDialogLegend\">",
            "<Template Name=\"SaveLoadLegend2\">", "</Template>", s_szPcSaveAndCLegends, pCur != pBuffer);
    }
    return pCur;
}

static char *PortPcMenuPrepareBlocks(char *pBuffer, int32 *piSize)
{
    char *pBox = AdjustCheckBoxOffset(pBuffer, piSize);
    char *pLeg = ReplacePs2Legends(pBox, piSize);
    if (pLeg != pBox && pBox != pBuffer)
        SDL_free(pBox);
    pBox = pLeg;
    FindBlocks(pBox, *piSize);
    // In PC-data mode, frontend.xml already has MainMenu's PC Exit Game entry
    // opening QuitGameMenu (taken by FindBlocks above). Only inject the direct
    // QuitGame entry when running from the PS2 disc.
    if (s_bPcDataMenus)
        return AddQuitToLauncher(pBox, piSize, pBuffer);
    // Exit Game goes after the main menu's Exit Profile entry; the main menu
    // is the window that has that entry (frontend.xml only).
    const char *pEnd = pBox + *piSize;
    const char *pAnchor = FindText(pBox, pEnd, s_szMainMenuAnchor);
    if (!pAnchor)
        return AddQuitToLauncher(pBox, piSize, pBuffer);
    const char *pInsert = pAnchor;
    while (pInsert < pEnd - 1 && !(pInsert[0] == '/' && pInsert[1] == '>'))
        pInsert++;
    if (pInsert >= pEnd - 1)
        return pBox;
    pInsert += 2;
    const size_t lInsert = SDL_strlen(s_szExitGame);
    char *pCopy = static_cast<char *>(SDL_malloc(static_cast<size_t>(*piSize) + lInsert));
    if (!pCopy)
        return pBox;
    const size_t lHead = static_cast<size_t>(pInsert - pBox);
    SDL_memcpy(pCopy, pBox, lHead);
    SDL_memcpy(pCopy + lHead, s_szExitGame, lInsert);
    SDL_memcpy(pCopy + lHead + lInsert, pInsert, static_cast<size_t>(pEnd - pInsert));
    *piSize += static_cast<int32>(lInsert);
    if (pBox != pBuffer)
        SDL_free(pBox);
    return AddQuitToLauncher(pCopy, piSize, pBuffer);
}

void PortPcMenuFinish(char *pParsed, char *pBuffer)
{
    if (pParsed != pBuffer)
        SDL_free(pParsed);
    s_lForcedDepth = 0;
}

int32 PortPcMenuBlock()
{
    const int32 lBlock = s_lBlock++;
    return lBlock < PC_BLOCKS_MAX ? static_cast<int32>(s_alBlockAction[lBlock]) : 0;
}

bool PortPcMenuElementStart(const char *pszName, const char *pszNameAttribute)
{
    if (s_lForcedDepth > 0) {
        s_lForcedDepth++;
        return true;
    }
    if (pszNameAttribute && Settings().bPcMouse && SDL_strcmp(pszName, "ButtonGraphicDefinition") == 0) {
        for (uint32 i = 0; i != SDL_arraysize(s_apszButtonGraphics); i++) {
            if (SDL_strcmp(pszNameAttribute, s_apszButtonGraphics[i]) == 0) {
                s_lForcedDepth = 1;
                return true;
            }
        }
        return false;
    }
    if (SDL_strcmp(pszName, "Template") != 0 || !pszNameAttribute)
        return false;
    for (uint32 i = 0; i != SDL_arraysize(s_apszTemplates); i++) {
        if (SDL_strcmp(pszNameAttribute, s_apszTemplates[i]) == 0) {
            s_lForcedDepth = 1;
            return true;
        }
    }
    return false;
}

bool PortPcMenuElementEnd()
{
    if (s_lForcedDepth <= 0)
        return false;
    s_lForcedDepth--;
    return true;
}
