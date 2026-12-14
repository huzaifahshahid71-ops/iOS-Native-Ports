#include "hitman3/hitman3/staticnukes.h"
#include "engine/zstdlib/zscriptc.h"
#include "engine/eventsbase/scriptc.h"
#include "engine/fysix/shatter.h"
#include "engine/eventsbase/checkvisible.h"

// 0x003db180: GameStaticNukes (44 bytes)
void GameStaticNukes() {
    ScriptEngine::NukeAndRestart();
    ZScriptC::NukeAndRestart();
    ZShatter::NukeIt();
    ZCheckVisible::NukeIt();
}

