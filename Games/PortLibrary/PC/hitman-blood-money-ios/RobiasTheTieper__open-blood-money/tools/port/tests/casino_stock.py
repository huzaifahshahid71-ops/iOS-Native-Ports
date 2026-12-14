"""Exercise the stock M10 objectives and escape action in the live port under LLDB."""
import argparse
import os
import subprocess
import sys
from pathlib import Path
from tempfile import NamedTemporaryFile, TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import disc
from native_scripts import DEFAULT_INPUT, PORT


def scenario():
    commands = ['settings set auto-confirm true',
                "breakpoint set -n 'ZHM3LevelControlM10::FrameUpdate()' -i 240", 'run']
    checks = []

    def evaluate(code):
        commands.append('expression -- ' + code)

    def check(label, condition):
        evaluate(f'if ({condition}) (void)puts("PASS {label}");'
                 f' else {{ (void)puts("FAIL {label}"); (void)exit(1); }}')
        checks.append(label)

    def advance(frames):
        commands.extend([f'breakpoint modify 1 -i {frames - 1}', 'continue'])

    evaluate('auto $lc = this')
    evaluate('REF $hitman = (REF)Silevelcontrol__Gethitman()')
    evaluate('auto $player = (ZPlayer*)ZGEOM::RefToPtr($hitman)')
    evaluate('ZGEOM *$box = nullptr; unsigned $matches = 0')
    # Other hotel triggers also report entering and leaving to the same controller.
    evaluate('for (unsigned i = 1; i <= ZGeomBuffer::m_Instance->m_MaxNumberOfBaseGeoms; ++i) {'
             ' auto *g = ZGEOM::RefToPtr(i);'
             ' if (!g || !g->m_pBaseGeom->m_Name || !(char*)stristr(g->m_pBaseGeom->m_Name, "exit")) continue;'
             ' auto *e = (CCheckInside*)g->FindEvent("CheckInside");'
             ' if (e && e->m_TargetObj == $lc->m_pBaseGeom->GetRef() && e->GetTrackObj() == $player)'
             ' { $box = g; ++$matches; } }')
    check('unique player exit trigger', '$matches == 1')
    evaluate('auto $zone = (CCheckInside*)$box->FindEvent("CheckInside")')
    evaluate('float $mat[9]; float $outside[3]; $player->GetCenterMatPos($mat, $outside)')
    evaluate('float $inside[3]; $box->GetCen($inside); $box->GetRootPoint($inside)')
    check('three open target objectives', '!$lc->IsObjectiveCompleted(1) && !$lc->IsObjectiveCompleted(2)'
          ' && !$lc->IsObjectiveCompleted(3)')
    evaluate('(void)Zhm3Actor__Die($lc->m_arTargets[2])')
    advance(90)
    check('only objective three complete', '!$lc->IsObjectiveCompleted(1) && !$lc->IsObjectiveCompleted(2)'
          ' && $lc->IsObjectiveCompleted(3)')
    evaluate('(void)Zhm3Actor__Die($lc->m_arTargets[0])')
    advance(90)
    evaluate('$player->MoveCenterToMatPos($mat, $inside)')
    advance(12)
    check('inside with one target alive and no Escape action', '$zone->m_bIsInside && $lc->IsObjectiveCompleted(1)'
          ' && !$lc->IsObjectiveCompleted(2) && $lc->IsObjectiveCompleted(3) && !$lc->m_pExitAction')
    evaluate('(void)Zhm3Actor__Die($lc->m_arTargets[1])')
    advance(90)
    evaluate('bool $visible = false')
    evaluate('if ($lc->m_pExitAction) $lc->m_pExitAction->GetVisible($visible)')
    check('last target enables Escape inside', '$lc->IsObjectiveCompleted(2) && $visible')
    evaluate('$player->MoveCenterToMatPos($mat, $outside)')
    advance(12)
    evaluate('$lc->m_pExitAction->GetVisible($visible)')
    check('leaving hides Escape', '!$zone->m_bIsInside && !$visible')
    evaluate('$player->MoveCenterToMatPos($mat, $inside)')
    advance(12)
    evaluate('$lc->m_pExitAction->GetVisible($visible)')
    check('re-entering offers Escape without diamonds', '$zone->m_bIsInside && $visible'
          ' && !$lc->IsObjectiveCompleted(5) && $lc->m_pExitAction->InRange($player)')
    evaluate('$lc->m_pExitAction->Run($hitman)')
    commands.extend(['breakpoint disable 1', "breakpoint set -n 'ZLevelLinking::SetLastCompletedLevelStats(sStatStruct const&)'",
                     'continue', 'bt 4', 'process kill'])
    return commands, checks


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--iso', type=Path, default=disc.default_iso())
    parser.add_argument('--port', type=Path, default=PORT)
    args = parser.parse_args()
    commands, checks = scenario()
    directory = disc.ROOT / 'build/scripts/casino-baseline'
    directory.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(dir=directory) as tmp:
        scratch = Path(tmp)
        script = scratch / 'stock.lldb'
        script.write_text('\n'.join(commands) + '\n')
        inputs = scratch / 'input.txt'
        inputs.write_text(DEFAULT_INPUT)
        env = dict(os.environ, OPENBLOOD_INPUT_SCRIPT=str(inputs),
                   OPENBLOOD_DEBUG_UI='0', OPENBLOOD_DETERMINISTIC='1', OPENBLOOD_FRAMES='1400')
        with NamedTemporaryFile(mode='w', prefix='stock-', suffix='.log', dir=directory, delete=False) as output:
            log = Path(output.name)
            run = subprocess.run(['lldb', '--no-lldbinit', '--batch', '-s', str(script), '--', str(args.port),
                                  str(args.iso), 'DefaultScene=M10/M10_Main'], env=env,
                                 stdout=output, stderr=subprocess.STDOUT, timeout=300)
    passed = []
    reached_results = False
    with log.open(errors='replace') as trace:
        for line in trace:
            if line.startswith('PASS '):
                passed.append(line[5:].strip())
            if 'frame #' in line and 'ZLevelLinking::SetLastCompletedLevelStats(' in line:
                reached_results = True
    if passed != checks:
        sys.exit(f'Expected {checks}, observed {passed}. See {log}')
    if run.returncode or not reached_results:
        sys.exit(f'The run did not finish at the mission results handoff. See {log}')
    print(f'M10 stock: {len(checks)} checks passed and Escape reached the mission results handoff. See {log}')


if __name__ == '__main__':
    main()
