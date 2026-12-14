"""The Minecraft Story Mode builds this port supports, by the NSO build ID of `main`.

Code-level fixes (tools/patches_mcsm.py) are keyed by build; only listed builds get them. A build not listed here is
generated anyway, without patches and with a warning.
"""
import sys

BUILDS = {
    # build ID (first 40 hex digits, upper case): (label, patches key)
    'C030115577DE4703E8BDCF85ECCF440F00000000': ('1.0.0', 'v100'),  # Minecraft: Story Mode - The Complete Adventure
}


def select(build_id):
    key = build_id.upper()[:40].ljust(40, '0')
    if key not in BUILDS:
        print(f'main: game build {build_id[:16]} is not in tools/builds.py: generating it without patches',
              file=sys.stderr)
        return key, ('unknown', None)
    return key, BUILDS[key]
