"""Typed storage for script save descriptors whose uses establish their layout."""
from collections import defaultdict
from dataclasses import dataclass
from itertools import pairwise
import math
import re
import struct


@dataclass(frozen=True)
class SavedObject:
    address: int
    name: str
    kind: str
    size: int
    count: int = 0
    byte_view: bool = False
    # The level module's data name for a saved scalar that has no name of its own
    # (module_scalars). The module data stays declared as bytes under that name,
    # which m2c's form and the typed rules address; the typed scalar at the same
    # address is the other form a function can take.
    module_bytes: str = ''
    # The module data is the decompiler's saved byte, declared as one u8 (which
    # typed rules use by that name) rather than as an array.
    byte_scalar: bool = False

    def declaration(self):
        suffix = f'[{self.count}]' if self.count else ''
        if self.module_bytes:
            suffix += f'; extern u8 {self.module_bytes}' + ('' if self.byte_scalar else '[]')
        return f'{self.kind} {self.name}{suffix};'

    def metadata_pointer(self):
        if self.module_bytes:
            return ('&' if self.byte_scalar else '') + self.module_bytes
        return self.name if self.count else '&' + self.name


CAMERA_FIELDS = (
    (17, -8, 'eEventCameraPosition', 'Position', {0x23}),
    (14, -4, 'eEventCameraType', 'Type', {0x23, 0x2B}),
    (21, 0, 'f32', 'Duration', {0x31}),
    (16, 4, 's32', 'BoneAnimation', {0x23}),
    (15, 8, 's32', 'Priority', {0x2B}),
    (20, 12, 'REF', 'Owner', {0x2B}),
    (19, 16, 'REF', 'LookAt', {0x23}),
    (18, 20, 'REF', 'Subject', {0x23}),
)
CAMERA_IMPORTS = {
    'Silevelcontrol__Starteventcamera',
    'Silevelcontrol__Starteventcameralookatgeom',
    'Silevelcontrol__Starteventcamerawithcameraboneanim',
    'Silevelcontrol__Endeventcamera',
}
SAVED_DIFFICULTY_LEVEL = 'Alllevels_Perceptionconverter_savedDifficultyLevel'
SAVED_HITMAN = 'Alllevels_Perceptionconverter_savedHitman'


def empty_saved_object(module, creator, index, size):
    item = creator['saved_statics'][index]
    if item['type'] != 'raw' or item['size'] != size:
        return False
    start = item['address']
    end = start + size
    if not 0 <= start < end <= len(module.image) or any(module.image[start:end]):
        return False
    descriptor = module.word(creator['address'] + 32) + index * 8 + 4
    return ({site for site, target in module.pointers.items() if start <= target < end} == {descriptor} and
            module.pointers[descriptor] == start and
            all(site not in module.pointers for site in range(start - 3, end)))


def difficulty_level_object(explorer, creator, enter):
    """Identify the saved difficulty word from the store of Getdifficulty's result."""
    module = explorer.module
    index = 6
    if (not enter or len(creator['saved_statics']) != 12 or
            not empty_saved_object(module, creator, index, 4)):
        return None
    address = creator['saved_statics'][index]['address']
    getter = 'Silevelcontrol__Getdifficulty'
    calls = [site for site, targets in enter['call_sites'].items() if getter in targets]
    if len(calls) != 1 or address % 4:
        return None
    store = calls[0] + 0x10
    if (store >= enter['end'] or module.addresses.get(store) != address or
            module.word(store) >> 26 != 0x2B or (module.word(store) >> 16) & 31 != 2):
        return None
    return SavedObject(address, SAVED_DIFFICULTY_LEVEL, 'u32', 4)


def perception_hitman_reference(module, creator, enter, saved_words):
    """Identify the second saved copy of the Perceptionconverter's Hitman reference."""
    if not enter:
        return None
    calls = [site for site, targets in enter['call_sites'].items() if targets == ['Silevelcontrol__Gethitman']]
    if len(calls) != 1:
        return None
    call, = calls
    stores = (call + 0x14, call + 0x20)
    if stores[-1] >= enter['end'] or module.word(call + 4):
        return None
    addresses = []
    # The two stores share the getter result, with only address setup and an
    # unrelated load between the call and the last store.
    for site in range(call + 8, stores[-1] + 4, 4):
        word = module.word(site)
        opcode, register = word >> 26, (word >> 16) & 31
        if site not in stores:
            if opcode not in (0x09, 0x0F, 0x23) or register == 2:
                return None
            continue
        address = module.addresses.get(site)
        owner, accesses = saved_words.get(address, (None, ()))
        if (opcode != 0x2B or register != 2 or owner != creator or
                [access for access in accesses if module.word(access) >> 26 == 0x2B] != [site]):
            return None
        addresses.append(address)
    if addresses[1] - addresses[0] != 0x100:
        return None
    return SavedObject(addresses[1], SAVED_HITMAN, 'REF', 4)


# These are the saved values initialized by Alllevels_Basefunc_Initialize.
# The damage values agree with EDamageType in hitman3/characters/damagetype.h.
BASEFUNC_SCALARS = (
    (3, 'u8', 'CoverListLookupPending', {0x24, 0x28}, 1),
    (4, 'u32', 'DamageUnarmed', {0x23, 0x2B}, 2),
    (5, 'u32', 'DamageStrangulate', {0x23, 0x2B}, 4),
    (6, 'u32', 'DamageCutThroat', {0x23, 0x2B}, 6),
    (7, 'u32', 'DamageExplosive', {0x23, 0x2B}, 7),
    (8, 'u32', 'DamageCloseCombat', {0x23, 0x2B}, 8),
    (9, 'u32', 'DamageStrangleInElevator', {0x23, 0x2B}, 16),
    (10, 'u32', 'DamagePoison', {0x23, 0x2B}, 13),
    (11, 'u32', 'DamageAnesthetic', {0x23, 0x24, 0x2B}, 14),
    (12, 'u32', 'DamageAphrodisiac', {0x2B}, 17),
    (13, 'f32', 'LastNearDeathTime', {0x2B, 0x31, 0x39}, 0),
)

