#include "engine/zstdlib/zscriptc.h"
#include "engine/ScriptInterfaces/scriptinterfaces.h"
#include "engine/zstdlib/zmallocsimple.h"
#include "engine/system/sysinterface.h"
#include "engine/system/sysfile.h"
#include "engine/system/normalallocator.h"
#include "engine/eventsbase/scriptc.h"
#include "engine/system/offsetalloc.h"
#include "engine/system/debugbreak.h"
#include "engine/zstdlib/zfixedarray.h"
#include "common/basic/zcomponentproducer.h"
#include "engine/system/sysmem.h"
#include "openblood/crt.h"
#include "openblood/replaceable.h"
#if !defined(OPENBLOOD_TARGET_PS2)
#include "openblood/scriptlevel.h"
#endif

SCRIPTCREATOR **ScriptsPtr = 0;
ee_long g_lCurrentScriptMaxTime = 0;
_SpecialScriptReturnType ScriptEngine::m_SpecialScriptReturnType;
ZOffsetAlloc *g_pMessageAllocator = 0;

char *g_pScripts = 0;

#ifndef OPENBLOOD_PLACEMENT_NEW
#define OPENBLOOD_PLACEMENT_NEW
inline void *operator new(size_t, void *pMemory) { return pMemory; }
#endif

static const char *Uniques[806] = {
    "es", "enied", "ranted", "nimfinished", "ide", "f", "how", "at", "elayed", "ound", "lose",
    "mage", "ad", "opitemsinhands", "rocheckinsid", "nter", "eactivate", "rt", "sspeaking", "ushed",
    "alling", "nconscious", "dioevent", "mbthrownevent", "eakutilbox", "lonphone", "ntercamera",
    "eavecamera", "raperception", "celeventcamera", "ollow_path", "ath_finished", "racterkilled",
    "tzombie", "istanc", "eave", "nsid", "oo", "umeobjectthreadinterrupted", "aine", "pen", "e",
    "lanking", "pdatepos", "ditsend", "ssingdoor", "nd", "equence", "tartscene", "ctivat",
    "nterestpoint", "alvisible", "lo", "nded", "eady", "nerisserved", "lewheelchairlock", "m",
    "zybyinfection", "o", "orceclose", "ventopen", "tect", "nprotect", "a", "nterrupted",
    "tretched", "_afrikaanerstart", "dialog", "ox", "ter", "it", "ialog", "umanshieldstate", "imo",
    "irror", "tranglestate", "ombiestate", "cort", "artenderallready", "iveglass", "11pyr",
    "ckburst", "around", "ll", "ven", "dd", "ffectsactive", "eft", "ight", "show", "ontburst",
    "nvmoses", "oses", "aisehell", "wee", "hegrandfinal", "akedrink", "odialog", "ntmusicstarted",
    "uestleavingbar", "is", "npathfollow", "nterrupt", "athfollow", "urnlawyer",
    "solinepouredonlawyer", "ardtogate", "omekiss", "ctionfinished", "ometogrotho", "rinkserved",
    "ndofphoto", "vsoninjacuzzi", "othocallresponse", "esttalk", "itmanclose", "spatallowed", "t",
    "hangetodrunken", "dle", "oke", "and", "lapgirl", "l", "ohitman", "ilet", "ontroller_init",
    "rink", "unny", "esponse", "ot", "ime", "eturnglass", "rv", "ues", "eq", "apbuttstart",
    "kephoto", "ygovson", "iptalk", "ktoparty", "tport", "c", "oys", "rrived", "obackyouarelate",
    "eavestage", "auseronstage", "h", "ngnow", "singer", "yguardfollowme", "b", "fwinch", "winch",
    "rtentercometalktome", "nderlerblownup", "reographe", "eyouinneutralstate", "sactors",
    "istantgototalk", "allsfive", "aminneutralstate", "antsquiet", "metostage", "gain", "ialo",
    "odyguards", "hore", "tor", "sis", "xitboxenter", "uar", "ntersroom", "eavesroom", "unningdead",
    "tmaninsecretaryroom", "sbadactor", "layin", "auseractor", "neoftheactors",
    "houldhavefiredshootnow", "gnoreweapons", "galforhmtoshootnow", "ghtrigblownup",
    "okforlastactor", "ak", "eaf", "ndeaf", "per", "uarddeadoperasinger", "ingerisdead",
    "orkerligh", "uardpanic", "echdialogover", "troo", "r", "again", "salover", "ngirls", "cr",
    "arygetup", "ar", "pplaudactor", "ead", "rotectforever", "unningtosinger", "cretarycool",
    "anding", "nge", "tartrehearsalcamera", "ellalltoleavestage", "alkandaim", "issoneliner",
    "atsync", "qfire", "rnwife", "opburnwife", "apwifemodel", "ttackhitman", "eerishere",
    "ometomefordancing", "onedancingwit", "therguest", "ou", "otoparty", "mboyfriendhearmetalk",
    "hereletsdance", "omeoneisinourroomhelpmeboyfriend", "ellmeyourlocation", "ellfornewbeer",
    "kis", "otready", "ync", "rikaane", "uitcasemissing", "point", "omesowecantakepicture", "a_ok",
    "inkserved", "etchdiamonds", "otoseat", "mputdownsuitcase", "ostgamble", "etinlobby",
    "vecloser", "rderdrink", "icturedone", "eadyforpicture", "i", "rri", "limminent", "d",
    "cararrived", "weventcam", "artplaying", "akepicture", "ortlapdance", "en",
    "proachingfemaleheaven", "rived", "uddle", "alog", "netalking", "emaleheavenstopcia",
    "nviproom", "alktofemaleheaven", "range", "ommingbackforcuddle", "onecuddle", "nviproo",
    "otreadyshow", "dyshow", "urn", "rtenderdead", "rnarranger", "eandlapdancewoman", "fett",
    "trium", "anorama", "ua", "contro", "oor", "nvironmentlight", "potlight", "oomafte", "door",
    "alktoroom", "te", "ngelevatorheaven", "itboxenter", "maleassassinattacking", "rcekaraokenow",
    "rdsnexttodualroom", "strikingout", "ialogover", "itma", "nprojectorroo", "iproo",
    "araokeonnow", "pdancenow", "aveh", "ojectorturned", "one", "howonnow", "alvefixed",
    "owgotosee", "ecialrestrictedzon", "lap", "uelmusic", "araoke", "abdancenowifyoucan",
    "pkaraoke", "uddl", "oop", "tart", "npyroshow", "utpyroshow",
    "rojectorturnedonhelparrangerandcia", "dog", "anyoupickmeup", "ndshitting", "wnerwalksdoor",
    "ic", "eup", "presponse", "ip", "artshitting", "itchtoidle", "itmirror", "htcontroller",
    "ackuprequested", "hang", "ttackstyle", "osition", "equestcoverfire", "ealarm", "rc", "ie",
    "topanim", "skaccessgranted", "obalalarm", "neutral", "coffertask", "oundhit", "ardpoin",
    "lprequestaccepted", "urrendweaponaction", "alkaction", "ma", "ow_box_", "op_box_",
    "hangeclothes", "sdead", "eaveschurch", "xplodebomb", "odelay", "itobject", "nderfire",
    "turnedalarm", "appyfunness", "eavehideout", "tiatefrisk", "lidclothdenymsg", "ntoryowne",
    "wake", "ied", "nconsious", "laced", "atch", "illthread", "veformation",
    "elctrl_lightswitchchanged", "down", "roken", "witchchanged", "kanimend", "werpodium",
    "llsecretary", "emistenterroomcountdown", "keguar", "akeup", "istractdialog01", "terroom",
    "irlcoli", "tmanisinshop", "incontrolroom", "temwatch", "lltargethint", "ockknock",
    "issionbriefingdone", "fficedialogended", "ysicstweak", "ychobobunconscious",
    "esetgasolineandburnemitters", "oopshoot", "rcharea", "dacticaterecursive", "owdropcratetip",
    "umanshieldhint", "ecretaryhint", "owjob", "zzcounter", "pblowjob", "plawyermodel", "ngkingpip",
    "steroverrail", "iggergateguardbackup", "espawn", "sleaving", "otreadytomeetdonson",
    "eadytomeetdonson", "lobjectivescomplete", "rivedatdruglab", "tourpoint", "onso", "niffscoke",
    "capecheck", "us", "lane", "ruck", "ollowagent", "gent", "eadytoescort", "issioncomplete",
    "exttourpoint", "esettouristcount", "ndacticaterecursive", "artfilmingstar", "ouris", "ount",
    "aitfortour", "unnytarget", "ompletelevelhelipad", "alo", "stopcrying", "hit", "inkaphro",
    "dwithcut", "capecutscene", "itbo", "elipad", "ier", "vso", "nroom", "utroom", "ardturnlaseron",
    "tma", "nterassassinroom", "asaphrodisiac", "eaveassassinroom", "respass", "nte", "rtybox",
    "erstaffbox", "tudiobox", "eav", "earkiss", "itiatechat", "acuzzicrash", "aserbeamalarm",
    "sterdead", "mbleinsleep", "ayidle", "ekey", "kt", "artender", "hotographer", "espass",
    "asanovadead", "hysicvelocity", "artoperamusic", "lklobby", "urist", "ollowinghitman",
    "turntolobby", "norflee", "aithere", "gentarrivedtomorgue", "s", "obe", "ropweight",
    "nableoperateglobe", "edropweightaction", "man", "ckedu", "dmissionpaper", "eycard",
    "acedadmissionpaper", "rotectwintergarden", "ateagent", "targetphoto", "owdropweightaction",
    "edating", "alktoagent", "eadbodyfound", "uspiciousguard", "hreateningguard", "ur", "arge",
    "mall", "igged", "llforsupport", "egaragedoor", "nentertaining", "nuts", "aced", "isoned",
    "tdonuts", "dfencebark", "ollowwitness", "rdeneristhreatened", "rderdo", "ttack", "elax",
    "upport", "dephoneaction", "all", "imeout", "itness", "nterssecurezone", "eavessecurezone",
    "mmediatebackup", "nockondoor", "velcomplete", "okfordog", "pengaragedoor", "ntiesrigged", "on",
    "anringagain", "rtringing", "pringing", "ckupdarts", "ayteddysound", "urfluid", "owphoneaction",
    "encebark", "ardenconversation", "ars", "ollo", "ownstairs", "pstairs", "itchchannel",
    "ifedeadinpool", "ssassininmeeting", "okshopclerk", "ethelp", "itmanisgone", "iefcasepickedup",
    "liversuitcaseready", "xit", "otelinsideenter", "oneydelivered", "aywalkiespeech", "liticianat",
    "aymon", "os", "ndactivaterecursive", "rtfloats", "pfloats", "ease", "alki", "ickedup",
    "peechref", "omeandsaluteme", "roppictures", "lwaitforyoutospankme", "pissingcomeandsee",
    "pokerroom", "ckuppictures", "nbuffe", "ne", "wo", "eadyforserving", "kerguycomeplaypoker",
    "tdowncake", "tmicro", "thereillspankyou", "pmicro", "rigge", "aiterspankcanceled",
    "ortwedding", "gindance", "ackwiddowarrived", "remonyspeech", "lackwiddow", "ouple",
    "egetemptyglass", "tinuewalking", "apganggroomarrived", "splayboatkeyhint", "gbarking",
    "inkoffer", "xi", "mboat", "riestboat", "rework", "egin", "iendguardfounddeaddog",
    "treadytodance", "fight", "oomdead", "semptyglass", "opickupemptyglass", "ance", "otdance",
    "ancenow", "antstodance", "leave", "vermind", "thanks", "ayhitmanaspriestanim", "iestarrived",
    "adytodance", "ngthebell", "eechdone", "twatchfight", "bythewindow", "ancing", "ookat", "atc",
    "ngtv", "akethedrink", "tfo", "mtoleave", "pushed", "ddin", "in", "yhm", "ver", "splease",
    "ushouldtakeapiss", "tivateexit", "rikaanerinroom", "ellydance", "etoverhere", "topdancing",
    "ecksuitcase", "urierarrived", "ncings", "p", "activateexit", "egins", "inished",
    "unkfemaleapproaches", "akecall", "etoutofcar", "mmeetingsheik", "nitdialog", "malout", "lled",
    "frikaaner", "ientist", "eik", "asterarrived", "extline", "pengate", "assengerarrived",
    "ientis", "pfollow", "itcas", "dna_checked", "bad", "amonds", "lk", "leportintocar",
    "iggerdrunkmandrink", "eyondborde", "hecklaptop", "onotenter", "obbyentry", "ittingperson",
    "al", "artenderheaven", "ithreceptionist", "tivatewestwinglockdown", "ckhitman", "urpoint",
    "ingpushed", "mbexploded", "sttourist", "arpente", "ontinue", "alkready", "alk", "handedback",
    "eescorting", "ray", "scortpushladyout", "irstladyfoundmrx", "otoguardquarter", "hnoonsilence",
    "manownsjustice", "asement", "ormthetourists", "ercom", "anttoenter", "usticedead", "iss",
    "etsg", "ack", "issing", "inhall", "ctivate", "ntrealarm", "x", "binonod", "pickupposition",
    "eadyforkiss", "artshowdown", "eepcommand", "esuitcase", "stlady", "saguy", "uristcount", "ai",
    "ortour", "rayok", "ourturn", "kedeaf", "taldetectoralarm", "g", "iveallitems", "ockdoor",
    "oundnotifys", "rted", "pped", "nlockdoor", "ex", "ourpoint", "jec", "ove", "otvisible",
    "isible", "pdate", "formation", "nceled", "anged", "oseddoor", "rror", "otify", "ewaypathended",
    "endoor", "equest", "sescript", "rception", "ysicreleasebone", "iumintooven", "ntti", "out",
    "ngout", "ychobobdies", "tdownsuitcase", "eck", "ntroller", "marriving", "witchchannel",
    "estroyed", "dollinwater", "oad", "ovefromwaterbox", "um", "romzombie", "cript", "ive",
    "n_over_hitman", "y", "rysound", "iptlnkubanimend", "uritycamer", "bjec", "otification",
    "ctive", "elposition", "arget", "tdown", "dformation", "omove", "alking", "heckforhitmanthread",
    "ollow", "risktarget", "itdown", "ngunfinished", "scribelightswitch", "rendweapon",
    "lkpointreached", "lldeliveryguytoputdownsuitcase", "gglelightswitch", "nenterroom",
    "ontroller", "akedeaf", "ausescript", "dat", "criptpriority", "ilbo", "idopened", "epaired",
    "tforformation", "oscommand", "efcommand", "pointnotify", "tocar", "anic", "eachedcar"
};

