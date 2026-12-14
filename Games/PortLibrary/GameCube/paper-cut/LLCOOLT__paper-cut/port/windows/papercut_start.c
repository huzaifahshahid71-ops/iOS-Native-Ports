/* Paper Cut.exe: what the player starts on Windows. It starts the US build
 * (ttyd-us.exe, beside it) with the same arguments; that one shows the
 * launcher (port/settings/launcher_ui.cpp), which starts the build of the
 * disc's version (ttyd-jp.exe, ttyd-us.exe, ttyd-eu.exe). The builds keep
 * those names: code mods are linked against them.
 *
 * It waits for that start: one that the graphics driver ended while a graphics
 * API started (exit code PORT_EXIT_GPU_START, port/include/port/gpu_start.h) is
 * started again, and passes that API over; when every API has, a plain message
 * says what to do (a player's 2020 Intel driver crashed in Direct3D 12, so
 * nothing ever opened).
 *
 * A launcher that started Paper Cut.exe (RecompLauncher) watches this process alone and reads any status but 0 as
 * a crash (a RecompLauncher player: every quit counted as one). So:
 *  - it waits for every Paper Cut program started under it (a job object; the game's own programs ttyd-us/jp/eu.exe of this folder only, not a
 *    helper or a browser a page opened): a handover (the launcher's Play of another version, a restart, an update, the
 *    other-region start) keeps it running until the program handed to ends, as such a launcher expects; ended from
 *    outside (RecompLauncher's Close game ends this process only), the game sees it ($TTYD_STARTER_PID,
 *    quit_aurora.c) and quits as its window's close does: quick resume's save, and no "closed unexpectedly" at
 *    the next start, which ending the game at once (the job's kill on close) gave;
 *  - a quit on purpose (the window's close, Alt+F4, the Start menu's or the launcher's Quit, Windows ending the
 *    session) sets the event named in $TTYD_QUIT_EVENT first thing (port/include/port/quit.h: portQuitEventSet), so
 *    the status is 0 then, whatever the teardown after it does (a driver's fast fail on the way out, which no
 *    handler in the game sees); a handover clears it again. Else the status is the last one that wasn't 0 (a
 *    crash's, though the crash's message box ended with 0 after it), or 0. */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <wchar.h>

#define PORT_GPU_START_EXIT_ONLY
#include "../include/port/gpu_start.h"

/* Direct3D 12, Vulkan, Direct3D 11: a start each, then the message */
#define GPU_START_TRIES 3

/* programs of this folder waited for at once in one start (the game, the low-address start's own child, handovers;
   an ended one's slot is used again) */
#define TRACKED_MAX 64

static wchar_t sFolder[32768];
static HANDLE sQuitEvent;

/* a process's program is the game of this folder: ttyd-us.exe, ttyd-jp.exe or ttyd-eu.exe (a helper program that
 * lingers after the game must not keep this process, and so a launcher's view of it, alive) */
static BOOL fromThisFolder(HANDLE process) {
    static wchar_t path[32768];
    static const wchar_t* const games[] = {L"ttyd-us.exe", L"ttyd-jp.exe", L"ttyd-eu.exe"};
    DWORD n = (DWORD)(sizeof(path) / sizeof(path[0]));
    const size_t len = wcslen(sFolder);
    size_t i;
    if (!QueryFullProcessImageNameW(process, 0, path, &n)) {
        return FALSE;
    }
    if (n < len || CompareStringOrdinal(path, (int)len, sFolder, (int)len, TRUE) != CSTR_EQUAL) {
        return FALSE;
    }
    for (i = 0; i < sizeof(games) / sizeof(games[0]); i++) {
        const int gl = (int)wcslen(games[i]);
        if ((int)n == (int)len + gl && CompareStringOrdinal(path + len, gl, games[i], gl, TRUE) == CSTR_EQUAL) {
            return TRUE;
        }
    }
    return FALSE;
}

/* this process's standard handles, when it was given any (a pipe or a file: RecompLauncher's setup step, --prepare,
 * reads the game's "progress" and "wrong-input" lines from stdout), handed on to the game it starts; a start from
 * Explorer has none, and nothing changes then. TRUE when there are some (the game then inherits them) */