# These slots follow the animation handles, whose count can vary by module.
HUMAN_SCALARS = (
    (-12, 'u8', 'BurstShotLimit', {0x24, 0x28}, None),
    (-11, 'f32', 'LastRelaxedIdleTime', {0x2B, 0x31, 0x39}, 0),
    (-10, 'u8', 'BackupRequested', {0x24, 0x28}, 0),
    (-9, 'f32', 'LastBackupResponseTime', {0x2B, 0x31, 0x39}, 0),
    (-5, 'f32', 'NextRadioChatterTime', {0x2B, 0x31, 0x39}, 0),
)

GUARD_SCALARS = (
    (0, 'REF', 'BodyToBag', {0x23, 0x2B}, 0),
    (1, 'REF', 'TrespassResponder', {0x23, 0x2B}, 0),
    (2, 'f32', 'LastTrespassCheckTime', {0x2B, 0x31, 0x39}, 0),
    (3, 's32', 'StorageApproachCount', {0x23, 0x2B}, 0),
    (4, 'u8', 'ReverseStorageDirection', {0x24, 0x28}, 0),
)


def integer_initializer_stores(module, function):
    """Read stores of immediate values in a straight-line script initializer."""
    values = {0: 0}
    stores = {}
    for site in range(function['entry'], function['end'], 4):
        word = module.word(site)
        opcode, source, register = word >> 26, word >> 21 & 31, word >> 16 & 31
        if opcode in (0x09, 0x0D) and source == 0 and register:
            values[register] = word & 0xffff
        elif opcode == 0x0F and register:
            values.pop(register, None)  # A relocated address is not a value.
        elif opcode in (0x28, 0x29, 0x2B):
            address = module.addresses.get(site)
            if address is not None:
                if address in stores:
                    return None
                stores[address] = values.get(register)
        elif word not in (0, 0x03e00008):  # nop or jr $ra
            return None
    return stores


def shared_actor_scalars(explorer, creator):
    """Use the save descriptors and original access widths to identify shared storage."""
    owner = creator['name']
    module = explorer.module
    statics = creator['saved_statics']
    if owner == 'Alllevels_Basefunc' and len(statics) == 22:
        slots = BASEFUNC_SCALARS
    elif owner == 'Alllevels_Human' and len(statics) >= 16:
        slots = HUMAN_SCALARS
    elif owner == 'Alllevels_Guard' and len(statics) == 5:
        slots = GUARD_SCALARS
    else:
        return []
    initializer = explorer.functions.get(creator['callbacks'].get('Initialize'))
    initializers = integer_initializer_stores(module, initializer) if initializer else None
    if initializers is None:
        return []
    addresses = {statics[index]['address'] for index, _, _, _, _ in slots}
    accesses = {address: set() for address in addresses}
    for site, address in module.addresses.items():
        if address in addresses and explorer.is_code(site):
            accesses[address].add(module.word(site) >> 26)

    objects = []
    for index, kind, name, opcodes, initial_value in slots:
        index %= len(statics)
        address = statics[index]['address']
        size = 1 if kind == 'u8' else 4
        if (address % size or accesses[address] != opcodes or initializers.get(address) != initial_value or
                (initial_value is None and address in initializers) or
                not empty_saved_object(module, creator, index, size)):
            continue
        byte_view = kind not in ('s32', 'u32', 'REF') or 0x24 in opcodes
        objects.append(SavedObject(address, f'{owner}_saved{name}', kind, size, byte_view=byte_view))
    return objects


def camera_objects(explorer, creator, run):
    """Identify the independent values consumed by the forked event-camera state."""
    module = explorer.module
    statics = creator['saved_statics']
    if len(statics) <= max(field[0] for field in CAMERA_FIELDS) or not run:
        return []
    calls = {name for names in run['call_sites'].values() for name in names}
    if not CAMERA_IMPORTS <= calls:
        return []
    duration = statics[21]['address']
    if duration % 4:
        return []
    operands = {}
    for site in range(run['entry'], run['end'], 4):
        address = module.addresses.get(site)
        if address is not None:
            operands.setdefault(address, set()).add(module.word(site) >> 26)
    if not all(statics[index]['address'] == duration + offset and operands.get(duration + offset) == opcodes
               and empty_saved_object(module, creator, index, 4)
               for index, offset, _, _, opcodes in CAMERA_FIELDS):
        return []
    return [SavedObject(duration + offset, f'Alllevels_Basefunc_savedEventCamera{name}', kind, 4,
                        byte_view=kind == 'f32')
            for _, offset, kind, name, _ in CAMERA_FIELDS]


TOURIST_FIELDS = (
    ('REF', 'Scripts', 240, 60),
    ('s8', 'AlternateSpotOwners', 63, 63),
    ('s8', 'AlternateSpotsExhausted', 3, 3),
    ('s8', 'PrimarySpotOwners', 33, 33),
    ('s8', 'PrimarySpotsExhausted', 3, 3),
    ('u8', 'GroupCount', 1, 0),
    ('u8', 'TouristCount', 1, 0),
    ('u8', 'AlternateSpotCount', 1, 0),
    ('u8', 'PrimarySpotCount', 1, 0),
    ('u8', 'HasActiveTourist', 1, 0),
    ('u8', 'ActiveTouristIndex', 1, 0),
    ('s8', 'SpotSelectionOrder', 63, 63),
)
TOURIST_PREFIX = 'M06_M06_Socializingtourist'
HAPPY_RAT_PREFIX = 'Hideout_Hideout_Happyrat'

# Descriptor slots identified by the typed registration, perception and radio callbacks.
MODULE_RECORDS = {
    ('M05', 'M05_M05_Guard'): ((0, 'REF', 'RegisteredActors', 80, 20),),
    ('M08', 'M08_Socializingtourist'): (
        (0, 'REF', 'TouristScripts', 200, 50),
        (1, 's32', 'SpotOwners', 200, 50),
    ),
    ('M09', 'M09_M09_Civilian'): ((9, 'ScriptPerception', 'HitmanPerception', 40, 0),),
    ('M09', 'M09_M09_Guard'): ((8, 'ScriptPerception', 'HitmanPerception', 40, 0),),
    ('M13', 'M13_Secretservice'): ((1, 's32', 'RadioChecksEnabled', 40, 10),),
}


def module_record_objects(module, creator):
    """Define known save records while retaining their module-symbol references."""
    owner = creator['name']
    statics = creator['saved_statics']
    records = []
    for index, kind, name, size, count in MODULE_RECORDS.get((module.name, owner), ()):
        if index >= len(statics) or not empty_saved_object(module, creator, index, size):
            continue
        address = statics[index]['address']
        if address % 4:
            continue
        records.append(SavedObject(address, f'{owner}_saved{name}', kind, size, count,
                                   module_bytes=f'D_{address:x}'))
    return records