static const ZScriptC_Indexes Index0[] = { { 1, 0, 0 }, { 19, 0, 0 }, { 20, 0, 0 }, { 48, 0, 0 }, { 64, 0, 0 }, { 268, 0, 0 }, { 279, 0, 0 }, { 282, 0, 0 }, { 301, 0, 0 }, { 0, 372, 2142 }, { 308, 0, 0 }, { 313, 0, 0 }, { 576, 730, 0 }, { 578, 0, 0 }, { 584, 0, 0 }, { 593, 0, 0 }, { 605, 0, 0 }, { 625, 0, 0 }, { 631, 0, 0 }, { 637, 0, 0 } };
static const ZScriptC_Indexes Index1[] = { { 2, 0, 0 }, { 0, 23, 2052 } };
static const ZScriptC_Indexes Index2[] = { { 3, 1, 0 }, { 5, 0, 0 } };
static const ZScriptC_Indexes Index3[] = { { 4, 0, 0 } };
static const ZScriptC_Indexes Index4[] = { { 0, 2, 2120 }, { 0, 3, 2122 } };
static const ZScriptC_Indexes Index5[] = { { 6, 0, 0 }, { 12, 0, 0 } };
static const ZScriptC_Indexes Index6[] = { { 7, 0, 0 }, { 10, 8, 0 } };
static const ZScriptC_Indexes Index7[] = { { 8, 0, 0 } };
static const ZScriptC_Indexes Index8[] = { { 0, 4, 2132 }, { 0, 5, 2128 }, { 9, 0, 0 }, { 0, 7, 2127 } };
static const ZScriptC_Indexes Index9[] = { { 0, 6, 2130 }, { 0, 0, 2129 } };
static const ZScriptC_Indexes Index10[] = { { 11, 0, 2152 } };
static const ZScriptC_Indexes Index11[] = { { 0, 9, 2078 }, { 0, 10, 2399 } };
static const ZScriptC_Indexes Index12[] = { { 13, 0, 0 } };
static const ZScriptC_Indexes Index13[] = { { 0, 11, 2082 }, { 14, 0, 0 }, { 15, 0, 0 }, { 0, 19, 2158 }, { 18, 20, 2347 }, { 0, 22, 2349 } };
static const ZScriptC_Indexes Index14[] = { { 0, 12, 2337 }, { 0, 13, 2350 }, { 0, 14, 2346 } };
static const ZScriptC_Indexes Index15[] = { { 16, 15, 0 }, { 0, 18, 2351 } };
static const ZScriptC_Indexes Index16[] = { { 17, 0, 0 } };
static const ZScriptC_Indexes Index17[] = { { 0, 16, 2105 }, { 0, 17, 2106 } };
static const ZScriptC_Indexes Index18[] = { { 0, 21, 2348 } };
static const ZScriptC_Indexes Index19[] = { { 0, 24, 2875 }, { 0, 25, 2155 } };
static const ZScriptC_Indexes Index20[] = { { 21, 0, 0 }, { 26, 0, 0 }, { 36, 0, 0 }, { 42, 0, 0 }, { 43, 0, 0 } };
static const ZScriptC_Indexes Index21[] = { { 0, 26, 2173 }, { 22, 0, 0 }, { 0, 30, 2343 }, { 24, 0, 0 } };
static const ZScriptC_Indexes Index22[] = { { 23, 0, 0 }, { 0, 29, 2336 } };
static const ZScriptC_Indexes Index23[] = { { 0, 27, 2054 }, { 0, 28, 2053 } };
static const ZScriptC_Indexes Index24[] = { { 25, 0, 0 } };
static const ZScriptC_Indexes Index25[] = { { 0, 31, 2356 }, { 0, 32, 2357 } };
static const ZScriptC_Indexes Index26[] = { { 0, 33, 2084 }, { 27, 0, 0 } };
static const ZScriptC_Indexes Index27[] = { { 0, 34, 2386 }, { 28, 0, 0 } };
static const ZScriptC_Indexes Index28[] = { { 29, 0, 0 } };
static const ZScriptC_Indexes Index29[] = { { 30, 35, 0 }, { 32, 37, 0 } };
static const ZScriptC_Indexes Index30[] = { { 31, 0, 0 } };
static const ZScriptC_Indexes Index31[] = { { 0, 16, 2103 }, { 0, 36, 2104 } };
static const ZScriptC_Indexes Index32[] = { { 33, 0, 0 } };
static const ZScriptC_Indexes Index33[] = { { 0, 16, 2097 }, { 0, 36, 2098 }, { 34, 38, 0 } };
static const ZScriptC_Indexes Index34[] = { { 35, 0, 0 } };
static const ZScriptC_Indexes Index35[] = { { 0, 16, 2101 }, { 0, 36, 2102 } };
static const ZScriptC_Indexes Index36[] = { { 37, 0, 0 }, { 40, 42, 0 } };
static const ZScriptC_Indexes Index37[] = { { 0, 39, 2369 }, { 38, 40, 0 } };
static const ZScriptC_Indexes Index38[] = { { 39, 0, 0 } };
static const ZScriptC_Indexes Index39[] = { { 0, 11, 2147 }, { 0, 41, 2146 } };
static const ZScriptC_Indexes Index40[] = { { 41, 0, 0 } };
static const ZScriptC_Indexes Index41[] = { { 0, 13, 2379 }, { 0, 43, 2380 }, { 0, 44, 2381 } };
static const ZScriptC_Indexes Index42[] = { { 0, 45, 2332 }, { 0, 46, 2096 } };
static const ZScriptC_Indexes Index43[] = { { 44, 0, 0 } };
static const ZScriptC_Indexes Index44[] = { { 0, 47, 2081 }, { 45, 48, 0 } };
static const ZScriptC_Indexes Index45[] = { { 46, 0, 0 } };
static const ZScriptC_Indexes Index46[] = { { 0, 47, 2204 }, { 47, 49, 2080 } };
static const ZScriptC_Indexes Index47[] = { { 0, 0, 2060 } };
static const ZScriptC_Indexes Index48[] = { { 49, 0, 0 }, { 52, 0, 0 }, { 57, 60, 0 }, { 62, 65, 0 } };
static const ZScriptC_Indexes Index49[] = { { 50, 50, 0 }, { 0, 52, 2061 } };
static const ZScriptC_Indexes Index50[] = { { 51, 0, 2153 } };
static const ZScriptC_Indexes Index51[] = { { 0, 51, 2154 }, { 0, 10, 2073 } };
static const ZScriptC_Indexes Index52[] = { { 53, 53, 0 }, { 0, 56, 2064 }, { 55, 0, 0 }, { 0, 59, 2131 } };
static const ZScriptC_Indexes Index53[] = { { 54, 0, 0 } };
static const ZScriptC_Indexes Index54[] = { { 0, 54, 2396 }, { 0, 55, 2373 } };
static const ZScriptC_Indexes Index55[] = { { 56, 0, 0 } };
static const ZScriptC_Indexes Index56[] = { { 0, 57, 2325 }, { 0, 58, 2354 } };
static const ZScriptC_Indexes Index57[] = { { 58, 0, 0 } };
static const ZScriptC_Indexes Index58[] = { { 0, 11, 2090 }, { 0, 61, 2091 }, { 0, 41, 2095 }, { 59, 0, 0 }, { 0, 64, 2088 } };
static const ZScriptC_Indexes Index59[] = { { 60, 0, 0 } };
static const ZScriptC_Indexes Index60[] = { { 0, 62, 2094 }, { 61, 63, 2087 } };
static const ZScriptC_Indexes Index61[] = { { 0, 41, 2089 } };
static const ZScriptC_Indexes Index62[] = { { 63, 0, 0 } };
static const ZScriptC_Indexes Index63[] = { { 0, 66, 2133 }, { 0, 67, 2134 } };
static const ZScriptC_Indexes Index64[] = { { 0, 68, 2735 }, { 65, 0, 0 }, { 0, 79, 2588 }, { 70, 0, 0 }, { 0, 331, 2086 } };
static const ZScriptC_Indexes Index65[] = { { 0, 69, 2372 }, { 66, 42, 0 } };
static const ZScriptC_Indexes Index66[] = { { 67, 0, 0 } };
static const ZScriptC_Indexes Index67[] = { { 68, 70, 0 }, { 0, 73, 2370 }, { 0, 74, 2340 }, { 0, 75, 2326 }, { 0, 76, 2085 }, { 0, 77, 2355 }, { 0, 78, 2344 } };
static const ZScriptC_Indexes Index68[] = { { 69, 0, 0 } };
static const ZScriptC_Indexes Index69[] = { { 0, 71, 2099 }, { 0, 72, 2100 } };
static const ZScriptC_Indexes Index70[] = { { 71, 0, 0 }, { 0, 99, 2410 }, { 0, 100, 2145 }, { 0, 101, 2623 }, { 85, 102, 0 }, { 88, 0, 0 }, { 262, 0, 0 } };
static const ZScriptC_Indexes Index71[] = { { 0, 80, 2622 }, { 0, 81, 2626 }, { 72, 82, 0 }, { 0, 98, 2624 } };
static const ZScriptC_Indexes Index72[] = { { 73, 0, 0 } };
static const ZScriptC_Indexes Index73[] = { { 74, 0, 0 }, { 0, 88, 2819 }, { 79, 0, 0 }, { 0, 93, 2818 }, { 0, 94, 2817 }, { 0, 95, 2812 }, { 83, 96, 0 }, { 0, 97, 2813 } };
static const ZScriptC_Indexes Index74[] = { { 0, 83, 2809 }, { 75, 0, 0 } };
static const ZScriptC_Indexes Index75[] = { { 76, 0, 0 } };
static const ZScriptC_Indexes Index76[] = { { 0, 84, 2811 }, { 77, 0, 0 } };
static const ZScriptC_Indexes Index77[] = { { 78, 0, 0 } };
static const ZScriptC_Indexes Index78[] = { { 0, 85, 2814 }, { 0, 86, 2815 }, { 0, 87, 2816 } };
static const ZScriptC_Indexes Index79[] = { { 80, 0, 0 }, { 0, 92, 2810 } };
static const ZScriptC_Indexes Index80[] = { { 81, 0, 0 }, { 0, 91, 2804 } };
static const ZScriptC_Indexes Index81[] = { { 82, 0, 0 } };
static const ZScriptC_Indexes Index82[] = { { 0, 89, 2807 }, { 0, 90, 2808 } };
static const ZScriptC_Indexes Index83[] = { { 84, 0, 0 } };
static const ZScriptC_Indexes Index84[] = { { 0, 89, 2805 }, { 0, 90, 2806 } };
static const ZScriptC_Indexes Index85[] = { { 86, 0, 0 } };
static const ZScriptC_Indexes Index86[] = { { 87, 60, 2411 }, { 0, 104, 2412 }, { 0, 105, 2413 } };
static const ZScriptC_Indexes Index87[] = { { 0, 103, 2414 } };
static const ZScriptC_Indexes Index88[] = { { 89, 0, 0 }, { 183, 0, 0 } };
static const ZScriptC_Indexes Index89[] = { { 90, 0, 0 }, { 93, 0, 0 }, { 97, 0, 0 }, { 121, 0, 0 }, { 173, 0, 0 }, { 177, 0, 0 }, { 181, 233, 0 } };
static const ZScriptC_Indexes Index90[] = { { 91, 0, 0 } };
static const ZScriptC_Indexes Index91[] = { { 0, 106, 2189 }, { 92, 0, 0 } };
static const ZScriptC_Indexes Index92[] = { { 0, 107, 2176 }, { 0, 108, 2175 } };
static const ZScriptC_Indexes Index93[] = { { 94, 0, 0 } };
static const ZScriptC_Indexes Index94[] = { { 0, 109, 2438 }, { 95, 102, 0 } };
static const ZScriptC_Indexes Index95[] = { { 96, 0, 0 } };
static const ZScriptC_Indexes Index96[] = { { 0, 60, 2440 }, { 0, 104, 2441 }, { 0, 55, 2439 } };
static const ZScriptC_Indexes Index97[] = { { 98, 0, 0 } };
static const ZScriptC_Indexes Index98[] = { { 0, 110, 2476 }, { 0, 111, 2500 }, { 0, 112, 2451 }, { 0, 113, 2498 }, { 99, 0, 0 }, { 0, 117, 2460 }, { 0, 118, 2446 }, { 100, 0, 0 }, { 0, 134, 2462 }, { 113, 0, 0 }, { 118, 0, 0 }, { 0, 141, 2507 }, { 119, 0, 0 } };
static const ZScriptC_Indexes Index99[] = { { 0, 114, 2453 }, { 0, 115, 2452 }, { 0, 116, 2477 } };
static const ZScriptC_Indexes Index100[] = { { 101, 0, 0 }, { 111, 132, 0 } };
static const ZScriptC_Indexes Index101[] = { { 102, 119, 0 }, { 110, 0, 0 } };
static const ZScriptC_Indexes Index102[] = { { 103, 0, 0 } };
static const ZScriptC_Indexes Index103[] = { { 104, 0, 0 }, { 0, 128, 2463 }, { 0, 129, 2465 } };
static const ZScriptC_Indexes Index104[] = { { 0, 120, 2474 }, { 0, 90, 2475 }, { 105, 121, 0 }, { 0, 124, 2473 }, { 107, 0, 0 } };
static const ZScriptC_Indexes Index105[] = { { 106, 0, 0 } };
static const ZScriptC_Indexes Index106[] = { { 0, 119, 2467 }, { 0, 122, 2468 }, { 0, 123, 2466 } };
static const ZScriptC_Indexes Index107[] = { { 108, 125, 0 }, { 0, 127, 2469 } };
static const ZScriptC_Indexes Index108[] = { { 109, 0, 2470 } };
static const ZScriptC_Indexes Index109[] = { { 0, 121, 2471 }, { 0, 126, 2472 } };
static const ZScriptC_Indexes Index110[] = { { 0, 130, 2445 }, { 0, 131, 2496 } };
static const ZScriptC_Indexes Index111[] = { { 112, 0, 0 } };
static const ZScriptC_Indexes Index112[] = { { 0, 131, 2494 }, { 0, 133, 2497 } };
static const ZScriptC_Indexes Index113[] = { { 114, 135, 0 }, { 0, 138, 2478 } };
static const ZScriptC_Indexes Index114[] = { { 115, 0, 0 } };
static const ZScriptC_Indexes Index115[] = { { 0, 129, 2461 }, { 116, 136, 0 } };
static const ZScriptC_Indexes Index116[] = { { 117, 0, 0 } };
static const ZScriptC_Indexes Index117[] = { { 0, 129, 2481 }, { 0, 137, 2480 } };
static const ZScriptC_Indexes Index118[] = { { 0, 139, 2495 }, { 0, 140, 2499 } };
static const ZScriptC_Indexes Index119[] = { { 120, 0, 0 } };
static const ZScriptC_Indexes Index120[] = { { 0, 142, 2464 }, { 0, 143, 2459 } };
static const ZScriptC_Indexes Index121[] = { { 122, 0, 0 }, { 0, 215, 2526 }, { 0, 216, 2534 } };
static const ZScriptC_Indexes Index122[] = { { 123, 144, 0 }, { 130, 0, 0 }, { 134, 0, 0 }, { 141, 168, 0 }, { 0, 173, 2535 }, { 145, 174, 0 }, { 147, 0, 0 }, { 0, 184, 2237 }, { 151, 0, 0 }, { 152, 188, 0 }, { 154, 191, 0 }, { 158, 0, 0 }, { 165, 0, 0 }, { 0, 213, 2574 }, { 0, 214, 2537 } };
static const ZScriptC_Indexes Index123[] = { { 124, 0, 0 } };
static const ZScriptC_Indexes Index124[] = { { 0, 145, 2567 }, { 125, 0, 0 } };
static const ZScriptC_Indexes Index125[] = { { 126, 0, 0 } };
static const ZScriptC_Indexes Index126[] = { { 0, 146, 2578 }, { 0, 147, 2576 }, { 0, 148, 2572 }, { 0, 149, 2521 }, { 127, 150, 0 } };
static const ZScriptC_Indexes Index127[] = { { 128, 0, 0 } };
static const ZScriptC_Indexes Index128[] = { { 129, 119, 2542 }, { 0, 152, 2522 } };
static const ZScriptC_Indexes Index129[] = { { 0, 151, 2571 } };
static const ZScriptC_Indexes Index130[] = { { 131, 0, 0 } };
static const ZScriptC_Indexes Index131[] = { { 0, 153, 2547 }, { 132, 154, 0 } };
static const ZScriptC_Indexes Index132[] = { { 133, 0, 0 } };
static const ZScriptC_Indexes Index133[] = { { 0, 155, 2234 }, { 0, 156, 2233 } };
static const ZScriptC_Indexes Index134[] = { { 0, 157, 2525 }, { 135, 0, 0 }, { 140, 166, 2569 } };
static const ZScriptC_Indexes Index135[] = { { 0, 158, 2230 }, { 136, 159, 0 } };
static const ZScriptC_Indexes Index136[] = { { 137, 0, 0 } };
static const ZScriptC_Indexes Index137[] = { { 138, 0, 0 }, { 0, 163, 2528 }, { 0, 164, 2530 }, { 0, 165, 2529 } };
static const ZScriptC_Indexes Index138[] = { { 0, 160, 2575 }, { 139, 0, 0 } };
static const ZScriptC_Indexes Index139[] = { { 0, 161, 2527 }, { 0, 162, 2531 } };
static const ZScriptC_Indexes Index140[] = { { 0, 167, 2570 } };
static const ZScriptC_Indexes Index141[] = { { 142, 0, 0 } };
static const ZScriptC_Indexes Index142[] = { { 0, 169, 2524 }, { 143, 170, 0 } };
static const ZScriptC_Indexes Index143[] = { { 144, 0, 0 } };
static const ZScriptC_Indexes Index144[] = { { 0, 171, 2533 }, { 0, 172, 2532 } };
static const ZScriptC_Indexes Index145[] = { { 146, 0, 0 } };
static const ZScriptC_Indexes Index146[] = { { 0, 175, 2563 }, { 0, 176, 2564 }, { 0, 177, 2545 } };
static const ZScriptC_Indexes Index147[] = { { 0, 178, 2235 }, { 148, 0, 0 } };
static const ZScriptC_Indexes Index148[] = { { 0, 179, 2543 }, { 149, 180, 0 }, { 0, 183, 2541 } };
static const ZScriptC_Indexes Index149[] = { { 150, 0, 0 } };
static const ZScriptC_Indexes Index150[] = { { 0, 181, 2539 }, { 0, 182, 2540 } };
static const ZScriptC_Indexes Index151[] = { { 0, 185, 2538 }, { 0, 186, 2536 }, { 0, 187, 2577 } };
static const ZScriptC_Indexes Index152[] = { { 153, 0, 0 } };
static const ZScriptC_Indexes Index153[] = { { 0, 189, 2580 }, { 0, 190, 2581 } };
static const ZScriptC_Indexes Index154[] = { { 155, 0, 0 } };
static const ZScriptC_Indexes Index155[] = { { 0, 192, 2523 }, { 0, 193, 2568 }, { 156, 194, 0 } };
static const ZScriptC_Indexes Index156[] = { { 157, 0, 0 } };
static const ZScriptC_Indexes Index157[] = { { 0, 195, 2554 }, { 0, 196, 2555 } };
static const ZScriptC_Indexes Index158[] = { { 159, 197, 0 }, { 161, 150, 0 }, { 0, 201, 2557 } };
static const ZScriptC_Indexes Index159[] = { { 160, 0, 0 } };
static const ZScriptC_Indexes Index160[] = { { 0, 16, 2231 }, { 0, 36, 2232 } };
static const ZScriptC_Indexes Index161[] = { { 162, 0, 0 } };
static const ZScriptC_Indexes Index162[] = { { 163, 198, 0 }, { 0, 200, 2573 } };
static const ZScriptC_Indexes Index163[] = { { 164, 0, 0 } };
static const ZScriptC_Indexes Index164[] = { { 0, 125, 2579 }, { 0, 199, 2520 } };
static const ZScriptC_Indexes Index165[] = { { 166, 202, 0 }, { 171, 211, 0 } };
static const ZScriptC_Indexes Index166[] = { { 167, 0, 0 } };
static const ZScriptC_Indexes Index167[] = { { 0, 203, 2566 }, { 168, 204, 0 } };
static const ZScriptC_Indexes Index168[] = { { 169, 0, 0 } };
static const ZScriptC_Indexes Index169[] = { { 0, 205, 2558 }, { 0, 206, 2561 }, { 0, 207, 2565 }, { 0, 208, 2559 }, { 170, 0, 0 } };
static const ZScriptC_Indexes Index170[] = { { 0, 209, 2562 }, { 0, 210, 2560 } };
static const ZScriptC_Indexes Index171[] = { { 172, 0, 0 } };
static const ZScriptC_Indexes Index172[] = { { 0, 206, 2544 }, { 0, 212, 2546 } };
static const ZScriptC_Indexes Index173[] = { { 174, 0, 0 } };
static const ZScriptC_Indexes Index174[] = { { 175, 0, 0 }, { 176, 0, 0 } };
static const ZScriptC_Indexes Index175[] = { { 0, 217, 2241 }, { 0, 218, 2238 } };
static const ZScriptC_Indexes Index176[] = { { 0, 219, 2240 }, { 0, 220, 2239 } };
static const ZScriptC_Indexes Index177[] = { { 0, 221, 2645 }, { 0, 222, 2648 }, { 0, 223, 2642 }, { 178, 224, 0 }, { 0, 227, 2644 }, { 180, 0, 0 }, { 0, 230, 2649 }, { 0, 231, 2631 }, { 0, 232, 2646 } };
static const ZScriptC_Indexes Index178[] = { { 179, 0, 0 } };
static const ZScriptC_Indexes Index179[] = { { 0, 225, 2641 }, { 0, 226, 2640 } };
static const ZScriptC_Indexes Index180[] = { { 0, 228, 2647 }, { 0, 229, 2643 } };
static const ZScriptC_Indexes Index181[] = { { 182, 0, 0 } };
static const ZScriptC_Indexes Index182[] = { { 0, 60, 2703 }, { 0, 104, 2704 }, { 0, 234, 2702 }, { 0, 55, 2701 }, { 0, 235, 2705 } };
static const ZScriptC_Indexes Index183[] = { { 184, 0, 0 }, { 198, 0, 0 } };
static const ZScriptC_Indexes Index184[] = { { 185, 0, 0 } };
static const ZScriptC_Indexes Index185[] = { { 186, 0, 0 }, { 0, 239, 2741 }, { 189, 0, 0 }, { 0, 242, 2727 }, { 0, 243, 2729 }, { 0, 244, 2728 }, { 0, 245, 2740 }, { 190, 0, 0 }, { 191, 248, 2737 }, { 0, 249, 2747 }, { 0, 250, 2742 }, { 192, 0, 0 }, { 0, 258, 2746 } };
static const ZScriptC_Indexes Index186[] = { { 187, 236, 0 }, { 0, 238, 2743 } };
static const ZScriptC_Indexes Index187[] = { { 188, 0, 0 } };
static const ZScriptC_Indexes Index188[] = { { 0, 146, 2719 }, { 0, 237, 2717 } };
static const ZScriptC_Indexes Index189[] = { { 0, 240, 2730 }, { 0, 241, 2738 } };
static const ZScriptC_Indexes Index190[] = { { 0, 246, 2744 }, { 0, 247, 2745 } };
static const ZScriptC_Indexes Index191[] = { { 0, 0, 2718 } };
static const ZScriptC_Indexes Index192[] = { { 193, 0, 0 }, { 0, 257, 2739 } };
static const ZScriptC_Indexes Index193[] = { { 194, 251, 0 }, { 0, 256, 2731 } };
static const ZScriptC_Indexes Index194[] = { { 195, 0, 0 } };
static const ZScriptC_Indexes Index195[] = { { 196, 252, 0 }, { 0, 255, 2707 } };
static const ZScriptC_Indexes Index196[] = { { 197, 0, 0 } };
static const ZScriptC_Indexes Index197[] = { { 0, 253, 2726 }, { 0, 254, 2725 } };
static const ZScriptC_Indexes Index198[] = { { 199, 0, 0 }, { 258, 315, 0 }, { 260, 0, 0 }, { 0, 320, 2776 } };
static const ZScriptC_Indexes Index199[] = { { 200, 0, 0 }, { 211, 0, 0 }, { 212, 0, 0 }, { 220, 282, 0 }, { 229, 0, 0 }, { 234, 0, 0 }, { 235, 0, 0 }, { 238, 298, 0 }, { 0, 301, 2802 }, { 244, 0, 0 }, { 247, 0, 0 }, { 252, 0, 0 } };
static const ZScriptC_Indexes Index200[] = { { 0, 259, 2305 }, { 201, 260, 0 }, { 205, 269, 0 } };
static const ZScriptC_Indexes Index201[] = { { 202, 0, 0 } };
static const ZScriptC_Indexes Index202[] = { { 203, 0, 0 }, { 0, 263, 2761 }, { 204, 0, 0 }, { 0, 266, 2757 }, { 0, 267, 2760 }, { 0, 268, 2755 } };
static const ZScriptC_Indexes Index203[] = { { 0, 261, 2754 }, { 0, 262, 2759 } };
static const ZScriptC_Indexes Index204[] = { { 0, 264, 2764 }, { 0, 265, 2758 } };
static const ZScriptC_Indexes Index205[] = { { 206, 0, 0 } };
static const ZScriptC_Indexes Index206[] = { { 0, 270, 2790 }, { 0, 271, 2791 }, { 207, 272, 0 }, { 0, 273, 2794 }, { 209, 0, 0 } };
static const ZScriptC_Indexes Index207[] = { { 208, 0, 0 } };
static const ZScriptC_Indexes Index208[] = { { 0, 16, 2318 }, { 0, 36, 2319 } };
static const ZScriptC_Indexes Index209[] = { { 210, 0, 0 } };
static const ZScriptC_Indexes Index210[] = { { 0, 274, 2793 }, { 0, 275, 2792 } };
static const ZScriptC_Indexes Index211[] = { { 0, 276, 2772 }, { 0, 277, 2307 } };
static const ZScriptC_Indexes Index212[] = { { 213, 0, 0 } };
static const ZScriptC_Indexes Index213[] = { { 0, 278, 2303 }, { 214, 279, 0 } };
static const ZScriptC_Indexes Index214[] = { { 215, 0, 0 } };
static const ZScriptC_Indexes Index215[] = { { 216, 280, 0 }, { 218, 281, 0 } };
static const ZScriptC_Indexes Index216[] = { { 217, 0, 0 } };
static const ZScriptC_Indexes Index217[] = { { 0, 71, 2788 }, { 0, 72, 2789 } };
static const ZScriptC_Indexes Index218[] = { { 219, 0, 0 } };
static const ZScriptC_Indexes Index219[] = { { 0, 71, 2786 }, { 0, 72, 2787 } };
static const ZScriptC_Indexes Index220[] = { { 221, 0, 0 } };
static const ZScriptC_Indexes Index221[] = { { 222, 283, 0 }, { 225, 287, 0 }, { 0, 289, 2308 } };
static const ZScriptC_Indexes Index222[] = { { 223, 0, 0 } };
static const ZScriptC_Indexes Index223[] = { { 224, 284, 2769 }, { 0, 285, 2768 }, { 0, 286, 2767 } };
static const ZScriptC_Indexes Index224[] = { { 0, 47, 2770 } };
static const ZScriptC_Indexes Index225[] = { { 226, 0, 0 } };
static const ZScriptC_Indexes Index226[] = { { 0, 288, 2771 }, { 227, 38, 0 } };
static const ZScriptC_Indexes Index227[] = { { 228, 0, 0 } };
static const ZScriptC_Indexes Index228[] = { { 0, 0, 2311 }, { 0, 0, 2312 }, { 0, 0, 2313 } };
static const ZScriptC_Indexes Index229[] = { { 230, 290, 0 }, { 0, 292, 2785 } };
static const ZScriptC_Indexes Index230[] = { { 231, 0, 0 } };
static const ZScriptC_Indexes Index231[] = { { 232, 0, 0 }, { 0, 291, 2756 } };
static const ZScriptC_Indexes Index232[] = { { 233, 0, 0 } };
static const ZScriptC_Indexes Index233[] = { { 0, 86, 2781 }, { 0, 125, 2783 } };
static const ZScriptC_Indexes Index234[] = { { 0, 293, 2310 }, { 0, 294, 2801 } };
static const ZScriptC_Indexes Index235[] = { { 236, 0, 0 } };
static const ZScriptC_Indexes Index236[] = { { 0, 295, 2777 }, { 237, 296, 2779 } };
static const ZScriptC_Indexes Index237[] = { { 0, 297, 2778 } };
static const ZScriptC_Indexes Index238[] = { { 239, 0, 0 } };
static const ZScriptC_Indexes Index239[] = { { 240, 299, 0 }, { 242, 300, 0 } };
static const ZScriptC_Indexes Index240[] = { { 241, 0, 0 } };
static const ZScriptC_Indexes Index241[] = { { 0, 16, 2316 }, { 0, 36, 2317 } };
static const ZScriptC_Indexes Index242[] = { { 243, 0, 0 } };
static const ZScriptC_Indexes Index243[] = { { 0, 16, 2796 }, { 0, 36, 2797 } };
static const ZScriptC_Indexes Index244[] = { { 0, 302, 2304 }, { 245, 303, 0 } };
static const ZScriptC_Indexes Index245[] = { { 246, 0, 0 } };
static const ZScriptC_Indexes Index246[] = { { 0, 86, 2782 }, { 0, 125, 2784 } };
static const ZScriptC_Indexes Index247[] = { { 248, 304, 0 }, { 250, 198, 0 } };
static const ZScriptC_Indexes Index248[] = { { 249, 0, 0 } };
static const ZScriptC_Indexes Index249[] = { { 0, 6, 2315 }, { 0, 0, 2314 } };
static const ZScriptC_Indexes Index250[] = { { 251, 0, 0 } };
static const ZScriptC_Indexes Index251[] = { { 0, 305, 2803 }, { 0, 306, 2800 }, { 0, 307, 2795 } };
static const ZScriptC_Indexes Index252[] = { { 0, 308, 2765 }, { 253, 309, 0 }, { 255, 0, 0 } };
static const ZScriptC_Indexes Index253[] = { { 254, 0, 0 } };
static const ZScriptC_Indexes Index254[] = { { 0, 16, 2773 }, { 0, 36, 2774 } };
static const ZScriptC_Indexes Index255[] = { { 256, 198, 0 }, { 0, 314, 2302 } };
static const ZScriptC_Indexes Index256[] = { { 257, 0, 0 } };
static const ZScriptC_Indexes Index257[] = { { 0, 310, 2766 }, { 0, 311, 2309 }, { 0, 312, 2301 }, { 0, 313, 2306 } };
static const ZScriptC_Indexes Index258[] = { { 259, 0, 0 } };
static const ZScriptC_Indexes Index259[] = { { 0, 104, 2775 }, { 0, 316, 2763 }, { 0, 317, 2762 } };
static const ZScriptC_Indexes Index260[] = { { 261, 0, 0 } };
static const ZScriptC_Indexes Index261[] = { { 0, 318, 2798 }, { 0, 319, 2799 } };
static const ZScriptC_Indexes Index262[] = { { 263, 321, 0 }, { 0, 330, 2625 } };
static const ZScriptC_Indexes Index263[] = { { 264, 0, 0 } };
static const ZScriptC_Indexes Index264[] = { { 0, 322, 2161 }, { 0, 323, 2160 }, { 0, 324, 2163 }, { 265, 325, 0 }, { 267, 0, 0 } };
static const ZScriptC_Indexes Index265[] = { { 266, 0, 0 } };
static const ZScriptC_Indexes Index266[] = { { 0, 326, 2164 }, { 0, 327, 2162 } };
static const ZScriptC_Indexes Index267[] = { { 0, 328, 2165 }, { 0, 329, 2159 } };
static const ZScriptC_Indexes Index268[] = { { 269, 0, 0 }, { 274, 339, 0 }, { 276, 0, 0 } };
static const ZScriptC_Indexes Index269[] = { { 270, 332, 0 }, { 0, 338, 2141 } };
static const ZScriptC_Indexes Index270[] = { { 271, 0, 0 } };
static const ZScriptC_Indexes Index271[] = { { 0, 333, 2385 }, { 272, 334, 0 }, { 0, 337, 2383 } };
static const ZScriptC_Indexes Index272[] = { { 273, 0, 0 } };
static const ZScriptC_Indexes Index273[] = { { 0, 335, 2382 }, { 0, 336, 2384 } };
static const ZScriptC_Indexes Index274[] = { { 275, 0, 0 } };
static const ZScriptC_Indexes Index275[] = { { 0, 340, 2148 }, { 0, 341, 2657 } };
static const ZScriptC_Indexes Index276[] = { { 277, 58, 0 }, { 0, 342, 2119 } };
static const ZScriptC_Indexes Index277[] = { { 278, 0, 0 } };
static const ZScriptC_Indexes Index278[] = { { 0, 47, 2059 }, { 0, 317, 2058 } };
static const ZScriptC_Indexes Index279[] = { { 0, 343, 2048 }, { 0, 344, 2368 }, { 0, 345, 2049 }, { 0, 346, 2050 }, { 280, 347, 0 } };
static const ZScriptC_Indexes Index280[] = { { 281, 0, 0 } };
static const ZScriptC_Indexes Index281[] = { { 0, 0, 2589 }, { 0, 0, 2590 } };
static const ZScriptC_Indexes Index282[] = { { 0, 348, 2378 }, { 283, 0, 0 }, { 294, 0, 0 }, { 299, 0, 0 } };
static const ZScriptC_Indexes Index283[] = { { 284, 0, 0 }, { 286, 351, 0 } };
static const ZScriptC_Indexes Index284[] = { { 285, 0, 0 } };
static const ZScriptC_Indexes Index285[] = { { 0, 349, 2124 }, { 0, 350, 2583 } };
static const ZScriptC_Indexes Index286[] = { { 287, 0, 0 } };
static const ZScriptC_Indexes Index287[] = { { 288, 0, 0 }, { 0, 354, 2079 }, { 0, 355, 2077 }, { 0, 356, 2874 } };
static const ZScriptC_Indexes Index288[] = { { 289, 0, 0 } };
static const ZScriptC_Indexes Index289[] = { { 290, 352, 0 }, { 292, 353, 0 } };
static const ZScriptC_Indexes Index290[] = { { 291, 0, 0 } };
static const ZScriptC_Indexes Index291[] = { { 0, 71, 2361 }, { 0, 72, 2362 } };
static const ZScriptC_Indexes Index292[] = { { 293, 0, 0 } };
static const ZScriptC_Indexes Index293[] = { { 0, 71, 2359 }, { 0, 72, 2360 } };
static const ZScriptC_Indexes Index294[] = { { 295, 0, 0 }, { 297, 361, 0 } };
static const ZScriptC_Indexes Index295[] = { { 296, 357, 2075 }, { 0, 359, 2375 }, { 0, 360, 2339 } };
static const ZScriptC_Indexes Index296[] = { { 0, 358, 2076 } };
static const ZScriptC_Indexes Index297[] = { { 298, 0, 0 } };
static const ZScriptC_Indexes Index298[] = { { 0, 6, 2501 }, { 0, 0, 2502 } };
static const ZScriptC_Indexes Index299[] = { { 300, 0, 0 } };
static const ZScriptC_Indexes Index300[] = { { 0, 362, 2878 }, { 0, 363, 2877 } };
static const ZScriptC_Indexes Index301[] = { { 302, 0, 0 }, { 306, 42, 0 } };
static const ZScriptC_Indexes Index302[] = { { 0, 364, 2118 }, { 303, 0, 0 } };
static const ZScriptC_Indexes Index303[] = { { 0, 365, 2121 }, { 304, 366, 0 } };
static const ZScriptC_Indexes Index304[] = { { 305, 0, 0 } };
static const ZScriptC_Indexes Index305[] = { { 0, 367, 2150 }, { 0, 368, 2149 }, { 0, 369, 2151 } };
static const ZScriptC_Indexes Index306[] = { { 307, 0, 0 } };
static const ZScriptC_Indexes Index307[] = { { 0, 370, 2228 }, { 0, 371, 2083 } };
static const ZScriptC_Indexes Index308[] = { { 309, 0, 0 }, { 310, 0, 0 }, { 0, 378, 2051 }, { 0, 379, 2327 } };
static const ZScriptC_Indexes Index309[] = { { 0, 373, 2585 }, { 0, 374, 2135 } };
static const ZScriptC_Indexes Index310[] = { { 0, 375, 2367 }, { 311, 150, 0 } };
static const ZScriptC_Indexes Index311[] = { { 312, 0, 0 } };
static const ZScriptC_Indexes Index312[] = { { 0, 376, 2139 }, { 0, 377, 2137 } };
static const ZScriptC_Indexes Index313[] = { { 314, 0, 0 }, { 510, 0, 0 }, { 0, 721, 2341 }, { 0, 722, 2074 }, { 572, 723, 0 } };
static const ZScriptC_Indexes Index314[] = { { 315, 0, 0 }, { 334, 0, 0 }, { 349, 0, 0 }, { 379, 0, 0 }, { 386, 0, 0 }, { 402, 0, 0 }, { 442, 0, 0 }, { 455, 0, 0 }, { 468, 0, 0 } };
static const ZScriptC_Indexes Index315[] = { { 316, 0, 0 }, { 0, 410, 2331 } };
static const ZScriptC_Indexes Index316[] = { { 317, 0, 0 }, { 0, 384, 2393 }, { 320, 0, 0 }, { 0, 386, 2401 }, { 321, 0, 0 }, { 0, 389, 2188 }, { 322, 0, 0 }, { 0, 392, 2390 }, { 0, 393, 2191 }, { 323, 0, 0 }, { 0, 396, 2185 }, { 324, 0, 0 }, { 333, 0, 0 } };
static const ZScriptC_Indexes Index317[] = { { 0, 380, 2403 }, { 0, 381, 2400 }, { 318, 382, 0 } };
static const ZScriptC_Indexes Index318[] = { { 319, 0, 0 } };
static const ZScriptC_Indexes Index319[] = { { 0, 22, 2177 }, { 0, 383, 2178 } };
static const ZScriptC_Indexes Index320[] = { { 0, 385, 2398 }, { 0, 72, 2389 } };
static const ZScriptC_Indexes Index321[] = { { 0, 387, 2392 }, { 0, 388, 2181 } };
static const ZScriptC_Indexes Index322[] = { { 0, 390, 2179 }, { 0, 391, 2190 } };
static const ZScriptC_Indexes Index323[] = { { 0, 394, 2388 }, { 0, 395, 2192 } };
static const ZScriptC_Indexes Index324[] = { { 0, 397, 2406 }, { 325, 0, 0 }, { 0, 400, 2182 }, { 326, 251, 0 }, { 328, 0, 0 }, { 332, 0, 0 } };
static const ZScriptC_Indexes Index325[] = { { 0, 398, 2409 }, { 0, 399, 2187 } };
static const ZScriptC_Indexes Index326[] = { { 327, 0, 0 } };
static const ZScriptC_Indexes Index327[] = { { 0, 401, 2184 }, { 0, 402, 2183 } };
static const ZScriptC_Indexes Index328[] = { { 329, 198, 0 }, { 0, 405, 2408 } };
static const ZScriptC_Indexes Index329[] = { { 330, 0, 0 } };
static const ZScriptC_Indexes Index330[] = { { 331, 0, 0 }, { 0, 73, 2404 } };
static const ZScriptC_Indexes Index331[] = { { 0, 403, 2407 }, { 0, 404, 2405 } };
static const ZScriptC_Indexes Index332[] = { { 0, 406, 2180 }, { 0, 407, 2402 } };
static const ZScriptC_Indexes Index333[] = { { 0, 408, 2186 }, { 0, 409, 2391 } };
static const ZScriptC_Indexes Index334[] = { { 335, 0, 0 } };
static const ZScriptC_Indexes Index335[] = { { 336, 0, 0 }, { 339, 417, 0 }, { 341, 0, 0 }, { 0, 423, 2426 }, { 344, 174, 0 }, { 0, 426, 2428 }, { 0, 427, 2433 }, { 0, 428, 2437 }, { 346, 0, 0 }, { 347, 431, 0 }, { 0, 433, 2434 } };
static const ZScriptC_Indexes Index336[] = { { 337, 260, 0 }, { 0, 414, 2193 }, { 0, 415, 2424 }, { 0, 416, 2432 } };
static const ZScriptC_Indexes Index337[] = { { 338, 0, 0 } };
static const ZScriptC_Indexes Index338[] = { { 0, 411, 2420 }, { 0, 412, 2419 }, { 0, 413, 2418 } };
static const ZScriptC_Indexes Index339[] = { { 340, 0, 0 } };
static const ZScriptC_Indexes Index340[] = { { 0, 206, 2425 }, { 0, 234, 2422 }, { 0, 55, 2421 }, { 0, 418, 2430 } };
static const ZScriptC_Indexes Index341[] = { { 0, 419, 2429 }, { 342, 251, 0 } };
static const ZScriptC_Indexes Index342[] = { { 343, 0, 0 } };
static const ZScriptC_Indexes Index343[] = { { 0, 420, 2196 }, { 0, 421, 2195 }, { 0, 422, 2197 } };
static const ZScriptC_Indexes Index344[] = { { 345, 0, 0 } };
static const ZScriptC_Indexes Index345[] = { { 0, 424, 2427 }, { 0, 425, 2423 } };
static const ZScriptC_Indexes Index346[] = { { 0, 429, 2194 }, { 0, 430, 2431 } };
static const ZScriptC_Indexes Index347[] = { { 348, 0, 0 } };
static const ZScriptC_Indexes Index348[] = { { 0, 432, 2435 }, { 0, 55, 2436 } };
static const ZScriptC_Indexes Index349[] = { { 350, 0, 0 }, { 0, 471, 2447 } };
static const ZScriptC_Indexes Index350[] = { { 0, 434, 2485 }, { 0, 435, 2484 }, { 351, 0, 0 }, { 355, 0, 0 }, { 358, 0, 0 }, { 361, 0, 0 }, { 371, 0, 0 }, { 0, 461, 2198 }, { 372, 462, 2482 }, { 374, 0, 0 }, { 0, 465, 2454 }, { 375, 0, 0 } };
static const ZScriptC_Indexes Index351[] = { { 352, 436, 0 }, { 354, 0, 0 }, { 0, 439, 2199 } };
static const ZScriptC_Indexes Index352[] = { { 353, 0, 0 } };
static const ZScriptC_Indexes Index353[] = { { 0, 0, 2509 }, { 0, 0, 2510 }, { 0, 0, 2511 }, { 0, 0, 2512 }, { 0, 0, 2513 } };
static const ZScriptC_Indexes Index354[] = { { 0, 437, 2517 }, { 0, 438, 2516 } };
static const ZScriptC_Indexes Index355[] = { { 0, 440, 2493 }, { 0, 441, 2483 }, { 356, 442, 0 } };
static const ZScriptC_Indexes Index356[] = { { 357, 0, 0 } };
static const ZScriptC_Indexes Index357[] = { { 0, 443, 2200 }, { 0, 444, 2201 } };
static const ZScriptC_Indexes Index358[] = { { 359, 445, 0 }, { 0, 448, 2492 } };
static const ZScriptC_Indexes Index359[] = { { 360, 0, 0 } };
static const ZScriptC_Indexes Index360[] = { { 0, 446, 2455 }, { 0, 447, 2456 } };
static const ZScriptC_Indexes Index361[] = { { 362, 449, 0 }, { 364, 0, 0 } };
static const ZScriptC_Indexes Index362[] = { { 363, 0, 0 } };
static const ZScriptC_Indexes Index363[] = { { 0, 450, 2448 }, { 0, 451, 2203 }, { 0, 452, 2449 }, { 0, 453, 2515 } };
static const ZScriptC_Indexes Index364[] = { { 365, 454, 0 }, { 0, 446, 2457 }, { 368, 458, 0 }, { 0, 459, 2450 }, { 0, 447, 2458 } };
static const ZScriptC_Indexes Index365[] = { { 366, 0, 0 } };
static const ZScriptC_Indexes Index366[] = { { 367, 0, 0 }, { 0, 457, 2490 } };
static const ZScriptC_Indexes Index367[] = { { 0, 455, 2488 }, { 0, 456, 2486 } };
static const ZScriptC_Indexes Index368[] = { { 369, 0, 0 } };
static const ZScriptC_Indexes Index369[] = { { 370, 0, 0 }, { 0, 457, 2491 } };
static const ZScriptC_Indexes Index370[] = { { 0, 455, 2489 }, { 0, 456, 2487 } };
static const ZScriptC_Indexes Index371[] = { { 0, 368, 2519 }, { 0, 460, 2508 } };
static const ZScriptC_Indexes Index372[] = { { 373, 0, 0 } };
static const ZScriptC_Indexes Index373[] = { { 0, 6, 2505 }, { 0, 0, 2504 } };
static const ZScriptC_Indexes Index374[] = { { 0, 463, 2518 }, { 0, 464, 2514 } };
static const ZScriptC_Indexes Index375[] = { { 376, 0, 0 }, { 0, 470, 2506 } };
static const ZScriptC_Indexes Index376[] = { { 0, 466, 2202 }, { 377, 467, 0 } };
static const ZScriptC_Indexes Index377[] = { { 378, 0, 0 } };
static const ZScriptC_Indexes Index378[] = { { 0, 468, 2479 }, { 0, 469, 2503 } };
static const ZScriptC_Indexes Index379[] = { { 380, 0, 0 } };
static const ZScriptC_Indexes Index380[] = { { 0, 427, 2548 }, { 0, 472, 2556 }, { 381, 0, 0 }, { 382, 0, 0 }, { 0, 479, 2549 } };
static const ZScriptC_Indexes Index381[] = { { 0, 429, 2236 }, { 0, 473, 2229 } };
static const ZScriptC_Indexes Index382[] = { { 0, 474, 2582 }, { 383, 475, 0 } };
static const ZScriptC_Indexes Index383[] = { { 384, 0, 0 } };
static const ZScriptC_Indexes Index384[] = { { 0, 368, 2552 }, { 0, 476, 2553 }, { 385, 0, 0 } };
static const ZScriptC_Indexes Index385[] = { { 0, 477, 2550 }, { 0, 478, 2551 } };
static const ZScriptC_Indexes Index386[] = { { 387, 0, 0 } };
static const ZScriptC_Indexes Index387[] = { { 0, 480, 2211 }, { 388, 11, 0 }, { 0, 483, 2220 }, { 0, 484, 2219 }, { 390, 0, 0 }, { 396, 41, 0 }, { 0, 491, 2225 }, { 398, 0, 0 }, { 0, 496, 2216 } };
static const ZScriptC_Indexes Index388[] = { { 389, 0, 0 } };
static const ZScriptC_Indexes Index389[] = { { 0, 481, 2224 }, { 0, 482, 2218 } };
static const ZScriptC_Indexes Index390[] = { { 391, 0, 0 } };
static const ZScriptC_Indexes Index391[] = { { 0, 485, 2221 }, { 392, 486, 0 } };
static const ZScriptC_Indexes Index392[] = { { 393, 0, 0 } };
static const ZScriptC_Indexes Index393[] = { { 394, 487, 0 }, { 0, 490, 2205 } };
static const ZScriptC_Indexes Index394[] = { { 395, 0, 0 } };
static const ZScriptC_Indexes Index395[] = { { 0, 488, 2226 }, { 0, 489, 2209 } };
static const ZScriptC_Indexes Index396[] = { { 397, 0, 0 } };
static const ZScriptC_Indexes Index397[] = { { 0, 481, 2223 }, { 0, 482, 2217 } };
static const ZScriptC_Indexes Index398[] = { { 399, 0, 0 }, { 0, 494, 2222 }, { 400, 204, 0 } };
static const ZScriptC_Indexes Index399[] = { { 0, 492, 2207 }, { 0, 493, 2208 } };
static const ZScriptC_Indexes Index400[] = { { 401, 0, 0 } };
static const ZScriptC_Indexes Index401[] = { { 0, 495, 2206 }, { 0, 383, 2210 } };
static const ZScriptC_Indexes Index402[] = { { 403, 0, 0 } };
static const ZScriptC_Indexes Index403[] = { { 404, 254, 0 }, { 406, 154, 0 }, { 410, 0, 0 }, { 413, 0, 0 }, { 418, 0, 0 }, { 0, 512, 2595 }, { 419, 0, 0 }, { 424, 0, 0 }, { 0, 524, 2251 }, { 0, 525, 2255 }, { 428, 0, 0 }, { 0, 528, 2248 }, { 429, 0, 0 }, { 434, 0, 0 }, { 0, 545, 2601 } };
static const ZScriptC_Indexes Index404[] = { { 405, 0, 0 } };
static const ZScriptC_Indexes Index405[] = { { 0, 497, 2247 }, { 0, 498, 2243 }, { 0, 499, 2245 } };
static const ZScriptC_Indexes Index406[] = { { 407, 0, 0 } };
static const ZScriptC_Indexes Index407[] = { { 408, 500, 0 }, { 0, 503, 2598 } };
static const ZScriptC_Indexes Index408[] = { { 409, 0, 0 } };
static const ZScriptC_Indexes Index409[] = { { 0, 501, 2621 }, { 0, 502, 2620 } };
static const ZScriptC_Indexes Index410[] = { { 0, 504, 2250 }, { 411, 0, 0 } };
static const ZScriptC_Indexes Index411[] = { { 412, 0, 0 } };
static const ZScriptC_Indexes Index412[] = { { 0, 505, 2249 }, { 0, 506, 2612 } };
static const ZScriptC_Indexes Index413[] = { { 414, 0, 0 }, { 416, 507, 0 } };
static const ZScriptC_Indexes Index414[] = { { 415, 0, 0 } };
static const ZScriptC_Indexes Index415[] = { { 0, 498, 2244 }, { 0, 499, 2246 } };
static const ZScriptC_Indexes Index416[] = { { 417, 0, 0 } };
static const ZScriptC_Indexes Index417[] = { { 0, 508, 2600 }, { 0, 509, 2613 } };
static const ZScriptC_Indexes Index418[] = { { 0, 510, 2618 }, { 0, 511, 2615 } };
static const ZScriptC_Indexes Index419[] = { { 0, 513, 2611 }, { 420, 204, 0 } };
static const ZScriptC_Indexes Index420[] = { { 421, 0, 0 } };
static const ZScriptC_Indexes Index421[] = { { 0, 42, 2596 }, { 422, 514, 0 }, { 0, 517, 2619 } };
static const ZScriptC_Indexes Index422[] = { { 423, 0, 0 } };
static const ZScriptC_Indexes Index423[] = { { 0, 515, 2616 }, { 0, 516, 2617 } };
static const ZScriptC_Indexes Index424[] = { { 0, 518, 2607 }, { 425, 0, 0 } };
static const ZScriptC_Indexes Index425[] = { { 426, 519, 0 }, { 0, 522, 2252 }, { 0, 523, 2253 } };
static const ZScriptC_Indexes Index426[] = { { 427, 0, 0 } };
static const ZScriptC_Indexes Index427[] = { { 0, 520, 2592 }, { 0, 521, 2591 } };
static const ZScriptC_Indexes Index428[] = { { 0, 526, 2597 }, { 0, 527, 2254 } };
static const ZScriptC_Indexes Index429[] = { { 0, 529, 2599 }, { 430, 530, 0 }, { 0, 534, 2242 }, { 0, 535, 2603 }, { 0, 536, 2256 } };
static const ZScriptC_Indexes Index430[] = { { 431, 0, 0 } };
static const ZScriptC_Indexes Index431[] = { { 0, 531, 2608 }, { 432, 0, 0 } };
static const ZScriptC_Indexes Index432[] = { { 433, 0, 0 } };
static const ZScriptC_Indexes Index433[] = { { 0, 532, 2604 }, { 0, 533, 2605 } };
static const ZScriptC_Indexes Index434[] = { { 0, 537, 2606 }, { 435, 0, 0 }, { 0, 544, 2602 } };
static const ZScriptC_Indexes Index435[] = { { 436, 198, 0 }, { 438, 0, 0 } };
static const ZScriptC_Indexes Index436[] = { { 437, 0, 0 } };
static const ZScriptC_Indexes Index437[] = { { 0, 538, 2614 }, { 0, 539, 2609 } };
static const ZScriptC_Indexes Index438[] = { { 439, 0, 0 } };
static const ZScriptC_Indexes Index439[] = { { 0, 540, 2257 }, { 440, 541, 0 }, { 0, 539, 2610 } };
static const ZScriptC_Indexes Index440[] = { { 441, 0, 0 } };
static const ZScriptC_Indexes Index441[] = { { 0, 542, 2593 }, { 0, 543, 2594 } };
static const ZScriptC_Indexes Index442[] = { { 443, 0, 0 } };
static const ZScriptC_Indexes Index443[] = { { 0, 546, 2266 }, { 444, 0, 0 }, { 447, 0, 0 }, { 0, 552, 2627 }, { 0, 553, 2633 }, { 0, 554, 2630 }, { 448, 0, 0 }, { 449, 557, 0 }, { 451, 0, 0 }, { 0, 562, 2628 }, { 453, 563, 0 } };
static const ZScriptC_Indexes Index444[] = { { 445, 547, 0 }, { 0, 550, 2259 } };
static const ZScriptC_Indexes Index445[] = { { 446, 0, 0 } };
static const ZScriptC_Indexes Index446[] = { { 0, 548, 2636 }, { 0, 549, 2637 } };
static const ZScriptC_Indexes Index447[] = { { 0, 551, 2629 }, { 0, 42, 2634 } };
static const ZScriptC_Indexes Index448[] = { { 0, 555, 2260 }, { 0, 556, 2632 } };
static const ZScriptC_Indexes Index449[] = { { 450, 0, 0 } };
static const ZScriptC_Indexes Index450[] = { { 0, 119, 2635 }, { 0, 558, 2265 } };
static const ZScriptC_Indexes Index451[] = { { 0, 559, 2258 }, { 452, 0, 0 } };
static const ZScriptC_Indexes Index452[] = { { 0, 560, 2263 }, { 0, 561, 2264 } };
static const ZScriptC_Indexes Index453[] = { { 454, 0, 0 } };
static const ZScriptC_Indexes Index454[] = { { 0, 564, 2262 }, { 0, 565, 2261 } };
static const ZScriptC_Indexes Index455[] = { { 456, 0, 0 } };
static const ZScriptC_Indexes Index456[] = { { 0, 566, 2651 }, { 0, 567, 2268 }, { 0, 552, 2661 }, { 457, 0, 0 }, { 458, 0, 0 }, { 463, 0, 0 }, { 466, 581, 0 }, { 0, 582, 2653 } };
static const ZScriptC_Indexes Index457[] = { { 0, 568, 2654 }, { 0, 569, 2652 }, { 0, 570, 2655 } };
static const ZScriptC_Indexes Index458[] = { { 0, 571, 2267 }, { 459, 8, 0 }, { 0, 576, 2656 }, { 0, 577, 2269 } };
static const ZScriptC_Indexes Index459[] = { { 460, 0, 0 } };
static const ZScriptC_Indexes Index460[] = { { 461, 572, 0 }, { 0, 575, 2658 } };
static const ZScriptC_Indexes Index461[] = { { 462, 0, 0 } };
static const ZScriptC_Indexes Index462[] = { { 0, 573, 2270 }, { 0, 574, 2271 } };
static const ZScriptC_Indexes Index463[] = { { 464, 0, 0 } };
static const ZScriptC_Indexes Index464[] = { { 465, 0, 0 }, { 0, 580, 2660 } };
static const ZScriptC_Indexes Index465[] = { { 0, 578, 2659 }, { 0, 579, 2650 } };
static const ZScriptC_Indexes Index466[] = { { 467, 0, 0 } };
static const ZScriptC_Indexes Index467[] = { { 0, 0, 2662 }, { 0, 0, 2663 } };
static const ZScriptC_Indexes Index468[] = { { 469, 0, 0 } };
static const ZScriptC_Indexes Index469[] = { { 470, 0, 0 }, { 471, 0, 0 }, { 472, 0, 0 }, { 476, 0, 0 }, { 477, 595, 0 }, { 479, 0, 0 }, { 482, 0, 0 }, { 483, 0, 0 }, { 490, 0, 0 }, { 491, 0, 0 }, { 492, 0, 0 }, { 493, 0, 0 }, { 0, 624, 2668 }, { 500, 0, 0 }, { 509, 0, 0 } };
static const ZScriptC_Indexes Index470[] = { { 0, 583, 2689 }, { 0, 414, 2275 } };
static const ZScriptC_Indexes Index471[] = { { 0, 584, 2693 }, { 0, 585, 2679 } };
static const ZScriptC_Indexes Index472[] = { { 0, 586, 2683 }, { 473, 65, 0 }, { 475, 0, 0 }, { 0, 591, 2678 } };
static const ZScriptC_Indexes Index473[] = { { 474, 0, 0 } };
static const ZScriptC_Indexes Index474[] = { { 0, 587, 2686 }, { 0, 588, 2687 } };
static const ZScriptC_Indexes Index475[] = { { 0, 589, 2670 }, { 0, 590, 2682 } };
static const ZScriptC_Indexes Index476[] = { { 0, 592, 2274 }, { 0, 593, 2700 }, { 0, 594, 2666 } };
static const ZScriptC_Indexes Index477[] = { { 478, 0, 0 } };
static const ZScriptC_Indexes Index478[] = { { 0, 596, 2272 }, { 0, 597, 2273 } };
static const ZScriptC_Indexes Index479[] = { { 480, 598, 0 }, { 0, 600, 2676 } };
static const ZScriptC_Indexes Index480[] = { { 481, 0, 0 } };
static const ZScriptC_Indexes Index481[] = { { 0, 599, 2673 }, { 0, 47, 2674 } };
static const ZScriptC_Indexes Index482[] = { { 0, 601, 2691 }, { 0, 602, 2696 }, { 0, 603, 2688 } };
static const ZScriptC_Indexes Index483[] = { { 484, 198, 0 }, { 486, 449, 0 }, { 0, 610, 2695 } };
static const ZScriptC_Indexes Index484[] = { { 485, 0, 0 } };
static const ZScriptC_Indexes Index485[] = { { 0, 604, 2672 }, { 0, 605, 2671 } };
static const ZScriptC_Indexes Index486[] = { { 487, 0, 0 } };
static const ZScriptC_Indexes Index487[] = { { 488, 65, 0 }, { 0, 608, 2284 }, { 0, 609, 2283 } };
static const ZScriptC_Indexes Index488[] = { { 489, 0, 0 } };
static const ZScriptC_Indexes Index489[] = { { 0, 606, 2281 }, { 0, 607, 2282 } };
static const ZScriptC_Indexes Index490[] = { { 0, 611, 2665 }, { 0, 612, 2669 } };
static const ZScriptC_Indexes Index491[] = { { 0, 613, 2280 }, { 0, 614, 2680 } };
static const ZScriptC_Indexes Index492[] = { { 0, 615, 2692 }, { 0, 616, 2685 } };
static const ZScriptC_Indexes Index493[] = { { 0, 617, 2684 }, { 494, 0, 0 } };
static const ZScriptC_Indexes Index494[] = { { 495, 0, 0 }, { 496, 0, 0 } };
static const ZScriptC_Indexes Index495[] = { { 0, 618, 2697 }, { 0, 619, 2677 } };
static const ZScriptC_Indexes Index496[] = { { 497, 0, 0 } };
static const ZScriptC_Indexes Index497[] = { { 0, 620, 2285 }, { 0, 621, 2279 }, { 498, 622, 0 } };
static const ZScriptC_Indexes Index498[] = { { 499, 0, 0 } };
static const ZScriptC_Indexes Index499[] = { { 0, 90, 2698 }, { 0, 623, 2690 } };
static const ZScriptC_Indexes Index500[] = { { 501, 0, 0 }, { 504, 628, 0 } };
static const ZScriptC_Indexes Index501[] = { { 502, 625, 0 }, { 0, 627, 2699 } };
static const ZScriptC_Indexes Index502[] = { { 503, 0, 0 } };
static const ZScriptC_Indexes Index503[] = { { 0, 626, 2694 }, { 0, 42, 2664 } };
static const ZScriptC_Indexes Index504[] = { { 505, 0, 0 } };
static const ZScriptC_Indexes Index505[] = { { 506, 0, 0 }, { 0, 631, 2278 } };
static const ZScriptC_Indexes Index506[] = { { 507, 0, 0 } };
static const ZScriptC_Indexes Index507[] = { { 508, 629, 2277 }, { 0, 125, 2276 } };
static const ZScriptC_Indexes Index508[] = { { 0, 630, 2681 } };
static const ZScriptC_Indexes Index509[] = { { 0, 632, 2667 }, { 0, 633, 2675 } };
static const ZScriptC_Indexes Index510[] = { { 511, 0, 0 }, { 535, 0, 0 }, { 542, 0, 0 } };
static const ZScriptC_Indexes Index511[] = { { 512, 0, 0 } };
static const ZScriptC_Indexes Index512[] = { { 513, 0, 0 }, { 514, 636, 0 }, { 516, 0, 0 }, { 517, 0, 0 }, { 0, 552, 2710 }, { 0, 647, 2298 }, { 0, 648, 2716 }, { 0, 649, 2290 }, { 0, 650, 2750 }, { 522, 0, 0 }, { 0, 656, 2706 }, { 0, 657, 2751 }, { 0, 658, 2714 }, { 0, 659, 2715 }, { 526, 0, 0 }, { 534, 0, 0 } };
static const ZScriptC_Indexes Index513[] = { { 0, 634, 2291 }, { 0, 635, 2286 }, { 0, 262, 2711 } };
static const ZScriptC_Indexes Index514[] = { { 515, 0, 0 } };
static const ZScriptC_Indexes Index515[] = { { 0, 637, 2732 }, { 0, 638, 2733 } };
static const ZScriptC_Indexes Index516[] = { { 0, 639, 2721 }, { 0, 640, 2724 } };
static const ZScriptC_Indexes Index517[] = { { 518, 641, 0 }, { 0, 643, 2292 }, { 520, 436, 0 }, { 0, 646, 2294 } };
static const ZScriptC_Indexes Index518[] = { { 519, 0, 0 } };
static const ZScriptC_Indexes Index519[] = { { 0, 18, 2748 }, { 0, 642, 2749 } };
static const ZScriptC_Indexes Index520[] = { { 521, 0, 0 } };
static const ZScriptC_Indexes Index521[] = { { 0, 644, 2736 }, { 0, 645, 2712 } };
static const ZScriptC_Indexes Index522[] = { { 0, 651, 2734 }, { 523, 652, 0 } };
static const ZScriptC_Indexes Index523[] = { { 524, 0, 0 } };
static const ZScriptC_Indexes Index524[] = { { 0, 653, 2295 }, { 525, 0, 0 } };
static const ZScriptC_Indexes Index525[] = { { 0, 654, 2296 }, { 0, 655, 2297 } };
static const ZScriptC_Indexes Index526[] = { { 527, 660, 0 }, { 0, 429, 2293 }, { 529, 0, 0 }, { 530, 662, 0 } };
static const ZScriptC_Indexes Index527[] = { { 528, 0, 0 } };
static const ZScriptC_Indexes Index528[] = { { 0, 146, 2720 }, { 0, 446, 2287 } };
static const ZScriptC_Indexes Index529[] = { { 0, 18, 2713 }, { 0, 661, 2708 } };
static const ZScriptC_Indexes Index530[] = { { 531, 0, 0 } };
static const ZScriptC_Indexes Index531[] = { { 532, 663, 2722 }, { 533, 0, 0 } };
static const ZScriptC_Indexes Index532[] = { { 0, 664, 2723 } };
static const ZScriptC_Indexes Index533[] = { { 0, 665, 2289 }, { 0, 65, 2288 } };
static const ZScriptC_Indexes Index534[] = { { 0, 666, 2709 }, { 0, 667, 2753 }, { 0, 668, 2752 } };
static const ZScriptC_Indexes Index535[] = { { 536, 0, 0 } };
static const ZScriptC_Indexes Index536[] = { { 537, 669, 0 }, { 0, 670, 2780 }, { 0, 671, 2824 }, { 0, 672, 2820 }, { 539, 0, 0 }, { 540, 674, 0 } };
static const ZScriptC_Indexes Index537[] = { { 538, 0, 0 } };
static const ZScriptC_Indexes Index538[] = { { 0, 16, 2821 }, { 0, 36, 2822 } };
static const ZScriptC_Indexes Index539[] = { { 0, 429, 2299 }, { 0, 673, 2300 } };
static const ZScriptC_Indexes Index540[] = { { 541, 0, 0 } };
static const ZScriptC_Indexes Index541[] = { { 0, 675, 2825 }, { 0, 676, 2823 } };
static const ZScriptC_Indexes Index542[] = { { 543, 0, 0 } };
static const ZScriptC_Indexes Index543[] = { { 544, 0, 0 }, { 547, 0, 0 }, { 548, 683, 0 }, { 550, 0, 0 }, { 0, 690, 2854 }, { 0, 691, 2837 }, { 0, 692, 2868 }, { 552, 0, 0 }, { 556, 0, 0 }, { 0, 699, 2847 }, { 0, 700, 2845 }, { 558, 701, 0 }, { 560, 0, 0 }, { 0, 710, 2844 }, { 565, 0, 0 }, { 566, 0, 0 }, { 570, 717, 0 }, { 0, 719, 2862 }, { 0, 720, 2834 } };
static const ZScriptC_Indexes Index544[] = { { 0, 677, 2848 }, { 0, 414, 2320 }, { 545, 0, 0 } };
static const ZScriptC_Indexes Index545[] = { { 546, 0, 0 } };
static const ZScriptC_Indexes Index546[] = { { 0, 678, 2853 }, { 0, 679, 2864 } };
static const ZScriptC_Indexes Index547[] = { { 0, 680, 2858 }, { 0, 681, 2322 }, { 0, 682, 2859 } };
static const ZScriptC_Indexes Index548[] = { { 549, 0, 0 } };
static const ZScriptC_Indexes Index549[] = { { 0, 684, 2830 }, { 0, 685, 2828 }, { 0, 686, 2829 } };
static const ZScriptC_Indexes Index550[] = { { 551, 0, 0 } };
static const ZScriptC_Indexes Index551[] = { { 0, 687, 2836 }, { 0, 688, 2855 }, { 0, 689, 2861 } };
static const ZScriptC_Indexes Index552[] = { { 553, 0, 0 } };
static const ZScriptC_Indexes Index553[] = { { 554, 693, 0 }, { 0, 694, 2846 } };
static const ZScriptC_Indexes Index554[] = { { 555, 0, 0 } };
static const ZScriptC_Indexes Index555[] = { { 0, 6, 2324 }, { 0, 0, 2323 } };
static const ZScriptC_Indexes Index556[] = { { 0, 629, 2831 }, { 557, 0, 0 }, { 0, 698, 2867 } };
static const ZScriptC_Indexes Index557[] = { { 0, 695, 2869 }, { 0, 696, 2856 }, { 0, 697, 2839 } };
static const ZScriptC_Indexes Index558[] = { { 559, 0, 0 } };
static const ZScriptC_Indexes Index559[] = { { 0, 702, 2838 }, { 0, 703, 2841 } };
static const ZScriptC_Indexes Index560[] = { { 561, 704, 2850 }, { 562, 706, 2857 }, { 563, 707, 0 } };
static const ZScriptC_Indexes Index561[] = { { 0, 705, 2851 } };
static const ZScriptC_Indexes Index562[] = { { 0, 686, 2852 } };
static const ZScriptC_Indexes Index563[] = { { 564, 0, 0 } };
static const ZScriptC_Indexes Index564[] = { { 0, 708, 2826 }, { 0, 709, 2835 } };
static const ZScriptC_Indexes Index565[] = { { 0, 429, 2321 }, { 0, 711, 2827 }, { 0, 712, 2863 } };
static const ZScriptC_Indexes Index566[] = { { 567, 0, 0 }, { 0, 716, 2832 } };
static const ZScriptC_Indexes Index567[] = { { 0, 713, 2860 }, { 568, 467, 0 } };
static const ZScriptC_Indexes Index568[] = { { 569, 0, 0 } };
static const ZScriptC_Indexes Index569[] = { { 0, 714, 2843 }, { 0, 715, 2842 } };
static const ZScriptC_Indexes Index570[] = { { 571, 0, 2833 } };
static const ZScriptC_Indexes Index571[] = { { 0, 718, 2866 }, { 0, 520, 2840 } };
static const ZScriptC_Indexes Index572[] = { { 573, 0, 0 } };
static const ZScriptC_Indexes Index573[] = { { 0, 724, 2055 }, { 0, 725, 2092 }, { 574, 726, 0 }, { 0, 729, 2093 } };
static const ZScriptC_Indexes Index574[] = { { 575, 0, 0 } };
static const ZScriptC_Indexes Index575[] = { { 0, 727, 2143 }, { 0, 728, 2144 } };
static const ZScriptC_Indexes Index576[] = { { 577, 0, 0 } };
static const ZScriptC_Indexes Index577[] = { { 0, 73, 2371 }, { 0, 731, 2865 } };
static const ZScriptC_Indexes Index578[] = { { 579, 732, 0 }, { 0, 737, 2212 } };
static const ZScriptC_Indexes Index579[] = { { 580, 0, 0 } };
static const ZScriptC_Indexes Index580[] = { { 581, 733, 0 }, { 0, 734, 2057 }, { 583, 735, 2056 } };
static const ZScriptC_Indexes Index581[] = { { 582, 0, 0 } };
static const ZScriptC_Indexes Index582[] = { { 0, 705, 2167 }, { 0, 17, 2168 } };
static const ZScriptC_Indexes Index583[] = { { 0, 736, 2338 } };
static const ZScriptC_Indexes Index584[] = { { 585, 0, 0 }, { 0, 747, 2335 }, { 0, 748, 2107 }, { 590, 0, 0 }, { 0, 753, 2394 }, { 0, 754, 2638 } };
static const ZScriptC_Indexes Index585[] = { { 586, 0, 0 }, { 0, 746, 2066 } };
static const ZScriptC_Indexes Index586[] = { { 587, 0, 0 } };
static const ZScriptC_Indexes Index587[] = { { 588, 0, 0 }, { 0, 741, 2108 }, { 0, 645, 2109 }, { 0, 742, 2113 }, { 589, 0, 0 }, { 0, 745, 2111 } };
static const ZScriptC_Indexes Index588[] = { { 0, 738, 2110 }, { 0, 739, 2112 }, { 0, 740, 2115 } };
static const ZScriptC_Indexes Index589[] = { { 0, 743, 2116 }, { 0, 744, 2114 } };
static const ZScriptC_Indexes Index590[] = { { 0, 749, 2328 }, { 591, 750, 0 } };
static const ZScriptC_Indexes Index591[] = { { 592, 0, 0 } };
static const ZScriptC_Indexes Index592[] = { { 0, 751, 2376 }, { 0, 752, 2377 } };
static const ZScriptC_Indexes Index593[] = { { 594, 0, 0 }, { 601, 0, 0 }, { 0, 767, 2358 } };
static const ZScriptC_Indexes Index594[] = { { 595, 251, 0 }, { 0, 760, 2345 } };
static const ZScriptC_Indexes Index595[] = { { 596, 0, 0 } };
static const ZScriptC_Indexes Index596[] = { { 597, 0, 0 }, { 0, 759, 2417 }, { 600, 0, 0 } };
static const ZScriptC_Indexes Index597[] = { { 0, 755, 2876 }, { 598, 756, 0 } };
static const ZScriptC_Indexes Index598[] = { { 599, 0, 0 } };
static const ZScriptC_Indexes Index599[] = { { 0, 757, 2172 }, { 0, 758, 2170 } };
static const ZScriptC_Indexes Index600[] = { { 0, 6, 2416 }, { 0, 0, 2415 } };
static const ZScriptC_Indexes Index601[] = { { 602, 761, 2363 }, { 0, 762, 2065 }, { 603, 763, 0 }, { 0, 766, 2352 } };
static const ZScriptC_Indexes Index602[] = { { 0, 305, 2364 } };
static const ZScriptC_Indexes Index603[] = { { 604, 0, 0 } };
static const ZScriptC_Indexes Index604[] = { { 0, 764, 2353 }, { 0, 765, 2374 } };
static const ZScriptC_Indexes Index605[] = { { 0, 768, 2395 }, { 606, 0, 0 }, { 607, 0, 0 }, { 615, 60, 0 }, { 0, 777, 2365 }, { 617, 0, 0 }, { 624, 0, 0 } };
static const ZScriptC_Indexes Index606[] = { { 0, 769, 2063 }, { 0, 770, 2117 } };
static const ZScriptC_Indexes Index607[] = { { 608, 771, 0 }, { 614, 0, 0 } };
static const ZScriptC_Indexes Index608[] = { { 609, 0, 0 } };
static const ZScriptC_Indexes Index609[] = { { 610, 0, 0 }, { 0, 773, 2166 } };
static const ZScriptC_Indexes Index610[] = { { 0, 705, 2071 }, { 0, 17, 2072 }, { 611, 772, 0 } };
static const ZScriptC_Indexes Index611[] = { { 612, 0, 0 } };
static const ZScriptC_Indexes Index612[] = { { 0, 734, 2069 }, { 613, 735, 2068 } };
static const ZScriptC_Indexes Index613[] = { { 0, 736, 2070 } };
static const ZScriptC_Indexes Index614[] = { { 0, 774, 2849 }, { 0, 775, 2586 }, { 0, 776, 2333 } };
static const ZScriptC_Indexes Index615[] = { { 616, 0, 0 } };
static const ZScriptC_Indexes Index616[] = { { 0, 349, 2125 }, { 0, 350, 2584 } };
static const ZScriptC_Indexes Index617[] = { { 618, 0, 0 }, { 621, 0, 0 }, { 0, 785, 2174 } };
static const ZScriptC_Indexes Index618[] = { { 0, 778, 2213 }, { 619, 0, 0 } };
static const ZScriptC_Indexes Index619[] = { { 620, 0, 0 } };
static const ZScriptC_Indexes Index620[] = { { 0, 779, 2214 }, { 0, 780, 2397 } };
static const ZScriptC_Indexes Index621[] = { { 622, 0, 0 } };
static const ZScriptC_Indexes Index622[] = { { 0, 781, 2062 }, { 623, 782, 2587 }, { 0, 784, 2366 } };
static const ZScriptC_Indexes Index623[] = { { 0, 783, 2126 } };
static const ZScriptC_Indexes Index624[] = { { 0, 786, 2140 }, { 0, 787, 2123 } };
static const ZScriptC_Indexes Index625[] = { { 0, 788, 2873 }, { 0, 789, 2639 }, { 626, 790, 2138 }, { 627, 0, 0 } };
static const ZScriptC_Indexes Index626[] = { { 0, 791, 2136 } };
static const ZScriptC_Indexes Index627[] = { { 628, 792, 0 }, { 0, 759, 2444 }, { 630, 0, 0 } };
static const ZScriptC_Indexes Index628[] = { { 629, 0, 0 } };
static const ZScriptC_Indexes Index629[] = { { 0, 757, 2171 }, { 0, 758, 2169 } };
static const ZScriptC_Indexes Index630[] = { { 0, 6, 2443 }, { 0, 0, 2442 } };
static const ZScriptC_Indexes Index631[] = { { 632, 0, 0 }, { 633, 795, 0 }, { 635, 797, 0 } };
static const ZScriptC_Indexes Index632[] = { { 0, 793, 2342 }, { 0, 794, 2067 } };
static const ZScriptC_Indexes Index633[] = { { 634, 0, 0 } };
static const ZScriptC_Indexes Index634[] = { { 0, 336, 2227 }, { 0, 796, 2334 } };
static const ZScriptC_Indexes Index635[] = { { 636, 0, 0 } };
static const ZScriptC_Indexes Index636[] = { { 0, 798, 2157 }, { 0, 799, 2156 } };
static const ZScriptC_Indexes Index637[] = { { 638, 0, 0 }, { 641, 0, 0 } };
static const ZScriptC_Indexes Index638[] = { { 0, 800, 2215 }, { 639, 467, 0 }, { 0, 803, 2387 } };
static const ZScriptC_Indexes Index639[] = { { 640, 0, 0 } };
static const ZScriptC_Indexes Index640[] = { { 0, 801, 2870 }, { 0, 802, 2871 } };
static const ZScriptC_Indexes Index641[] = { { 642, 0, 0 }, { 0, 806, 2330 } };
static const ZScriptC_Indexes Index642[] = { { 0, 804, 2329 }, { 0, 805, 2872 } };