static BOOL passStdHandles(STARTUPINFOW* si) {
    static const DWORD kinds[] = {STD_INPUT_HANDLE, STD_OUTPUT_HANDLE, STD_ERROR_HANDLE};
    HANDLE got[3];
    BOOL any = FALSE;
    int i;
    for (i = 0; i < 3; i++) {
        got[i] = GetStdHandle(kinds[i]);
        if (got[i] == INVALID_HANDLE_VALUE || got[i] == NULL || GetFileType(got[i]) == FILE_TYPE_UNKNOWN) {
            got[i] = NULL;
            continue;
        }
        SetHandleInformation(got[i], HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
        any = any || i > 0;
    }
    if (!any) {
        return FALSE;
    }
    si->dwFlags |= STARTF_USESTDHANDLES;
    si->hStdInput = got[0];
    si->hStdOutput = got[1];
    si->hStdError = got[2];
    return TRUE;
}

static BOOL quitOnPurpose(void) {
    return sQuitEvent != NULL && WaitForSingleObject(sQuitEvent, 0) == WAIT_OBJECT_0;
}

/* a tracked program ended: its status kept when it isn't 0 */
static void ended(HANDLE* handle, DWORD* failed) {
    DWORD code = 0;
    WaitForSingleObject(*handle, INFINITE);
    if (GetExitCodeProcess(*handle, &code) && code != 0) {
        *failed = code;
    }
    CloseHandle(*handle);
    *handle = NULL;
}

/* the start's program and every program of this folder started under it, waited for to the last; the status as
 * above. *started FALSE when the program couldn't be started at all. */
static DWORD runTracked(const wchar_t* exe, wchar_t* line, BOOL* started) {
    STARTUPINFOW si;
    PROCESS_INFORMATION pi;
    JOBOBJECT_ASSOCIATE_COMPLETION_PORT link;
    HANDLE job, port = NULL;
    HANDLE handles[TRACKED_MAX];
    DWORD pids[TRACKED_MAX];
    DWORD failed = 0;
    BOOL inherit;
    int count, alive, i;
    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    inherit = passStdHandles(&si);
    *started = FALSE;
    if (sQuitEvent != NULL) {
        ResetEvent(sQuitEvent);
    }
    job = CreateJobObjectW(NULL, NULL);
    if (job != NULL) {
        port = CreateIoCompletionPort(INVALID_HANDLE_VALUE, NULL, 0, 1);
        link.CompletionKey = job;
        link.CompletionPort = port;
        if (port == NULL ||
            !SetInformationJobObject(job, JobObjectAssociateCompletionPortInformation, &link, sizeof(link))) {
            CloseHandle(job);
            job = NULL;
        }
    }
    if (!CreateProcessW(exe, line, NULL, NULL, inherit, CREATE_SUSPENDED, NULL, NULL, &si, &pi)) {
        if (job != NULL) {
            CloseHandle(job);
        }
        if (port != NULL) {
            CloseHandle(port);
        }
        return 1;
    }
    *started = TRUE;
    if (job == NULL || !AssignProcessToJobObject(job, pi.hProcess)) {
        /* (not allowed here: the start's program alone, as before). Started again without $TTYD_STARTER_PID: this
           process ends with the start's program then, though a handover's program runs on, which must not quit */
        if (job != NULL) {
            CloseHandle(job);
            job = NULL;
        }
        TerminateProcess(pi.hProcess, 0);
        CloseHandle(pi.hThread);
        CloseHandle(pi.hProcess);
        SetEnvironmentVariableW(L"TTYD_STARTER_PID", NULL);
        if (!CreateProcessW(exe, line, NULL, NULL, inherit, CREATE_SUSPENDED, NULL, NULL, &si, &pi)) {
            *started = FALSE;
            if (port != NULL) {
                CloseHandle(port);
            }
            return 1;
        }
    }
    ResumeThread(pi.hThread);
    CloseHandle(pi.hThread);
    handles[0] = pi.hProcess;
    pids[0] = pi.dwProcessId;
    count = alive = 1;
    /* the job's news, in order: a program started (always before its starter's end, so no handover is missed), a
       program ended; until the last program of this folder has */
    while (job != NULL && alive > 0) {
        DWORD msg = 0, pid;
        ULONG_PTR key = 0;
        LPOVERLAPPED data = NULL;
        if (!GetQueuedCompletionStatus(port, &msg, &key, &data, INFINITE)) {
            break;
        }
        pid = (DWORD)(ULONG_PTR)data;
        if (msg == JOB_OBJECT_MSG_NEW_PROCESS && alive < TRACKED_MAX) {
            HANDLE h = OpenProcess(SYNCHRONIZE | PROCESS_QUERY_LIMITED_INFORMATION, FALSE, pid);
            if (h != NULL && fromThisFolder(h)) {
                /* an ended program's slot taken again (a long session's handovers: never more than TRACKED_MAX
                   running at once, however many came and went) */
                int slot = count;
                for (i = 0; i < count; i++) {
                    if (handles[i] == NULL) {
                        slot = i;
                        break;
                    }
                }
                handles[slot] = h;
                pids[slot] = pid;
                if (slot == count) {
                    count++;
                }
                alive++;
            } else if (h != NULL) {
                CloseHandle(h);
            }
        } else if (msg == JOB_OBJECT_MSG_EXIT_PROCESS || msg == JOB_OBJECT_MSG_ABNORMAL_EXIT_PROCESS) {
            for (i = 0; i < count; i++) {
                if (pids[i] == pid && handles[i] != NULL) {
                    ended(&handles[i], &failed);
                    alive--;
                    break;
                }
            }
        } else if (msg == JOB_OBJECT_MSG_ACTIVE_PROCESS_ZERO) {
            break;
        }
    }
    for (i = 0; i < count; i++) {
        if (handles[i] != NULL) {
            ended(&handles[i], &failed); /* (no job, or its news stopped: waited for as before) */
        }
    }
    if (job != NULL) {
        CloseHandle(job);
    }
    if (port != NULL) {
        CloseHandle(port);
    }
    return quitOnPurpose() ? 0 : failed;
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previous, PWSTR args, int show) {
    static wchar_t exe[32768], line[32768];
    wchar_t* slash;
    wchar_t name[64];
    DWORD code = 0;
    BOOL started;
    int tries;
    DWORD n = GetModuleFileNameW(NULL, exe, (DWORD)(sizeof(exe) / sizeof(exe[0])));
    (void)instance, (void)previous, (void)show;
    if (n == 0 || n >= sizeof(exe) / sizeof(exe[0])) {
        return 1;
    }
    slash = wcsrchr(exe, L'\\');
    if (slash == NULL) {
        return 1;
    }
    slash[1] = L'\0';
    if (wcslen(exe) + 16 >= sizeof(exe) / sizeof(exe[0])) {
        return 1;
    }
    wcscpy(sFolder, exe);
    wcscat(exe, L"ttyd-us.exe");
    /* the clean quit's event, by name for every program started under this one (port/include/port/quit.h) */
    swprintf(name, sizeof(name) / sizeof(name[0]), L"Local\\PaperCutQuit-%lu", (unsigned long)GetCurrentProcessId());
    sQuitEvent = CreateEventW(NULL, TRUE, FALSE, name);
    if (sQuitEvent != NULL) {
        SetEnvironmentVariableW(L"TTYD_QUIT_EVENT", name);
    }
    /* this process, for the game to quit with should it be ended from outside (quit_aurora.c) */
    swprintf(name, sizeof(name) / sizeof(name[0]), L"%lu", (unsigned long)GetCurrentProcessId());
    SetEnvironmentVariableW(L"TTYD_STARTER_PID", name);
    /* (the game knows this starts it again after a crash while an API starts: no message box for those but the
       last, below; port/include/port/boot_fail.h) */
    SetEnvironmentVariableW(L"TTYD_START_TRIES", L"1");
    for (tries = 0; tries < GPU_START_TRIES; tries++) {
        swprintf(line, sizeof(line) / sizeof(line[0]), L"\"%ls\" %ls", exe, args != NULL ? args : L"");
        code = runTracked(exe, line, &started);
        if (!started) {
            MessageBoxW(NULL,
                        L"Paper Cut could not start ttyd-us.exe. It should be in the same folder as Paper Cut.exe.",
                        L"Paper Cut", MB_OK | MB_ICONERROR);
            return (int)PORT_EXIT_GAME_MISSING; /* (its own status for a launcher's exit_codes: recomplauncher.json) */
        }
        if (code != PORT_EXIT_GPU_START) {
            return (int)code;
        }
    }
    /* every API ended it: the game's own message box (port/include/port/boot_fail.h: translated, Try Safe graphics,
       the log folder, where to get help), shown by it with no window or GPU */
    SetEnvironmentVariableW(L"TTYD_START_TRIES", NULL);
    swprintf(line, sizeof(line) / sizeof(line[0]), L"\"%ls\" --boot-fail gpu-all", exe);
    /* waited for as a start is (runTracked): the box's own status once closed (PORT_EXIT_BOOT_FAIL), or, when its Try
       Safe graphics starts the game again, that game's, as for any handover */
    code = runTracked(exe, line, &started);
    if (started) {
        return (int)code;
    }
    MessageBoxW(NULL,
                L"Paper Cut could not start its graphics: the graphics driver stopped it each time (with Direct3D 12, "
                L"Vulkan and Direct3D 11).\n\n"
                L"Update your graphics driver from the maker of your graphics card or PC (Intel, AMD, NVIDIA), then "
                L"start Paper Cut again. If it still closes, please report it with last_crash.txt from the ttyd "
                L"folder in %APPDATA%.",
                L"Paper Cut", MB_OK | MB_ICONERROR);
    return PORT_EXIT_BOOT_FAIL;
}