def happy_rat_objects(explorer, creator):
    """Identify the saved timer and counter used by the Hideout rat callback."""
    statics = creator['saved_statics']
    initializer = explorer.functions.get(creator['callbacks'].get('Initialize'))
    fields = (
        ('u8', 'TimerStarted', 1, {0x24, 0x28}),
        ('f32', 'StartTime', 4, {0x2B, 0x31, 0x39}),
        ('s32', 'RatsCounted', 4, {0x23, 0x2B}),
    )
    if len(statics) != len(fields) or not initializer:
        return []
    module = explorer.module
    initializers = integer_initializer_stores(module, initializer)
    if initializers != {item['address']: 0 for item in statics}:
        return []
    objects = []
    for index, (kind, name, size, opcodes) in enumerate(fields):
        address = statics[index]['address']
        accesses = {module.word(site) >> 26 for site, target in module.addresses.items()
                    if target == address and explorer.is_code(site)}
        if address % size or accesses != opcodes or not empty_saved_object(module, creator, index, size):
            return []
        objects.append(SavedObject(address, f'{HAPPY_RAT_PREFIX}_saved{name}', kind, size,
                                   byte_view=kind != 's32'))
    return objects


def tourist_objects(explorer, creator, initializer):
    """The tourist list initializer fills the registered scripts and spot-owner tables."""
    module = explorer.module
    statics = creator['saved_statics']
    if module.name != 'M06' or len(statics) != len(TOURIST_FIELDS) + 2 or not initializer:
        return []
    calls = {name for names in initializer['call_sites'].values() for name in names}
    if not {'SF.FindScriptStateByRef', 'SF.GetAlienScriptState', 'Zlist__Getref'} <= calls:
        return []
    addresses = {module.addresses.get(site) for site in range(initializer['entry'], initializer['end'], 4)}
    # These are the tables and counts the list initializer itself populates.
    if statics[0]['address'] % 4 or not all(item['address'] in addresses for item in statics[:9]):
        return []
    if not all(empty_saved_object(module, creator, index, size)
               for index, (_, _, size, _) in enumerate(TOURIST_FIELDS)):
        return []
    return [SavedObject(item['address'], f'{TOURIST_PREFIX}_saved{name}', kind, size, count, byte_view=True)
            for item, (kind, name, size, count) in zip(statics, TOURIST_FIELDS)]


LB, LH, LBU, LHU, SB, SH, SW, LWC1, SWC1 = 0x20, 0x21, 0x24, 0x25, 0x28, 0x29, 0x2B, 0x31, 0x39
SCALAR_LOADS = {LB: (1, 's8'), LBU: (1, 'u8'), LH: (2, 's16'), LHU: (2, 'u16'), LWC1: (4, 'f32')}
SCALAR_STORES = {SB: 1, SH: 2, SWC1: 4}


def access_kind(word, size):
    """The scalar type one load or store gives a location of `size` bytes: None for
    a store, which has no signedness, and False for any other access."""
    opcode = word >> 26
    if opcode in SCALAR_LOADS and SCALAR_LOADS[opcode][0] == size:
        return SCALAR_LOADS[opcode][1]
    if opcode == SWC1 and size == 4:
        return 'f32'
    if SCALAR_STORES.get(opcode) == size:
        return None
    if opcode == SW and size == 4 and not (word >> 16) & 31:
        return None  # A float set to zero is stored from $zero.
    return False


# The scalar types the code establishes. An unsigned half word is how the code
# reads an animation handle as well as a number, and typed rules address those
# through the module's bytes ((anim *)D_7110); an unsigned byte read and stored
# a byte at a time is already the decompiler's saved byte. Both stay as they are.
TYPED_SCALARS = {'f32', 's8', 's16'}


def sign_extended(module, site, reach=8):
    """Whether the byte an lbu at `site` loads is sign-extended (sll 24, sra 24)
    before its register is written with anything else. ee-gcc extends only a
    signed char, so this is the code's evidence that the byte is an s8; an
    increment of the loaded value in place (addiu r, r, n) keeps it the byte."""
    registers = {(module.word(site) >> 16) & 31}
    for offset in range(4, 4 * reach + 4, 4):
        word = module.word(site + offset)
        opcode, rs, rt, rd = word >> 26, (word >> 21) & 31, (word >> 16) & 31, (word >> 11) & 31
        shift, function = (word >> 6) & 31, word & 63
        if opcode == 0 and function == 0 and shift == 24 and rt in registers:  # sll d, r, 24
            following = module.word(site + offset + 4)
            return (following >> 26 == 0 and following & 63 == 3 and (following >> 6) & 31 == 24 and
                    (following >> 16) & 31 == rd)  # sra d', d, 24
        if opcode == 0x09 and rs in registers and rt == rs:
            continue
        if 1 <= opcode <= 7 or opcode == 0 and function in (8, 9):
            return False  # A branch or a jump ends the block.
        written = rd if opcode == 0 else rt if 0x08 <= opcode <= 0x0F or 0x20 <= opcode <= 0x27 else None
        registers.discard(written)
        if not registers:
            return False
    return False


# Names for module scalars whose meaning a recovered callback establishes, by
# (script, descriptor index). M11's sharks share one count of the prey they have
# eaten, which state 3 increments and grows each shark by (zero when initialized).
SCALAR_NAMES = {
    ('M11_M11_Shark', 0): 'FedCount',
    # The M09 hangar guards' shared gun talk: how many lines have been spoken
    # (a signed byte) and when the last one started.
    ('M09_M09_Guardhangar', 1): 'GunTalkCount',
    ('M09_M09_Guardhangar', 2): 'LastGunTalkTime',
}