static const ZScriptC_ZMessage ZScriptC_ZMessages[] = {
    { "abcdefghiklmnoprstuw", Index0 },
    { "cu", Index1 },
    { "ct", Index2 },
    { "s", Index3 },
    { "dg", Index4 },
    { "io", Index5 },
    { "ov", Index6 },
    { "n", Index7 },
    { "ahos", Index8 },
    { "fn", Index9 },
    { "e", Index10 },
    { "ds", Index11 },
    { "r", Index12 },
    { "cdhipu", Index13 },
    { "aer", Index14 },
    { "eu", Index15 },
    { "e", Index16 },
    { "er", Index17 },
    { "f", Index18 },
    { "or", Index19 },
    { "ahoru", Index20 },
    { "lmnr", Index21 },
    { "_e", Index22 },
    { "el", Index23 },
    { "_", Index24 },
    { "fp", Index25 },
    { "ae", Index26 },
    { "ac", Index27 },
    { "k", Index28 },
    { "di", Index29 },
    { "e", Index30 },
    { "el", Index31 },
    { "e", Index32 },
    { "elr", Index33 },
    { "m", Index34 },
    { "el", Index35 },
    { "nv", Index36 },
    { "st", Index37 },
    { "r", Index38 },
    { "co", Index39 },
    { "r", Index40 },
    { "bfu", Index41 },
    { "eo", Index42 },
    { "t", Index43 },
    { "es", Index44 },
    { "_", Index45 },
    { "es", Index46 },
    { "2", Index47 },
    { "eior", Index48 },
    { "ac", Index49 },
    { "e", Index50 },
    { "is", Index51 },
    { "ansz", Index52 },
    { "g", Index53 },
    { "er", Index54 },
    { "a", Index55 },
    { "br", Index56 },
    { "r", Index57 },
    { "cfopu", Index58 },
    { "r", Index59 },
    { "eo", Index60 },
    { "o", Index61 },
    { "g", Index62 },
    { "is", Index63 },
    { "3nsvx", Index64 },
    { "dt", Index65 },
    { "r", Index66 },
    { "bdhlmsz", Index67 },
    { "e", Index68 },
    { "nx", Index69 },
    { "_degkms", Index70 },
    { "bgmt", Index71 },
    { "o", Index72 },
    { "befimrst", Index73 },
    { "au", Index74 },
    { "r", Index75 },
    { "ns", Index76 },
    { "t", Index77 },
    { "aeo", Index78 },
    { "ir", Index79 },
    { "rx", Index80 },
    { "e", Index81 },
    { "lr", Index82 },
    { "p", Index83 },
    { "lr", Index84 },
    { "s", Index85 },
    { "gip", Index86 },
    { "o", Index87 },
    { "01", Index88 },
    { "0123569", Index89 },
    { "_", Index90 },
    { "bg", Index91 },
    { "au", Index92 },
    { "_", Index93 },
    { "ck", Index94 },
    { "s", Index95 },
    { "gir", Index96 },
    { "_", Index97 },
    { "acdeghiprstvw", Index98 },
    { "oru", Index99 },
    { "ah", Index100 },
    { "rt", Index101 },
    { "y", Index102 },
    { "_cd", Index103 },
    { "cfist", Index104 },
    { "s", Index105 },
    { "imt", Index106 },
    { "ao", Index107 },
    { "k", Index108 },
    { "it", Index109 },
    { "br", Index110 },
    { "o", Index111 },
    { "rt", Index112 },
    { "el", Index113 },
    { "e", Index114 },
    { "dg", Index115 },
    { "t", Index116 },
    { "dr", Index117 },
    { "ar", Index118 },
    { "a", Index119 },
    { "ln", Index120 },
    { "_pr", Index121 },
    { "abcdeghilmorstw", Index122 },
    { "t", Index123 },
    { "bo", Index124 },
    { "r", Index125 },
    { "aglms", Index126 },
    { "o", Index127 },
    { "ot", Index128 },
    { "i", Index129 },
    { "o", Index130 },
    { "dm", Index131 },
    { "o", Index132 },
    { "fn", Index133 },
    { "aho", Index134 },
    { "ao", Index135 },
    { "r", Index136 },
    { "aciw", Index137 },
    { "rs", Index138 },
    { "ks", Index139 },
    { "a", Index140 },
    { "g", Index141 },
    { "bc", Index142 },
    { "a", Index143 },
    { "cs", Index144 },
    { "d", Index145 },
    { "elr", Index146 },
    { "im", Index147 },
    { "ips", Index148 },
    { "g", Index149 },
    { "mo", Index150 },
    { "eio", Index151 },
    { "e", Index152 },
    { "du", Index153 },
    { "a", Index154 },
    { "gsw", Index155 },
    { "t", Index156 },
    { "gt", Index157 },
    { "aeu", Index158 },
    { "m", Index159 },
    { "el", Index160 },
    { "e", Index161 },
    { "ar", Index162 },
    { "s", Index163 },
    { "ae", Index164 },
    { "ei", Index165 },
    { "e", Index166 },
    { "rt", Index167 },
    { "y", Index168 },
    { "adprs", Index169 },
    { "et", Index170 },
    { "r", Index171 },
    { "ds", Index172 },
    { "_", Index173 },
    { "bs", Index174 },
    { "bu", Index175 },
    { "tw", Index176 },
    { "abcdgisty", Index177 },
    { "h", Index178 },
    { "oy", Index179 },
    { "am", Index180 },
    { "s", Index181 },
    { "ginrs", Index182 },
    { "01", Index183 },
    { "_", Index184 },
    { "acdfghlmoprst", Index185 },
    { "ft", Index186 },
    { "r", Index187 },
    { "as", Index188 },
    { "nr", Index189 },
    { "eo", Index190 },
    { "2", Index191 },
    { "ht", Index192 },
    { "eo", Index193 },
    { "k", Index194 },
    { "as", Index195 },
    { "v", Index196 },
    { "ae", Index197 },
    { "_chp", Index198 },
    { "abcdefghklps", Index199 },
    { "bgr", Index200 },
    { "t", Index201 },
    { "acdfit", Index202 },
    { "pr", Index203 },
    { "io", Index204 },
    { "r", Index205 },
    { "cdinr", Index206 },
    { "m", Index207 },
    { "el", Index208 },
    { "e", Index209 },
    { "at", Index210 },
    { "au", Index211 },
    { "o", Index212 },
    { "mn", Index213 },
    { "i", Index214 },
    { "ap", Index215 },
    { "e", Index216 },
    { "nx", Index217 },
    { "e", Index218 },
    { "nx", Index219 },
    { "l", Index220 },
    { "_rw", Index221 },
    { "l", Index222 },
    { "des", Index223 },
    { "e", Index224 },
    { "r", Index225 },
    { "ad", Index226 },
    { "r", Index227 },
    { "123", Index228 },
    { "nx", Index229 },
    { "r", Index230 },
    { "hi", Index231 },
    { "e", Index232 },
    { "al", Index233 },
    { "eo", Index234 },
    { "u", Index235 },
    { "ay", Index236 },
    { "d", Index237 },
    { "n", Index238 },
    { "iv", Index239 },
    { "m", Index240 },
    { "el", Index241 },
    { "m", Index242 },
    { "el", Index243 },
    { "ae", Index244 },
    { "e", Index245 },
    { "al", Index246 },
    { "ry", Index247 },
    { "o", Index248 },
    { "fn", Index249 },
    { "o", Index250 },
    { "dsv", Index251 },
    { "hpt", Index252 },
    { "e", Index253 },
    { "el", Index254 },
    { "ao", Index255 },
    { "t", Index256 },
    { "cdkl", Index257 },
    { "e", Index258 },
    { "ils", Index259 },
    { "m", Index260 },
    { "io", Index261 },
    { "mw", Index262 },
    { "_", Index263 },
    { "ceops", Index264 },
    { "k", Index265 },
    { "mu", Index266 },
    { "lt", Index267 },
    { "ior", Index268 },
    { "gr", Index269 },
    { "_", Index270 },
    { "bcr", Index271 },
    { "e", Index272 },
    { "ap", Index273 },
    { "e", Index274 },
    { "ds", Index275 },
    { "ai", Index276 },
    { "e", Index277 },
    { "es", Index278 },
    { "loqru", Index279 },
    { "t", Index280 },
    { "12", Index281 },
    { "eimo", Index282 },
    { "dt", Index283 },
    { "e", Index284 },
    { "st", Index285 },
    { "n", Index286 },
    { "_cil", Index287 },
    { "s", Index288 },
    { "lt", Index289 },
    { "e", Index290 },
    { "nx", Index291 },
    { "e", Index292 },
    { "nx", Index293 },
    { "3_", Index294 },
    { "ehu", Index295 },
    { "n", Index296 },
    { "o", Index297 },
    { "fn", Index298 },
    { "_", Index299 },
    { "hl", Index300 },
    { "nt", Index301 },
    { "iv", Index302 },
    { "ae", Index303 },
    { "r", Index304 },
    { "adu", Index305 },
    { "m", Index306 },
    { "pw", Index307 },
    { "eino", Index308 },
    { "av", Index309 },
    { "eg", Index310 },
    { "t", Index311 },
    { "bs", Index312 },
    { "01aes", Index313 },
    { "012345689", Index314 },
    { "_r", Index315 },
    { "cdeghikmoprst", Index316 },
    { "aho", Index317 },
    { "d", Index318 },
    { "uw", Index319 },
    { "nx", Index320 },
    { "im", Index321 },
    { "in", Index322 },
    { "hs", Index323 },
    { "cehktw", Index324 },
    { "an", Index325 },
    { "p", Index326 },
    { "hs", Index327 },
    { "ao", Index328 },
    { "t", Index329 },
    { "bd", Index330 },
    { "lu", Index331 },
    { "ai", Index332 },
    { "er", Index333 },
    { "_", Index334 },
    { "adefgmnrstw", Index335 },
    { "glrt", Index336 },
    { "t", Index337 },
    { "inr", Index338 },
    { "n", Index339 },
    { "dnrs", Index340 },
    { "sx", Index341 },
    { "t", Index342 },
    { "bpt", Index343 },
    { "d", Index344 },
    { "ar", Index345 },
    { "et", Index346 },
    { "t", Index347 },
    { "cr", Index348 },
    { "_c", Index349 },
    { "bcdeghijlmst", Index350 },
    { "ior", Index351 },
    { "g", Index352 },
    { "12345", Index353 },
    { "gs", Index354 },
    { "nsx", Index355 },
    { "x", Index356 },
    { "hp", Index357 },
    { "ou", Index358 },
    { "n", Index359 },
    { "io", Index360 },
    { "im", Index361 },
    { "n", Index362 },
    { "ehlt", Index363 },
    { "eilno", Index364 },
    { "r", Index365 },
    { "ps", Index366 },
    { "ai", Index367 },
    { "e", Index368 },
    { "ps", Index369 },
    { "ai", Index370 },
    { "dn", Index371 },
    { "o", Index372 },
    { "fn", Index373 },
    { "au", Index374 },
    { "ar", Index375 },
    { "kl", Index376 },
    { "o", Index377 },
    { "bp", Index378 },
    { "_", Index379 },
    { "npstw", Index380 },
    { "et", Index381 },
    { "ao", Index382 },
    { "s", Index383 },
    { "dfr", Index384 },
    { "eu", Index385 },
    { "_", Index386 },
    { "acdehopst", Index387 },
    { "g", Index388 },
    { "al", Index389 },
    { "i", Index390 },
    { "dt", Index391 },
    { "p", Index392 },
    { "il", Index393 },
    { "p", Index394 },
    { "ak", Index395 },
    { "g", Index396 },
    { "al", Index397 },
    { "eht", Index398 },
    { "dt", Index399 },
    { "t", Index400 },
    { "sw", Index401 },
    { "_", Index402 },
    { "abcdefghiklopsw", Index403 },
    { "d", Index404 },
    { "dst", Index405 },
    { "q", Index406 },
    { "br", Index407 },
    { "n", Index408 },
    { "ls", Index409 },
    { "al", Index410 },
    { "o", Index411 },
    { "sw", Index412 },
    { "eo", Index413 },
    { "c", Index414 },
    { "st", Index415 },
    { "p", Index416 },
    { "lo", Index417 },
    { "an", Index418 },
    { "au", Index419 },
    { "d", Index420 },
    { "eos", Index421 },
    { "g", Index422 },
    { "ar", Index423 },
    { "im", Index424 },
    { "cel", Index425 },
    { "s", Index426 },
    { "tw", Index427 },
    { "eo", Index428 },
    { "ahilo", Index429 },
    { "e", Index430 },
    { "cs", Index431 },
    { "t", Index432 },
    { "ao", Index433 },
    { "htw", Index434 },
    { "ao", Index435 },
    { "t", Index436 },
    { "fg", Index437 },
    { "p", Index438 },
    { "cfg", Index439 },
    { "w", Index440 },
    { "du", Index441 },
    { "_", Index442 },
    { "abdehmprstw", Index443 },
    { "or", Index444 },
    { "_", Index445 },
    { "gh", Index446 },
    { "ei", Index447 },
    { "lo", Index448 },
    { "d", Index449 },
    { "ap", Index450 },
    { "et", Index451 },
    { "ao", Index452 },
    { "e", Index453 },
    { "ps", Index454 },
    { "_", Index455 },
    { "cdeipstw", Index456 },
    { "lmn", Index457 },
    { "ilou", Index458 },
    { "e", Index459 },
    { "ir", Index460 },
    { "t", Index461 },
    { "ot", Index462 },
    { "t", Index463 },
    { "ao", Index464 },
    { "ry", Index465 },
    { "r", Index466 },
    { "12", Index467 },
    { "_", Index468 },
    { "abcdefghnprstwy", Index469 },
    { "bl", Index470 },
    { "el", Index471 },
    { "ehor", Index472 },
    { "t", Index473 },
    { "bc", Index474 },
    { "mn", Index475 },
    { "ior", Index476 },
    { "t", Index477 },
    { "hp", Index478 },
    { "ir", Index479 },
    { "s", Index480 },
    { "be", Index481 },
    { "eor", Index482 },
    { "eim", Index483 },
    { "e", Index484 },
    { "it", Index485 },
    { "n", Index486 },
    { "cdw", Index487 },
    { "n", Index488 },
    { "dn", Index489 },
    { "eo", Index490 },
    { "lr", Index491 },
    { "ei", Index492 },
    { "pt", Index493 },
    { "ao", Index494 },
    { "ry", Index495 },
    { "p", Index496 },
    { "dlw", Index497 },
    { "h", Index498 },
    { "fi", Index499 },
    { "ae", Index500 },
    { "is", Index501 },
    { "r", Index502 },
    { "hm", Index503 },
    { "g", Index504 },
    { "bo", Index505 },
    { "e", Index506 },
    { "gl", Index507 },
    { "b", Index508 },
    { "eo", Index509 },
    { "012", Index510 },
    { "_", Index511 },
    { "abcdefghikmnopst", Index512 },
    { "cfr", Index513 },
    { "r", Index514 },
    { "gs", Index515 },
    { "ho", Index516 },
    { "aeir", Index517 },
    { "t", Index518 },
    { "ao", Index519 },
    { "g", Index520 },
    { "bf", Index521 },
    { "ei", Index522 },
    { "_", Index523 },
    { "as", Index524 },
    { "ch", Index525 },
    { "cetu", Index526 },
    { "t", Index527 },
    { "ai", Index528 },
    { "ao", Index529 },
    { "e", Index530 },
    { "_d", Index531 },
    { "_", Index532 },
    { "in", Index533 },
    { "aer", Index534 },
    { "_", Index535 },
    { "bcdlst", Index536 },
    { "r", Index537 },
    { "el", Index538 },
    { "ep", Index539 },
    { "k", Index540 },
    { "bw", Index541 },
    { "_", Index542 },
    { "abcdefghijklmrstwxy", Index543 },
    { "clt", Index544 },
    { "t", Index545 },
    { "ao", Index546 },
    { "eou", Index547 },
    { "r", Index548 },
    { "ctw", Index549 },
    { "o", Index550 },
    { "gnx", Index551 },
    { "i", Index552 },
    { "gt", Index553 },
    { "o", Index554 },
    { "fn", Index555 },
    { "mnw", Index556 },
    { "bft", Index557 },
    { "o", Index558 },
    { "bk", Index559 },
    { "aor", Index560 },
    { "a", Index561 },
    { "t", Index562 },
    { "a", Index563 },
    { "lt", Index564 },
    { "etw", Index565 },
    { "ao", Index566 },
    { "kl", Index567 },
    { "o", Index568 },
    { "1n", Index569 },
    { "t", Index570 },
    { "ft", Index571 },
    { "_", Index572 },
    { "glsu", Index573 },
    { "t", Index574 },
    { "ao", Index575 },
    { "t", Index576 },
    { "dt", Index577 },
    { "bn", Index578 },
    { "t", Index579 },
    { "mnv", Index580 },
    { "r", Index581 },
    { "ad", Index582 },
    { "u", Index583 },
    { "aehosu", Index584 },
    { "tu", Index585 },
    { "h", Index586 },
    { "cefnor", Index587 },
    { "ahl", Index588 },
    { "np", Index589 },
    { "di", Index590 },
    { "m", Index591 },
    { "ei", Index592 },
    { "aeu", Index593 },
    { "dg", Index594 },
    { "o", Index595 },
    { "cdo", Index596 },
    { "ho", Index597 },
    { "_", Index598 },
    { "hs", Index599 },
    { "fn", Index600 },
    { "lmsv", Index601 },
    { "d", Index602 },
    { "e", Index603 },
    { "fs", Index604 },
    { "acehitu", Index605 },
    { "ar", Index606 },
    { "ct", Index607 },
    { "a", Index608 },
    { "_n", Index609 },
    { "ado", Index610 },
    { "t", Index611 },
    { "nv", Index612 },
    { "u", Index613 },
    { "art", Index614 },
    { "w", Index615 },
    { "st", Index616 },
    { "aou", Index617 },
    { "nr", Index618 },
    { "t", Index619 },
    { "tw", Index620 },
    { "p", Index621 },
    { "cfs", Index622 },
    { "f", Index623 },
    { "br", Index624 },
    { "aeov", Index625 },
    { "o", Index626 },
    { "cdo", Index627 },
    { "_", Index628 },
    { "hs", Index629 },
    { "fn", Index630 },
    { "npt", Index631 },
    { "mp", Index632 },
    { "e", Index633 },
    { "ps", Index634 },
    { "x", Index635 },
    { "lr", Index636 },
    { "ac", Index637 },
    { "ily", Index638 },
    { "o", Index639 },
    { "pr", Index640 },
    { "gr", Index641 },
    { "op", Index642 },
};

