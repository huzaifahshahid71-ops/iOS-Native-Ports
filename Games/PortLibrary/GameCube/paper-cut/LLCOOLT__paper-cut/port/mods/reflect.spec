# The game data mods' patches can change (tools/port/gen_reflect.py,
# docs/MODDING.md "patches/"). Regenerate after editing:
#   python tools/port/gen_reflect.py
#
# externs <header glob>   every extern variable those headers declare
# symbol <name> <header>  a variable defined in src/ that no header declares;
#                         the header has its type

# Items and badges: prices, BP cost, HP/FP restored, icon, sort order
symbol itemDataTable data/item_data.h
# Item, badge and move attacks: damage, FP cost, targets, status effects
externs battle/battle_item_data.h
externs battle/battle_mario.h
# Mario's and the partners' battle units: HP, defense, weapons
externs unit/unit_mario.h
externs unit/party/*.h

# The data a code mod (a modded main.dol or REL, a Riivolution memory patch)
# changes, by the type its source gives it (port/mods/code_import.cpp):
# enemies' stats, defenses, status chances and parts, battle setups, drops,
# shop goods and prices
type BattleUnitKindPart battle/battle_unit.h
type BattleUnitDefense battle/battle_unit.h
type BattleUnitDefenseAttr battle/battle_unit.h
type StatusVulnerability battle/battle_unit.h
type BattleDataEntry battle/battle_unit.h
type BattleUnitSetup battle/battle_unit.h
type ItemDropData battle/battle_unit.h
type BattleGroupSetup driver/npcdrv.h
type PointDropData driver/npcdrv.h
type NpcSetupBattleInfo driver/npcdrv.h
type ShopItem evt/evt_shop.h