# Names for the saved statics that keep their raw storage (a word, byte, half
# word or array no typed rule describes), by (script, descriptor index), from
# what the code stores in them and how it reads them. saved_storage_names gives
# every other one <script>_savedStatic<index>. Shared scripts' slots sit at a
# different offset in each level, so a name by descriptor is the same in all 14.
SAVED_NAMES = {
    # The actor that claimed a shared job: set in a state's enter when free,
    # cleared in its destroy when it is still the holder.
    ('Alllevels_Civilian', 0): 'PuzzlingSourceWalker',  # WalkToPuzzlingSourceState
    ('Alllevels_Civilian', 1): 'TrespassWarner',  # WarnAboutTrespassing
    ('Alllevels_Civilian', 2): 'LockpickingWarner',  # Civilian and Guard WarnAboutLockpickingState
    ('Alllevels_Human', 102): 'ElevatorAlertSender',  # broadcasts HMONELEVATORTOP in the elevator
    ('Alllevels_Human', 103): 'LeftFlankerCount',  # FlankTargetState, eDirection_LEFT
    ('Alllevels_Human', 104): 'RightFlankerCount',
    ('Alllevels_Human', 106): 'WeaponPickupActor',  # HandleWeaponPickup
    ('Alllevels_Human', 107): 'ItemRetriever',  # RetrieveItem
    ('Alllevels_Human', 108): 'BodyReported',  # set by InvestigateBody's report
    ('Alllevels_Human', 109): 'MissingClothesSuit',  # suit of the last BodyMissingClothes warning
    # Never set: gates a call that passes the settings to an empty function
    # (0x5e90 in HIDEOUT), a compiled-out debug print.
    ('Alllevels_Perceptionconverter', 1): 'DebugOutput',
    # Gethitman's result, stored with savedHitman and read by Zactor__Isdead
    # and Zgeom__Getcurrentroom.
    ('Alllevels_Perceptionconverter', 5): 'HitmanActor',
    ('Alllevels_Perceptionconverter', 8): 'DifficultyRead',
    ('Alllevels_Perceptionconverter', 9): 'Notoriety',  # Silevelcontrol__Getnotoriety
    ('Alllevels_Useable_Useable_Lookaround', 0): 'Anim_UpperBody_HeadLook',
    ('M00_M00_Gangstabase', 0): 'UrinationSpeechPlayed',  # set by Pissinggangster, cleared by Playinggangster
    ('M00_M00_Playinggangster', 0): 'HitmanNotYetSeen',
    ('M00_M00_Playinggangster', 1): 'ImpatienceLineIndex',
    ('M00_M00_Testergangster_01', 0): 'DrugTestingLineIndex',
    ('M02_M02_Waitergreeting', 0): 'HitmanGreeted',
    ('M03_M03_Bodyguardclosetosecretary', 0): 'SecretaryDead',  # MSG_evm03_secretarydead
    ('M03_M03_Bodyguardclosetosecretary', 1): 'TrespassWarningCount',
    ('M03_M03_Operastaff', 1): 'ChatterActive',
    ('M03_M03_Operatourist', 2): 'FarthestPointFromHitman',
    ('M03_M03_Screamingciviliangirl', 0): 'Girls',
    ('M03_M03_Screamingciviliangirl', 2): 'RunGirlsPending',  # cleared by the first to send evm03_rungirls
    ('M05_M05_Guard', 1): 'GuardRunningToDog',
    ('M05_M05_Guard', 2): 'Anim_Crouch_Ambient',
    ('M05_M05_Guard', 3): 'Anim__Special_Wave',
    ('M06_M06_Armedwalkie', 0): 'WalkieChannelBusy',
    ('M06_M06_Armedwalkie', 1): 'WalkieSpeaker',
    ('M06_M06_Armedwalkie', 2): 'GuardSuit',
    ('M06_M06_Armedwalkie', 3): 'GuardWeapon',
    ('M06_M06_Costumeguard', 0): 'GuardSuit',
    ('M06_M06_Costumeguard', 1): 'GuardWeapon',
    ('M08_M08_Pokerplayer', 0): 'ChatLineIndex',
    ('M08_Socializingtourist', 2): 'RegisteredTourists',
    ('M08_Socializingtourist', 3): 'RegisteredSpots',
    ('M08_Socializingtourist', 4): 'SocialAnimationActive',
    ('M08_Socializingtourist', 5): 'SocialAnimationTourist',  # a tourist index, 49 when none
    # Never set: gates calls to the empty function 0xe538 after each change of
    # a spot's owner, compiled-out debug output.
    ('M08_Socializingtourist', 6): 'DebugOutput',
    ('M09_M09_Barfighter', 8): 'FighterList',
    ('M09_M09_Barfighter', 9): 'SpectatorList',
    ('M09_M09_Barfighter', 10): 'FightInProgress',
    ('M09_M09_Barfighter', 11): 'NextFighter',
    ('M09_M09_Barfighter', 12): 'CurrentFighter',
    ('M09_M09_Barfighter', 13): 'CurrentOpponent',
    ('M09_M09_Barfighter', 14): 'HitmanInside',  # checkinsideenter and checkinsideleave
    ('M09_M09_Civilian', 3): 'FirstTarget',
    ('M09_M09_Civilian', 4): 'BlackWidow',
    ('M09_M09_Civilian', 5): 'WalkingToToilet',  # WalkToToiletState
    ('M09_M09_Civilian', 6): 'LevelControl',
    ('M09_M09_Guard', 3): 'FirstTarget',
    ('M09_M09_Guard', 4): 'LevelControl',
    ('M09_M09_Guardhangar', 0): 'HitmanInside',
    ('M09_M09_Guardstairs', 0): 'Anim_Cover_Out_Lean_Left_01',
    ('M09_M09_Guardstairs', 1): 'Anim_Cover_Out_Lean_Right_01',
    ('M09_M09_Guardteahouse', 1): 'BarkReactionActive',
    ('M09_M09_Guardwatchdoor', 0): 'HitmanInFirstTriggerArea',
    ('M09_M09_Guardwatchdoor', 1): 'HitmanInWatchArea',
    ('M09_M09_Guardwatchdoor', 2): 'HitmanInSecondTriggerArea',
    ('M09_M09_Loungingguest', 0): 'LoungeSpotOwners',
    ('M09_M09_Piershooter', 8): 'Anim_UpperBody_Shrug_Shoulder',
    ('M09_M09_Piershooter', 9): 'OnDrinkBreak',
    # eMeta_SHOOT_START key frames of the three crocodile shots.
    ('M09_M09_Piershooter', 12): 'ShootCrocs01StartFrame',
    ('M09_M09_Piershooter', 13): 'ShootCrocs02StartFrame',
    ('M09_M09_Piershooter', 14): 'ShootCrocs03StartFrame',
    ('M09_M09_Piershooter', 15): 'ShootCrocs03SecondShotFrame',
    ('M09_M09_Postweddingshooter', 3): 'Anim__Special_Shoot_Into_Air',
    # eMeta_SHOOT_START key frames 0 to 3 of Shoot_Into_Air.
    ('M09_M09_Postweddingshooter', 4): 'ShootIntoAirShotFrame1',
    ('M09_M09_Postweddingshooter', 5): 'ShootIntoAirShotFrame2',
    ('M09_M09_Postweddingshooter', 6): 'ShootIntoAirShotFrame3',
    ('M09_M09_Postweddingshooter', 7): 'ShootIntoAirShotFrame4',
    ('M09_M09_Postweddingshooter', 8): 'WeddingOverPending',  # cleared by the first to send m09_weddingover
    ('M09_M09_Squaredancer', 0): 'HitmanCanDance',
    ('M09_M09_Squaredancer', 1): 'TrespassWarningGiven',  # WarnTrespassState
    ('M09_M09_Useable_Smoking_Lean', 0): 'Anim__Special_Smoking_LeanForward',
    ('M09_M09_Useable_Smoking_Lean', 1): 'Anim__Special_Smoking',
    ('M09_M09_Useable_Smoking_Lean', 2): 'Anim__Special_Smoking_LeanBackward',
    ('M09_M09_Useable_Smoking_Lean', 3): 'AnimationsLookedUp',
    # The widow's copy of the smoking spot never looks up a start or end clip:
    # BeginSmoking and EndSmoking play these as they are, zero.
    ('M09_M09_Useable_Smoking_Widdow', 0): 'StartSmokingAnim',
    ('M09_M09_Useable_Smoking_Widdow', 1): 'Anim__Special_Nervous_Smoking',
    ('M09_M09_Useable_Smoking_Widdow', 2): 'EndSmokingAnim',
    ('M09_M09_Useable_Smoking_Widdow', 3): 'AnimationsLookedUp',
    ('M10_M10_Gambler_Blackjack', 2): 'Anim__Special_RouletteWin_01',
    ('M11_M11_Baseguard', 0): 'HitmanInRestrictedZone',  # evm11_specialrestrictedzoneenter/leave
    ('M11_M11_Cameraguard', 0): 'HitmanInRestrictedZone',
    ('M11_M11_Cuddlingguest', 0): 'Anim__Special_Cuddle_Start',
    ('M11_M11_Friskguardvip', 0): 'IdleStarted',
    ('M11_M11_Friskguardvip', 1): 'InterceptionActive',
    ('M11_M11_Friskguardvip', 2): 'ProjectorOn',
    ('M11_M11_Friskguardvip', 3): 'HitmanInside',
    ('M11_M11_Friskguardvip', 4): 'ArrangerInVipRoom',
    ('M12_M12_Marinebase', 1): 'FirstLadySeeker',  # FindFirstLadyState
    ('M12_M12_Marinebase', 2): 'ArmingMarineCount',
    ('M12_M12_Tourist', 0): 'RemarkPlayed',
    ('M12_M12_Tourist', 1): 'CompletedActivities',
    ('M12_Useable_Marinedrillpoint', 0): 'Anim_Special_Guard_Shoulder_ToGuard',
    ('M13_M13_Guard', 1): 'HitmanZoneList',
    ('M13_M13_Guard', 2): 'GuardPosts',
    ('M13_M13_Guard', 3): 'GuardPostCount',
    ('M13_M13_Guard', 4): 'WaitingGuardCount',
    ('M13_M13_Guard', 5): 'PostingGuardCount',
    ('M13_M13_Guard', 6): 'BombTarget',
    ('M13_M13_Guard', 7): 'ThrownBomb',
    ('M13_Secretservice', 0): 'RadioCheckActorCount',
    ('M13_Secretservice', 2): 'RadioCheckIndex',
    ('M13_Secretservice', 3): 'RadioCheckBusy',
}