class ZScriptCComponent
    : public ZComponentSingleton<ZScriptCComponent, ZRuntimeComponentBase> {
public:
    ZScriptCComponent() {
        ScriptEngine::InstallScriptMessages(ZScriptC_ZMessages, Uniques);
    }
    virtual ~ZScriptCComponent();
};

template <> template <>
struct ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZScriptCComponent> {
    static ZComponentBase *Create();
    static void Destroy(ZComponentBase *pComponent);
    static void SetInstance(ZComponentBase *pComponent);
};

template <>
ZScriptCComponent *ZComponentSingleton<ZScriptCComponent, ZRuntimeComponentBase>::m_pInstance = 0;

struct _INTERNALSCRIPTFUNCTIONS {
    ScriptState *RunningThread;
};

static unsigned int lScriptLoadedCount = 0;
static const char **g_pZScriptC_Uniques;
static ZMallocSimple g_ScriptAllocator(2048, 4);
static const ZScriptC_ZMessage *g_pZScriptC_Messages = 0;
static _INTERNALSCRIPTFUNCTIONS ISF;
static int s_lScriptsSize;

extern "C" {
int FlushCache(int operation);
}

int32 GetLevelScriptExtraSize(const char *pName);

// 0x00127410: fptoui (28 bytes)
uint32 fptoui(float f) {
    return static_cast<uint32>(f);
}

// 0x0012742c: ConvertTo8Chars (328 bytes)
MYSTR ConvertTo8Chars(const char *in) {
    char c[2] = { 0, 0 };
    MYSTR res = "";
    int lChars = 0;
    bool bSkip = false;
    for (int i = 0; i < strlen(in); i++) {
        c[0] = in[i];
        if (c[0] == '.') {
            bSkip = false;
            lChars = 4;
        }
        if (c[0] == '/' || c[0] == '\\') {
            c[0] = '/';
            bSkip = false;
            lChars = -1;
        }
        if (bSkip) {
            continue;
        }
        lChars++;
        if (c[0] == ':') {
            lChars = 0;
        }
        bSkip = (lChars == 8);
        res += c;
    }
    return res;
}
// 0x00127574: ScriptEngine::NukeAndRestart (12 bytes)
void ScriptEngine::NukeAndRestart() {
    lScriptLoadedCount = 0;
}

struct _SCRIPTFUNCTIONS {
    void (*SetForkStateController)(const STATECONTROLLER *pForkStateController);
    ScriptState *(*GetForkThread)();
    void (*Sleep)(float fTime);
    void (*StopThread)(ScriptState *pSS);
    void (*TerminateThread)(ScriptState *pSS);
    void (*ResumeThread)(ScriptState *pSS);
    bool (*CheckTimeout)();
    void (*SendCommand)(REF rRef, ZMSG msg, void *pData, REF rCaller);
    void (*SendScriptCommand)(REF rRef, ZMSG msg, void *pData, REF rCaller);
    void (*DebugPrint)(const char *szMessage, ...);
    void (*Pack)(void *pData, unsigned int length);
    void (*Unpack)(void *pData, unsigned int length);
    void (*Input)(void *pData, unsigned int length);
    void (*GetZDefine)(const char *pStr, void *pData, unsigned int length);
    void *(*Alloc)(unsigned int lSize);
    void *(*AllocNM)(unsigned int lSize);
    void (*Free)(void *pAddr);
    void (*FreeNM)(void *pAddr);
    void (*RunNoBreak)(ScriptState *pSS);
    REF (*FindScriptStateByRef)(REF rRef, const char *pName);
    const FUNCTIONCONTROLLER *(*GetAlienVirtualTableEntry)(REF rAlien, int lOffset);
    ScriptState *(*GetAlienScriptState)(REF rAlien);
    REF (*GetRootScriptStateRef)();
    void *(*Memcpy)(void *dest, const void *source, unsigned int size);
    void (*Memset)(void *dest, const char lVal, unsigned int size);
    int (*GetPriority)(ScriptState *pSS);
    void (*SetPriority)(ScriptState *pSS, int lPriority);
};