def saved_storage_names(creators, storage):
    """Rename the raw saved storage the matcher calls D_<offset> after its
    descriptor entry: SAVED_NAMES, or <script>_savedStatic<index>."""
    owners = defaultdict(list)
    for creator in creators:
        owner = re.sub(r'\W', '_', creator['name'].replace(' (replaced)', ''))
        for index, item in enumerate(creator['saved_statics']):
            owners[item['address']].append((owner, index))
    renamed = {}
    for name, (address, size) in storage.items():
        entries = owners.get(address, ())
        if name.startswith('D_') and len(entries) == 1:
            (owner, index), = entries
            name = f'{owner}_saved{SAVED_NAMES.get((owner, index), f"Static{index}")}'
        if name in renamed:
            raise ValueError(f'two saved objects are named {name}')
        renamed[name] = (address, size)
    return renamed


def module_scalars(explorer, claimed, names=(), saved_bytes=()):
    """The level module's own saved scalars whose every access in the code reads
    them as one type: a float, a signed half word or a signed byte.

    The save descriptor gives such a scalar no name, and the module data keeps its
    D_ name as bytes: m2c's form and typed rules use that name as an address. The
    typed scalar at the same address is named after its descriptor entry, which is
    the same in every module that links the script. A function that reads it there
    is read as the scalar it is, which ee-gcc schedules as an object of its own.

    A byte is signed when any of its loads is lb or a sign-extended lbu: a
    signed char's equality tests need no extension, so a plain lbu beside them
    says nothing about its signedness.

    `claimed` holds the addresses other saved storage already describes (saved
    words and references, animations and named objects), `names` the names
    already in use and `saved_bytes` the bytes read with lbu and stored with sb,
    which the decompiler already declares as u8 and which become a typed scalar
    here only when they are signed."""
    module = explorer.module
    sites = {}
    for site, target in module.addresses.items():
        if explorer.is_code(site):
            sites.setdefault(target, []).append(site)
    claimed, names = set(claimed), set(names)
    objects = []
    for creator in explorer.creators:
        owner = re.sub(r'\W', '_', creator['name'].replace(' (replaced)', ''))
        for index, item in enumerate(creator['saved_statics']):
            address, size = item['address'], item['size']
            name = f'{owner}_saved{SCALAR_NAMES.get((owner, index), f"Static{index}")}'
            if (item['type'] != 'raw' or size not in (1, 2, 4) or address % size or address in claimed or
                    name in names or address not in sites or
                    any(address + offset in sites for offset in range(1, size)) or
                    not empty_saved_object(module, creator, index, size)):
                continue
            kinds = {'s8' if size == 1 and module.word(site) >> 26 == LBU and sign_extended(module, site)
                     else access_kind(module.word(site), size) for site in sites[address]} - {None}
            if size == 1 and 's8' in kinds and kinds <= {'s8', 'u8'}:
                kinds = {'s8'}
            if address in saved_bytes and kinds != {'s8'}:
                continue
            if len(kinds) == 1 and kinds <= TYPED_SCALARS:
                kind, = kinds
                claimed.add(address)
                names.add(name)
                objects.append(SavedObject(address, name, kind, size, module_bytes=f'D_{address:x}',
                                           byte_scalar=address in saved_bytes))
    return objects