typedef _SCRIPTFUNCTIONS SCRIPTFUNCTIONS;

static SCRIPTFUNCTIONS SF;

static Symbol Symbols[] = {
    { "ScriptImports", 0 },
    { "SF", &SF },
    { "ISF", &ISF },
    { "fptoui", (void *)fptoui },
    { "memset", (void *)memset }
};

static void InitializeScriptFunctions(_SCRIPTFUNCTIONS *_SF);
static void InitializeInternalScriptFunctions(_INTERNALSCRIPTFUNCTIONS *_ISF);
static void InitializeScripts();
template <> ZMallocSimple *znew_placement<ZMallocSimple>(void *pMemory);

enum EMipsRelocType {
    R_MIPS_NONE = 0,
    R_MIPS_16 = 1,
    R_MIPS_32 = 2,
    R_MIPS_REL32 = 3,
    R_MIPS_26 = 4,
    R_MIPS_HI16 = 5,
    R_MIPS_LO16 = 6,
    R_MIPS_GPREL16 = 7,
    R_MIPS_LITERAL = 8,
    R_MIPS_GOT16 = 9,
    R_MIPS_PC16 = 10,
    R_MIPS_CALL16 = 11,
    R_MIPS_GPREL32 = 12
};

#if defined(OPENBLOOD_TARGET_PS2)
// The image begins with four 32-bit fields, followed by code and the relocation trailer.
struct ScriptImageHeader {
    uint32 lScriptTableOffset;
    uint32 lCodeSize;
    uint32 lGPStart;
    uint32 lAlign;
};

typedef char check_scriptimageheader_size[sizeof(ScriptImageHeader) == 16 ? 1 : -1];
typedef char check_relocinfo_size[sizeof(RelocInfo) == 12 ? 1 : -1];

static inline uint32 ReadUnalignedLE32(const uint8 *pData) {
    return (static_cast<uint32>(pData[3]) << 24)
        | ((static_cast<uint32>(pData[1]) << 8) | (static_cast<uint32>(pData[2]) << 16))
        | pData[0];
}

// 0x00127580: ScriptEngine::AttachSceneScripts (1444 bytes)
bool ScriptEngine::AttachSceneScripts(const char *pName) {
    if (lScriptLoadedCount) {
        lScriptLoadedCount++;
        return true;
    }
    Symbols[0].m_pSymbolAddr = static_cast<void *>(ScriptInterfaces);
    MYSTR realname = ConvertTo8Chars(pName);
    uint32 lSize = g_pSysFile->GetSize(realname, false);
    if (!lSize) {
        return false;
    }
    ScriptImageHeader Header;
    if (g_pSysFile->Load(pName, &Header, sizeof(Header), 0, false) != sizeof(Header)) {
        return false;
    }
    const uint32 lAlignmentMask = 0x10000 - 1;
    char *pMemory = new char[Header.lCodeSize + lAlignmentMask];
    // Round up to a 64 KiB boundary and return the prefix as a temporary block.
    g_pScripts = reinterpret_cast<char *>((reinterpret_cast<uintptr>(pMemory) + lAlignmentMask) & ~lAlignmentMask);
    ZSysMem *pSysMem = static_cast<ZSysMem *>(ZComponentSingleton<ISysMem, ZGlobalComponentBase>::m_pInstance);
    pSysMem->Shrink(pMemory, static_cast<uint32>(g_pScripts + Header.lCodeSize - pMemory));
    ZAllocatorNormal *pAllocator = static_cast<ZAllocatorNormal *>(
        static_cast<ZSysMem *>(ZComponentSingleton<ISysMem, ZGlobalComponentBase>::m_pInstance)
            ->GetAllocator(DEFAULT_MEM));
    pAllocator->AddTemporaryBlock(pMemory, static_cast<uint32>(g_pScripts - pMemory));
    if (g_pSysFile->Load(pName, g_pScripts, Header.lCodeSize, sizeof(Header), false) != Header.lCodeSize) {
        return false;
    }
    s_lScriptsSize = Header.lCodeSize;
    uint32 lLoadPos = Header.lCodeSize + sizeof(Header);
    znew_placement<ZMallocSimple>(&g_ScriptAllocator);
    const int lExtraSize = GetLevelScriptExtraSize(pName);
    char *pDataMemory = new char[lExtraSize];
    g_ScriptAllocator.AddBlock(pDataMemory, lExtraSize);
    ScriptsPtr = reinterpret_cast<SCRIPTCREATOR **>(g_pScripts + Header.lScriptTableOffset);
    const uint32 lTrailerSize = lSize - lLoadPos;
    char *pOrgData = new char[lTrailerSize];
    if (!pOrgData) {
        return false;
    }
    if (g_pSysFile->Load(pName, pOrgData, lTrailerSize, lLoadPos, false) != lTrailerSize) {
        return false;
    }
    // The import records reference slots in the offset table at the start of the trailer.
    // Variable-length names can leave the next 32-bit field unaligned.
    const uint8 *pData = reinterpret_cast<const uint8 *>(pOrgData);
    int lSymbolCount = static_cast<int>(ReadUnalignedLE32(pData));
    uint32 *SymbolOffsets = reinterpret_cast<uint32 *>(pOrgData + sizeof(uint32));
    pData = reinterpret_cast<const uint8 *>(SymbolOffsets + lSymbolCount);
    int lImportCount = static_cast<int>(ReadUnalignedLE32(pData));
    pData += sizeof(uint32);
    for (int i = 0; i < lImportCount; i++) {
        uint32 lSymbolIndex = ReadUnalignedLE32(pData);
        pData += sizeof(uint32);
        int lNameLen = static_cast<int>(ReadUnalignedLE32(pData));
        pData += sizeof(uint32);
        const char *pSymbolName = reinterpret_cast<const char *>(pData);
        pData += lNameLen;
        const uint32 lExportCount = sizeof(Symbols) / sizeof(Symbols[0]);
        uint32 lExport = 0;
        for (;;) {
            if (!strcmp(pSymbolName, Symbols[lExport].m_pSymbolName)) {
                break;
            }
            if (++lExport >= lExportCount) {
                return false;
            }
        }
        SymbolOffsets[lSymbolIndex] = reinterpret_cast<uintptr>(Symbols[lExport].m_pSymbolAddr) - reinterpret_cast<uintptr>(g_pScripts);
    }
    uint32 lNrRelocs = ReadUnalignedLE32(pData);
    pData += sizeof(uint32);
    const uint32 lStartAddress = reinterpret_cast<uintptr>(g_pScripts);
    uint16 *pPendingHi16 = 0;
    uint32 lPendingSymbolIndex = 0;
    for (uint32 i = 0; i < lNrRelocs; i++) {
        RelocInfo ri;
        memcpy(&ri, pData, sizeof(ri));
        pData += sizeof(ri);
        const uint32 lOffset = ri.m_lOffset;
        if (lOffset >= Header.lCodeSize) {
            ZDebugBreak();
        }
        uint16 *p16Bit = reinterpret_cast<uint16 *>(g_pScripts + lOffset);
        uint32 lAddr;
        switch (ri.m_lType) {
        case R_MIPS_NONE:
            break;
        case R_MIPS_32:
            *reinterpret_cast<uint32 *>(p16Bit) += lStartAddress + SymbolOffsets[ri.m_lSymbolIndex];
            break;
        case R_MIPS_REL32:
            *reinterpret_cast<uint32 *>(p16Bit) += SymbolOffsets[ri.m_lSymbolIndex] - lOffset;
            break;
        case R_MIPS_26: {
            lAddr = lStartAddress + SymbolOffsets[ri.m_lSymbolIndex];
            // Jump targets use a 26-bit word index below the six-bit opcode.
            const uint32 lTargetMask = 0x03ffffff;
            uint32 lInstruction = *reinterpret_cast<uint32 *>(p16Bit) & ~lTargetMask;
            lInstruction |= (lAddr >> 2) & lTargetMask;
            *reinterpret_cast<uint32 *>(p16Bit) = lInstruction;
            break;
        }
        case R_MIPS_HI16:
            // Save the upper half until the matching LO16 supplies the rest of the address.
            if (pPendingHi16) {
                ZDebugBreak();
            }
            lPendingSymbolIndex = ri.m_lSymbolIndex;
            pPendingHi16 = p16Bit;
            break;
        case R_MIPS_LO16:
            if (!pPendingHi16) {
                ZDebugBreak();
            }
            if (ri.m_lSymbolIndex != lPendingSymbolIndex) {
                ZDebugBreak();
            }
            lAddr = lStartAddress + SymbolOffsets[ri.m_lSymbolIndex];
            lAddr += (*pPendingHi16 << 16) | *p16Bit;
            // The low immediate is sign-extended, so a negative low half needs a carry.
            if (lAddr & 0x8000) {
                lAddr += 0x10000;
            }
            *p16Bit = lAddr;
            *pPendingHi16 = lAddr >> 16;
            pPendingHi16 = 0;
            break;
        case R_MIPS_GPREL16:
        case R_MIPS_LITERAL:
            lAddr = *p16Bit + 0x4000;
            lAddr += lStartAddress + SymbolOffsets[ri.m_lSymbolIndex];
            *p16Bit = lAddr - (Header.lGPStart & 0xffff);
            break;
        case R_MIPS_16:
        case R_MIPS_GOT16:
        case R_MIPS_PC16:
        case R_MIPS_CALL16:
        case R_MIPS_GPREL32:
        default:
            ZDebugBreak();
            break;
        }
    }
    delete[] pOrgData;
    InitializeScriptFunctions(0);
    InitializeInternalScriptFunctions(0);
    FlushCache(0);
    InitializeScripts();
    lScriptLoadedCount++;
    return true;
}
#else
static char *s_pScriptData;