def direct_saved_animations(explorer, claimed, names=()):
    """Empty 2-byte SGST_RAW slots populated directly from Zlink__Getanim and accessed only as 16-bit."""
    module = explorer.module
    sites = {}
    for site, target in module.addresses.items():
        if explorer.is_code(site):
            sites.setdefault(target, []).append(site)
    claimed, names = set(claimed), set(names)
    candidates = {}
    for creator in explorer.creators:
        owner = re.sub(r'\W', '_', creator['name'].replace(' (replaced)', ''))
        for index, item in enumerate(creator['saved_statics']):
            address, size = item['address'], item['size']
            if (item['type'] != 'raw' or size != 2 or address % 2 or address in claimed or
                    address not in sites or address + 1 in sites or
                    not empty_saved_object(module, creator, index, 2)):
                continue
            if all((module.word(site) >> 26) in (0x21, 0x25, 0x29) for site in sites[address]):
                candidates[address] = owner
    if not candidates:
        return []
    found = {}
    for fn in explorer.functions.values():
        calls = [site for site, targets in fn['call_sites'].items() if targets == ['Zlink__Getanim']]
        if not calls:
            continue
        entry, end = fn['entry'], fn['end']
        for call in calls:
            path = None
            for back in range(call - 4, max(entry - 4, call - 40), -4):
                word = module.word(back)
                opcode = word >> 26
                if opcode == 0x09 and ((word >> 16) & 31) == 5:  # addiu $a1, ...
                    addr = module.addresses.get(back)
                    if addr is not None:
                        text = module.string_at(addr)
                        if text:
                            path = text
                            break
                if opcode in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07) or (opcode == 0 and (word & 63) in (8, 9)):
                    break
            if not path:
                continue
            for fwd in range(call + 8, min(end, call + 40), 4):
                word = module.word(fwd)
                opcode = word >> 26
                if opcode == 0x29 and ((word >> 16) & 31) == 2:  # sh $v0, off($base)
                    addr = module.addresses.get(fwd)
                    if addr in candidates:
                        found.setdefault(addr, set()).add(path)
                        break
                if opcode in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07) or (opcode == 0 and (word & 63) in (8, 9)):
                    break
                if ((opcode == 0 and ((word >> 11) & 31) == 2) or
                        (opcode in (0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x20, 0x21, 0x23, 0x24, 0x25)
                         and ((word >> 16) & 31) == 2)):
                    break
    objects = []
    for address, paths in sorted(found.items()):
        if len(paths) != 1:
            continue
        path, = paths
        owner = candidates[address]
        clean_path = re.sub(r'\W+', '_', path.lstrip('/')).strip('_')
        stem = f'{owner}_savedAnim_{clean_path}'
        name = stem
        suffix = 2
        while name in names:
            name = f'{stem}_{suffix}'
            suffix += 1
        names.add(name)
        claimed.add(address)
        objects.append(SavedObject(address, name, 'anim', 2, module_bytes=f'D_{address:x}'))
    return objects


ARRAY_ADDRESS = re.compile(r'\(\(s8 \*\)\(\(\(M2C_UNK \*\)(?P<symbol>D_[\da-f]+)\)\) \+ \(')


def array_indices(text, objects, balanced, c_token):
    """Recover an array element address when its index uses the element stride."""
    edits = []
    token = re.compile(ARRAY_ADDRESS.pattern + '|' + c_token.pattern, re.S)
    for match in token.finditer(text):
        obj = objects.get(match['symbol'])
        if obj is None or not obj.count or obj.module_bytes:
            continue
        depth = 1
        line_end = text.find('\n', match.end())
        for end in range(match.end(), len(text) if line_end < 0 else line_end):
            depth += {'(': 1, ')': -1}.get(text[end], 0)
            if depth == 0:
                break
        else:
            continue
        if text[end + 1:end + 2] != ')':
            continue
        index = text[match.end():end]
        if obj.kind == 'REF':
            if not (index.startswith('(') and index.endswith(' * 4)') and balanced(index[1:-5])):
                continue
            index = index[1:-5]
        edits.append((match.start(), end + 2, f'(&{obj.name}[{index}])'))
    for start, end, value in reversed(edits):
        text = text[:start] + value + text[end:]
    return text


SCALAR_WIDTHS = {'s8': 1, 'u8': 1, 's16': 2, 'u16': 2, 'anim': 2, 's32': 4, 'u32': 4, 'f32': 4}
SCALAR_ACCESS = (r'(?:\((?P<value>[suf](?:8|16|32))\) )?(?P<open>\()?\*\((?P<kind>[suf](?:8|16|32)|anim) \*\)'
                 r'(?P<name>D_[\da-f]+)(?(open)\))(?P<store>\s*=(?!=)\s*(?P<zero>0U?(?=;))?)?')


# A saved byte as the decompiler writes it once it is declared as one u8 (see
# saved_byte_accesses): the byte itself, or another view of its address.
BYTE_SCALAR_ACCESS = (r'(?:\((?P<byte_value>[su]8)\) )?'
                      r'(?:\(\*\((?P<byte_kind>[su]8) \*\)\(\(u8 \*\)&(?P<byte_view>D_[\da-f]+)\)\)'
                      r'|(?<![&\w.>])(?P<byte>D_[\da-f]+)\b(?!\s*[\[(]))'
                      r'(?P<byte_store>\s*=(?!=))?')


def typed_scalar_accesses(text, objects, c_token):
    """Read and write a module scalar through its typed name. m2c reads a half
    word or byte with one signedness and converts it to the other, and stores
    whichever type its value has; a float set to zero is stored as an integer. Each
    of these is the scalar itself. Another view of it reads it through its address."""
    token = re.compile(SCALAR_ACCESS + '|' + BYTE_SCALAR_ACCESS + '|' + c_token.pattern, re.S)

    def access(match):
        name = match['name'] or match['byte_view'] or match['byte']
        obj = objects.get(name)
        if obj is None or not obj.module_bytes or bool(match['name']) == obj.byte_scalar:
            return match[0]
        if match['name']:
            value, kind, store, zero = match['value'], match['kind'], match['store'] or '', match['zero']
        else:
            value, kind = match['byte_value'], match['byte_kind'] or 'u8'
            store, zero = match['byte_store'] or '', None
        if SCALAR_WIDTHS[kind] != obj.size:
            return match[0]
        prefix = f'({value}) ' if value else ''
        integer = obj.kind != 'f32' and kind != 'f32'
        if integer and value == obj.kind and not store:
            return obj.name  # The other signedness, converted back.
        if kind == obj.kind or (obj.kind == 'anim' and kind == 'u16') or integer and store:
            return prefix + obj.name + store  # A store has no signedness.
        if store and zero:
            return f'{prefix}{obj.name}{store[:-len(zero)]}0.0f'
        return f'{prefix}(*({kind} *)((u8 *)&{obj.name})){store}'

    return token.sub(access, text)


OBJECT_ACCESS = (r'(?P<open>\()?\*\((?P<kind>(?:(?:const|volatile) )*\w+) \*\)'
                 r'(?:\(\(u8 \*\)&(?P<word>D_[\da-f]+)\)|&(?P<scalar>D_[\da-f]+)|(?P<array>D_[\da-f]+))'
                 r'(?(open)\))')


def use_objects(text, objects, c_token, direct=False, scalars=True):
    """Name the backing objects while keeping cast and volatile views where required.
    scalars=False leaves the module scalars in m2c's form, which typed rules
    written before they had names still recognize."""
    token = re.compile(OBJECT_ACCESS + '|' + c_token.pattern, re.S)
    if direct and scalars:
        text = typed_scalar_accesses(text, objects, c_token)

    def access(match):
        address = match['word'] or match['scalar'] or match['array']
        obj = objects.get(address or match[0])
        if obj is None or obj.module_bytes:
            return match[0]
        if address and not obj.count:
            kind = match['kind']
            if direct and kind == obj.kind:
                return obj.name
            return f'(*({kind} *)&{obj.name})'
        if obj.count:
            expression = f'((u8 *){obj.name})' if obj.byte_view else obj.name
        elif obj.byte_view and text[match.start() - 1:match.start()] != '&':
            expression = f'((u8 *)&{obj.name})'
        else:
            expression = obj.name
        return match[0].replace(address or match[0], expression, 1)

    text = token.sub(access, text)
    if direct and 'eEventCameraType_CamBoneAnim;' in text and 'animation = request->animation;' in text:
        # The bone-animation request commits its subject before reading the next volatile argument.
        text = re.sub(r'^(\s+)(Alllevels_Basefunc_savedEventCameraSubject = subject;)$',
                      r'\1*(volatile REF *)&\2', text, flags=re.M)
    if 'Alllevels_Human_savedLastBackupResponseTime' in text:
        # Keep the signed byte store before reading the response timestamp.
        text = re.sub(r'^(\s+)(?P<view>\(\*\(u8 \*\)&)?(Alllevels_Human_savedBackupRequested)(?(view)\)) = 0;$',
                      r'\1*(s8 *)&\3 = 0;', text, flags=re.M)
    burst = 'Alllevels_Human_savedBurstShotLimit'
    if burst in text:
        text = re.sub(
            rf'\b{burst} = \(u8\) \(s32\) \(\(f32\) \(s8\) {burst} \* 0\.5f\);',
            f'(*(s8 *)&{burst}) = (u8) (s32) ((f32) (s8) (*(s8 *)&{burst}) * 0.5f);', text)
    return text


# Named script-scope const float declarations that the original script compiler
# emitted in .rodata after a creator's properties/statics tables even when all
# uses were folded to literals at their call sites.
CONST_FLOAT_NAMES = {
    ('M10_M10_Levelcontrol', 0): 'FollowSpeedMultiplier',
    ('M10_M10_Levelcontrol', 1): 'InitialRouteDelay',
    ('M03_M03_Bodyguardclosetosecretary', 0): 'PatrolOffsetLimit',
    ('M03_M03_Operatourist', 0): 'PhotoCooldownDuration',
    ('M03_M03_Operaworkerlighttech', 0): 'LightingStepDelay',
}


def format_f32_literal(raw):
    """Format a 4-byte little-endian IEEE-754 float as an exact C float literal."""
    value, = struct.unpack('<f', raw)
    for digits in range(1, 10):
        candidate = f'{value:.{digits}g}'
        if '.' not in candidate and 'e' not in candidate and 'E' not in candidate:
            candidate += '.0'
        if struct.pack('<f', float(candidate)) == raw:
            return candidate + 'f'
    return f'{value!r}f'


def script_const_floats(explorer):
    """Find script-scope const f32 symbols emitted after a creator's .rodata tables."""
    module = explorer.module
    spans = []
    for creator in explorer.creators:
        owner = creator['name']
        props = module.word(creator['address'] + 52)
        if props:
            spans.append((props, props + 2 * (len(creator['properties']) + 1), owner))
        statics = module.word(creator['address'] + 32)
        if statics and not creator['saved_statics']:
            spans.append((statics, statics + 8, owner))
    if not spans:
        return {}
    spans.sort()
    region_start = spans[0][0]
    region_end = spans[-1][1]
    referenced = set(module.addresses.values()) | set(module.pointers.values())
    reloc_sites = {address for _, address, kind in module.relocations if kind}
    symbol_set = {addr for addr in module.symbols if region_start <= addr < region_end}
    result = {}
    for index, (start, end, owner) in enumerate(spans):
        next_start = spans[index + 1][0] if index + 1 < len(spans) else region_end
        if next_start <= end:
            continue
        candidates = sorted(addr for addr in symbol_set
                            if end <= addr <= next_start - 4 and addr % 4 == 0
                            and addr not in referenced)
        if not candidates:
            continue
        # Every byte in [end, next_start) outside the 4-byte const symbols must be zero
        # alignment fill with no references or relocations.
        sym_bytes = {byte for addr in candidates for byte in range(addr, addr + 4)}
        if (any(byte in referenced or byte in reloc_sites for byte in range(end, next_start))
                or any(module.image[byte] for byte in range(end, next_start) if byte not in sym_bytes)):
            continue
        stem = re.sub(r'\W', '_', owner.replace(' (replaced)', ''))
        entries = []
        for idx, addr in enumerate(candidates):
            raw = bytes(module.image[addr:addr + 4])
            value, = struct.unpack('<f', raw)
            if not math.isfinite(value):
                entries = []
                break
            label = CONST_FLOAT_NAMES.get((stem, idx), f'Float{idx}')
            entries.append((addr, f'{stem}_const{label}', format_f32_literal(raw)))
        if entries:
            result[owner] = entries
    return result