uint32 ScriptRunningObject() {
    return ISF.RunningThread ? ISF.RunningThread->m_rThis : 0;
}

const void *ScriptRunningVariables(uint32 *pSize) {
    if (!ISF.RunningThread || !ISF.RunningThread->m_pCreator) {
        *pSize = 0;
        return 0;
    }
    *pSize = ISF.RunningThread->m_pCreator->m_lScriptVariablesSize;
    return ISF.RunningThread->m_pScriptVariables;
}

const char *ScriptRunningName() {
    if (!ISF.RunningThread || !ISF.RunningThread->m_pCreator) {
        return "-";
    }
    return ISF.RunningThread->m_pCreator->m_pName;
}

bool ScriptEngine::AttachSceneScripts(const char *pName) {
    if (lScriptLoadedCount) {
        lScriptLoadedCount++;
        return true;
    }
    ScriptLevel Level;
    if (!ScriptLevelAttach(pName, &Level)) {
        return false;
    }
    g_pScripts = Level.m_pImage;
    s_lScriptsSize = Level.m_lImageSize;
    znew_placement<ZMallocSimple>(&g_ScriptAllocator);
    const int lExtraSize = GetLevelScriptExtraSize(pName) * 2;
    s_pScriptData = new char[lExtraSize];
    g_ScriptAllocator.AddBlock(s_pScriptData, lExtraSize);
    ScriptsPtr = Level.m_ppCreators;
    InitializeScriptFunctions(0);
    InitializeInternalScriptFunctions(0);
    InitializeScripts();
    lScriptLoadedCount++;
    return true;
}
#endif

// 0x00127b24: ScriptEngine::DetachSceneScripts (76 bytes)
void ScriptEngine::DetachSceneScripts() {
    if (!lScriptLoadedCount) {
        return;
    }
    if (--lScriptLoadedCount) {
        return;
    }
    ScriptsPtr = 0;
#if defined(OPENBLOOD_TARGET_PS2)
    delete g_pScripts;
#else
    delete[] s_pScriptData;
    s_pScriptData = 0;
    ScriptLevelDetach();
#endif
    g_pScripts = 0;
}

// 0x00127b70: ScriptEngine::SetRunningThread (12 bytes)
void ScriptEngine::SetRunningThread(ScriptState *pThread) {
    ISF.RunningThread = pThread;
}

// 0x00127b7c: ScriptEngine::GetScriptBaseAddress (12 bytes)
char *ScriptEngine::GetScriptBaseAddress() {
    return g_pScripts;
}

// 0x00127b88: ScriptEngine::GetScriptSize (12 bytes)
uint32 ScriptEngine::GetScriptSize() {
    return s_lScriptsSize;
}

// 0x00127b94: SF_DebugPrint (40 bytes)
static void SF_DebugPrint(const char *str, ...) {
}

// 0x00127bbc: SF_CheckTimeout (80 bytes)
bool SF_CheckTimeout() {
    int64 lCurrentTime = g_pSysInterface->TimeStampCounter(0, 0);
    if (lCurrentTime - g_lCurrentScriptMaxTime <= SCRIPT_TIME_BUDGET) {
        return false;
    }
    // The EE build needs the elapsed-time calculation on the timeout path.
    lCurrentTime -= g_lCurrentScriptMaxTime;
    return true;
}

// 0x00127c0c: SF_Input (68 bytes)
void SF_Input(void *pData, unsigned int length) {
    memcpy(pData, g_pZScriptCDataBlock, length);
    g_pZScriptCDataBlock += length;
}

// 0x00127c50: SF_Unpack (28 bytes)
void SF_Unpack(void *pData, unsigned int length) {
    memset(pData, 0, length);
}

// 0x00127c6c: SF_Pack (28 bytes)
void SF_Pack(void *pData, unsigned int length) {
    memset(pData, 0, length);
}

// 0x00127c88: SF_GetZDefine (28 bytes)
void SF_GetZDefine(const char *pStr, void *pData, unsigned int length) {
    memset(pData, 0, length);
}

// 0x00127ca4: SF_Memcpy (20 bytes)
static void *SF_Memcpy(void *dest, const void *source, unsigned int size) {
    return memcpy(dest, source, size);
}

// 0x00127cb8: SF_Memset (28 bytes)
static void SF_Memset(void *dest, const char lVal, unsigned int size) {
    memset(dest, lVal, size);
}

// 0x00127cd4: InitializeScriptFunctions (336 bytes)
static void InitializeScriptFunctions(SCRIPTFUNCTIONS *_SF) {
    SF.SetForkStateController = ScriptEngine::SetForkStateController;
    SF.CheckTimeout = SF_CheckTimeout;
    SF.DebugPrint = SF_DebugPrint;
    SF.Sleep = ScriptEngine::Sleep;
    SF.Input = SF_Input;
    SF.Pack = SF_Pack;
    SF.Unpack = SF_Unpack;
    SF.GetZDefine = SF_GetZDefine;
    SF.Alloc = ScriptEngine::Alloc;
    SF.AllocNM = ScriptEngine::AllocNM;
    SF.Free = ScriptEngine::Free;
    SF.FreeNM = ScriptEngine::FreeNM;
    SF.RunNoBreak = ScriptEngine::RunNoBreak;
    SF.GetAlienVirtualTableEntry = ScriptEngine::GetAlienVirtualTableEntry;
    SF.GetAlienScriptState = ScriptEngine::GetAlienScriptState;
    SF.GetRootScriptStateRef = ScriptEngine::GetRootScriptStateRef;
    SF.FindScriptStateByRef = ScriptEngine::FindScriptStateByRef;
    SF.GetForkThread = ScriptEngine::GetForkThread;
    SF.ResumeThread = ScriptEngine::ResumeThread;
    SF.SendCommand = ScriptEngine::SendCommand;
    SF.SendScriptCommand = ScriptEngine::SendScriptCommand;
    SF.StopThread = ScriptEngine::StopThread;
    SF.TerminateThread = ScriptEngine::TerminateThread;
    SF.GetPriority = ScriptEngine::GetPriority;
    SF.SetPriority = ScriptEngine::SetPriority;
    SF.Memcpy = SF_Memcpy;
    SF.Memset = SF_Memset;
}

// 0x00127e24: InitializeInternalScriptFunctions (36 bytes)
static void InitializeInternalScriptFunctions(_INTERNALSCRIPTFUNCTIONS *_ISF) {
    memset(&ISF, 0, sizeof(ISF));
}

// 0x00127e48: InitializeScripts (120 bytes)
static void InitializeScripts() {
    int lIndex = 1;
    if (!ScriptsPtr) {
        return;
    }
    if (!ScriptsPtr[1]) {
        return;
    }
    for (; ScriptsPtr[lIndex]; lIndex++) {
        ScriptsPtr[lIndex]->Initialize();
    }
}

// 0x00127ec0: ScriptEngine::RunNoBreak (76 bytes)
OBM_FN void ScriptEngine::RunNoBreak(ScriptState *pSS) {
    while (pSS->m_pVariables) {
        if (!pSS->m_pVariables->m_pFunctionController) {
            break;
        }
        float (*pEntryPoint)(ScriptState *) = static_cast<float (*)(ScriptState *)>(
            pSS->m_pVariables->m_pFunctionController->m_pEntryPoint);
        pEntryPoint(pSS);
    }
}

// 0x00127f0c: ScriptEngine::Alloc (184 bytes)
void *ScriptEngine::Alloc(unsigned int lSize) {
    if (g_pMessageAllocator) {
        lSize += sizeof(uint32);
        int lOffset = g_pMessageAllocator->Alloc(lSize, true);
        if (lOffset == -1) {
            ZDebugBreak();
            return 0;
        }
        char *pAddr = reinterpret_cast<char *>(g_pMessageAllocator) + lOffset;
        *reinterpret_cast<uint32 *>(pAddr) = lSize;
        memset(pAddr + sizeof(uint32), 0, lSize - sizeof(uint32));
        return pAddr + sizeof(uint32);
    }
    char *Dummy1;
    char *Dummy2;
    void *pAddr = g_ScriptAllocator.Alloc(lSize, Dummy1, Dummy2);
    if (pAddr) {
        memset(pAddr, 0, lSize);
    }
    return pAddr;
}

// 0x00127fc4: ScriptEngine::AllocNM (96 bytes)
void *ScriptEngine::AllocNM(unsigned int lSize) {
    char *pRealStart;
    char *pRealEnd;
    void *pAddr = g_ScriptAllocator.Alloc(lSize, pRealStart, pRealEnd);
    if (pAddr) {
        memset(pAddr, 0, lSize);
    }
    return pAddr;
}

// 0x00128024: ScriptEngine::Free (92 bytes)
void ScriptEngine::Free(void *pAddr) {
    const uintptr lAddr = reinterpret_cast<uintptr>(pAddr);
    const uintptr lAllocator = reinterpret_cast<uintptr>(g_pMessageAllocator);
    if (g_pMessageAllocator && static_cast<uintptr>(lAddr - lAllocator - 1) < 0xfff) {
        const int *pI = static_cast<const int *>(pAddr) - 1;
        const int lSize = *pI;
        g_pMessageAllocator->Free(reinterpret_cast<uintptr>(pI) - lAllocator, lSize);
        return;
    }
    g_ScriptAllocator.Free(static_cast<char *>(pAddr));
}

// 0x00128080: ScriptEngine::FreeNM (32 bytes)
void ScriptEngine::FreeNM(void *pAddr) {
    g_ScriptAllocator.Free(static_cast<char *>(pAddr));
}

// 0x001280a0: ScriptEngine::SetForkStateController (12 bytes)
void ScriptEngine::SetForkStateController(const STATECONTROLLER *pForkStateController) {
    m_SpecialScriptReturnType.m_pForkStateController = pForkStateController;
}

// 0x001280ac: ScriptEngine::GetForkThread (12 bytes)
ScriptState *ScriptEngine::GetForkThread() {
    return m_SpecialScriptReturnType.m_pForkReturnScriptState;
}

// 0x001280b8: ScriptEngine::IsScriptCode (88 bytes)
bool ScriptEngine::IsScriptCode(const void *pPtr) {
    return pPtr >= GetScriptBaseAddress() && pPtr < GetScriptBaseAddress() + GetScriptSize();
}

// 0x00128110: ScriptEngine::GetOffsetInScriptCode (76 bytes)
uint32 ScriptEngine::GetOffsetInScriptCode(const void *pPtr) {
    if (pPtr == g_pForkStateFree) {
        return 0xffffffff;
    }
    if (!pPtr) {
        return 0;
    }
    return static_cast<uint32>(static_cast<const char *>(pPtr) - GetScriptBaseAddress()) | 0x80000000;
}

// 0x0012815c: ScriptEngine::GetAddressInScriptCode (76 bytes)
void *ScriptEngine::GetAddressInScriptCode(REF rRef) {
    if (!rRef) {
        return 0;
    }
    uint32 lOffset = rRef & 0x7fffffff;
    if (lOffset == 0x7fffffff) {
        return g_pForkStateFree;
    }
    REF lBase = reinterpret_cast<REF>(GetScriptBaseAddress());
    return reinterpret_cast<void *>(lOffset + lBase);
}

// 0x001281a8: ScriptEngine::AllocSize (32 bytes)
uint32 ScriptEngine::AllocSize(void *pAddr) {
    return g_ScriptAllocator.AllocSize(static_cast<char *>(pAddr));
}

// 0x001281c8: ScriptEngine::InstallScriptMessages (20 bytes)
void ScriptEngine::InstallScriptMessages(const ZScriptC_ZMessage *pZMessages, const char **pUniques) {
    g_pZScriptC_Messages = pZMessages;
    g_pZScriptC_Uniques = pUniques;
}

// 0x001281dc: ScriptEngine::DestroyScriptMessages (20 bytes)
void ScriptEngine::DestroyScriptMessages() {
    g_pZScriptC_Messages = 0;
    g_pZScriptC_Uniques = 0;
}

// 0x001281f0: ScriptEngine::GetRegisterZMessageID (208 bytes)
ZMSG ScriptEngine::GetRegisterZMessageID(const char *pMessage) {
    if (g_pZScriptC_Messages) {
        const ZScriptC_ZMessage *pCurrent = g_pZScriptC_Messages;
        int lIndex = 0;
        for (;;) {
            char c = pCurrent->m_pKeys[lIndex];
            if (!c) {
                return 0;
            }
            if (c == pMessage[0]) {
                const ZScriptC_Indexes *pIndexes = pCurrent->m_pIndexes + lIndex;
                pMessage++;
                if (pIndexes->m_lUniqueText) {
                    const char *pUnique = g_pZScriptC_Uniques[pIndexes->m_lUniqueText - 1];
                    int b = 0;
                    char d;
                    for (;;) {
                        d = pUnique[b];
                        b++;
                        if (!d) {
                            break;
                        }
                        if (pMessage[0] != d) {
                            return 0;
                        }
                        pMessage++;
                    }
                }
                if (pIndexes->m_lZMsgID && !pMessage[0]) {
                    return pIndexes->m_lZMsgID;
                }
                if (!pIndexes->m_lNextIndex) {
                    break;
                }
                pCurrent = g_pZScriptC_Messages + pIndexes->m_lNextIndex;
                lIndex = 0;
            } else {
                lIndex++;
            }
        }
    }
    return 0;
}

struct ZScriptCComponentProducer_t : ZComponentProducerData {
    ZScriptCComponentProducer_t(const char *name, uint16 group, const char *parameters)
        : ZComponentProducerData(name, group,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZScriptCComponent>::Create,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZScriptCComponent>::Destroy,
              &ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZScriptCComponent>::SetInstance,
              parameters) {
        if (GetType() == DEPENDENT) {
            AddDependency(ZRuntimeComponentBase::ComponentId());
        }
    }
};
static ZScriptCComponentProducer_t ZScriptCComponentProducer("ZScriptCComponent", 0, "");

// 0x0043a54c: znew_placement<ZMallocSimple> (52 bytes)
template <>
ZMallocSimple *znew_placement<ZMallocSimple>(void *p) {
    if (p) {
        new (p) ZMallocSimple(2048, 4);
    }
    return static_cast<ZMallocSimple *>(p);
}

// 0x0043a580: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZScriptCComponent>::Create (100 bytes)
ZComponentBase *ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZScriptCComponent>::Create() {
    ZScriptCComponent *pComponent = static_cast<ZScriptCComponent *>(
        ZComponentDefaultAllocator::Alloc(sizeof(ZScriptCComponent)));
    if (pComponent) {
        new (pComponent) ZScriptCComponent;
    }
    return pComponent;
}

// 0x0043a5e4: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZScriptCComponent>::Destroy (48 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZScriptCComponent>::Destroy(ZComponentBase *p) {
    p->~ZComponentBase();
    ZComponentDefaultAllocator::Free(p);
}

// 0x0043a614: ZComponentDescription<0u, ZComponentDefaultAllocator>::MakeFunctions<ZScriptCComponent>::SetInstance (12 bytes)
void ZComponentDescription<0, ZComponentDefaultAllocator>::MakeFunctions<ZScriptCComponent>::SetInstance(ZComponentBase *p) {
    ZComponentSingleton<ZScriptCComponent, ZRuntimeComponentBase>::m_pInstance =
        static_cast<ZScriptCComponent *>(p);
}

// 0x0043a620: ZScriptCComponent::~ZScriptCComponent (76 bytes)
ZScriptCComponent::~ZScriptCComponent() {
    ScriptEngine::DestroyScriptMessages();
}

// 0x0043a66c: ZScriptCComponent::~ZScriptCComponent (80 bytes)