# ---------------------------------------------------------------------------
# Saved animation slot discovery (moved from script_animation_frame.py)

_ANIM_CHILD_FRAME = 4
_ANIM_LOOKUP_RESULT = 0x14
_ANIM_LOOKUP_PATH = 0x18
_ANIM_ADDIU, _ANIM_LW, _ANIM_LHU, _ANIM_SH, _ANIM_SW = 0x09, 0x23, 0x25, 0x29, 0x2B


def _memory_operand(word):
    return word >> 26, (word >> 21) & 31, (word >> 16) & 31, word & 0xFFFF


def _animation_lookup_controllers(explorer):
    """The animation lookup's argument path and halfword result must use the same frame."""
    module = explorer.module
    for address, callback in explorer.function_controllers.items():
        if callback['input_size'] != 0x20 or callback['data_size']:
            continue
        function = explorer.functions[callback['entry']]
        calls = list(function['call_sites'].items())
        if len(calls) != 1 or calls[0][1] != ['Zlink__Getanim']:
            continue
        call = calls[0][0]
        if not function['entry'] <= call - 8 < call + 12 < function['end']:
            continue
        frames = {base for site in (call - 8, call - 4, call + 4)
                  for op, base, value, offset in (_memory_operand(module.word(site)),)
                  if (op, value, offset) == (_ANIM_LW, 5, _ANIM_LOOKUP_PATH)}
        if any(_memory_operand(module.word(site)) == (_ANIM_SH, frame, 2, _ANIM_LOOKUP_RESULT)
               for site in range(call + 8, call + 16, 4) for frame in frames):
            yield address


def _animation_request(module, start, end, resume_index, controllers, slots):
    """Find the lookup controller, its path store and the cached animation it receives."""
    children = set()
    paths = {}
    stored_paths = []
    cached = []
    requests = []
    resumes = False
    for site in range(start, end, 4):
        op, base, value, offset = _memory_operand(module.word(site))
        target = module.addresses.get(site)
        if op == _ANIM_LW and offset == _ANIM_CHILD_FRAME and target is None:
            children.add(value)
        if op == _ANIM_ADDIU and target is not None:
            if value == 7 and target in controllers:
                requests.append(target)
            elif (path := module.string_at(target)) and path.startswith('/'):
                paths[value] = path
        if (op, base, value, offset) == (_ANIM_ADDIU, 0, 6, resume_index) and target is None:
            resumes = True
        if op == _ANIM_LHU and target in slots:
            cached.append(target)
        if op == _ANIM_SW and offset == _ANIM_LOOKUP_PATH and base in children and value in paths:
            stored_paths.append(paths[value])
    if resumes and len(requests) == len(stored_paths) == len(cached) == 1:
        return cached[0], stored_paths[0]
    return None


def _stores_animation_result(module, start, store):
    """Trace the child result through the volatile parent frame to the saved halfword."""
    if store - 16 < start:
        return False
    op, _, value, _ = _memory_operand(module.word(store))
    read, frame, result, offset = _memory_operand(module.word(store - 8))
    save, base, child_result, saved_offset = _memory_operand(module.word(store - 12))
    if (op, read, save) != (_ANIM_SH, _ANIM_LHU, _ANIM_SH) or (result, base, saved_offset) != (value, frame, offset):
        return False
    child_frames = set()
    for site in range(start, store - 12, 4):
        op, base, value, offset = _memory_operand(module.word(site))
        if (op, base, offset) == (_ANIM_LW, frame, _ANIM_CHILD_FRAME):
            child_frames.add(value)
        if (op, value, offset) == (_ANIM_LHU, child_result, _ANIM_LOOKUP_RESULT) and base in child_frames:
            return True
    return False


def _resume_switch_table(module, site, end):
    """Recognize the address load followed by an indexed indirect jump."""
    if site not in module.addresses or site + 12 >= end:
        return None
    op, _, table_base, _ = _memory_operand(module.word(site))
    add = module.word(site + 4)
    _, left, right, _ = _memory_operand(add)
    index = (add >> 11) & 31
    read, base, target, offset = _memory_operand(module.word(site + 8))
    jump = module.word(site + 12)
    if (op == _ANIM_ADDIU and add & 0xFC0007FF in (0x21, 0x2D) and table_base in (left, right) and
            (read, base, offset) == (_ANIM_LW, index, 0) and jump == ((target << 21) | 8)):
        return module.addresses[site]
    return None


def saved_animation_paths(explorer, slots):
    """Follow a cached lookup's next switch case, which stores its result in that same slot."""
    module = explorer.module
    controllers = set(_animation_lookup_controllers(explorer))
    paths = defaultdict(set)
    for function in explorer.functions.values():
        if not controllers.intersection(function['function_references']):
            continue
        entry, end = function['entry'], function['end']
        for site in range(entry, end, 4):
            table = _resume_switch_table(module, site, end)
            if not entry <= module.pointers.get(table, -1) < end:
                continue
            cases = []
            while entry <= module.pointers.get(table, -1) < end:
                cases.append(module.pointers[table])
                table += 4
            case_ends = dict(pairwise(sorted(set(cases)) + [end]))
            for resume_index, (before, after) in enumerate(pairwise(cases), 1):
                if case_ends[before] != after:
                    continue
                request = _animation_request(module, before, after, resume_index, controllers, slots)
                if request is None:
                    continue
                address, path = request
                stores = [site for site in range(after, case_ends[after], 4)
                          if module.addresses.get(site) == address and module.word(site) >> 26 == _ANIM_SH]
                if len(stores) == 1 and _stores_animation_result(module, after, stores[0]):
                    paths[address].add(path)
    return {address: next(iter(names)) for address, names in paths.items() if len(names) == 1}

