/* Scripted controller input ($TTYD_INPUT=<file>), for tests and for replaying
 * a bug: drives controller 1 frame by frame, applied over the backend's own
 * read (src/sdk/DEMOPad.c calls portInputApply after PADRead).
 *
 * The script starts at the first frame, or, with the $TTYD_MAP warp, once the
 * map is reached (portInputStart). One command per line; '#' comments:
 *   wait N              no input for N frames
 *   hold KEYS N         hold KEYS for N frames; KEYS joined with '+':
 *                       a b x y z l r start, left right up down (main stick,
 *                       full tilt), dleft dright dup ddown (d-pad),
 *                       cleft cright cup cdown (C-stick)
 *   press KEYS          hold KEYS 2 frames, then release for 2
 *   stick X Y N [KEYS]  main stick at X, Y (-128..127) for N frames, KEYS held too
 *   shot NAME           capture this frame as NAME.png (Aurora, $TTYD_SHOT_DIR); the script waits until the
 *                       capture is taken (the frame drawn and copied: a frame, more while another capture is in
 *                       flight), so the next step's change is never in it (a language set the same frame showed
 *                       in the still before it); not taken in 240 frames: "[input] FAIL: shot NAME"
 *   until COND [MAX]    no input until COND holds, as `dev until` reads it (flows_pc.c: still, map ready, menu,
 *                       nomenu, control, settled, battle start, battle menu [mario|partner], battle over, message
 *                       idle, message waiting, movie over, language applied, setting KEY=V, drawn, lan rooms N, pick
 *                       changed, map=NAME ...), at most MAX frames (default 3600), else "[flows] FAIL: until
 *                       COND not reached" and exit 5: the wait a fixed count of frames stood in for
 *   press_until_holds KEYS COND [MAX]  the same, KEYS pressed every 30 frames meanwhile (a cursor walked to what
 *                       a check names, whatever the count: "press_until_holds right cards playable=0 300")
 *   unless COND; STEP   STEP passed over when COND holds as it comes up ("unless cards over; press a")
 *                       (COND "gw N=V" / "gw N!=V": a room's random pick in GW(N), aji_02's lit route;
 *                       "mario y>V" / "mario y<V": Mario's height in the field, a climb a fight undid;
 *                       "mario x>V" / "mario x<V" across; "gswf N": saved flag N set; "hit NAME y<V" (x, y,
 *                       z; < or >): a hit object's centre, a moving platform not come yet)
 *   setting KEY VALUE   set a declared setting (portSettingsFind) for the rest of the run, not
 *                       saved: one run captures a look off, then on ("[input] setting KEY = V"); a
 *                       fixed field (msaa) by its key, then the settings applied ("... (by key)")
 *   battle              start a battle with the nearest enemy NPC, as a map
 *                       script would (evt_npc_battle_start); none on the map
 *                       ends the test (exit 6). battle N: entry N of the area's battle
 *                       table, given to the nearest NPC; battle N foe: to the nearest enemy NPC
 *   hp N                set Mario's HP (pouchSetHP), e.g. 1 to reach a Game Over
 *   fade TYPE [MS] [R,G,B]  fadeEntry (fadedrv.h's FadeType number) as a script starts one;
 *                       fade tec|soft|white on|off: fadeTecOn, fadeSoftFocusOn, fadeWhiteOutOn;
 *                       fade reset: every fade slot cleared (fadeReset)
 *   walk_to HIT [MAX]   the stick towards hit object HIT (an exit's zone) until
 *                       the map changes, jumping when stuck; at most MAX frames
 *   walk_to X Z [MAX] [run]  the same towards point X, Z of the map, until Mario is
 *                       there, the map changes or a scene takes him over (a
 *                       trigger crossed on the way); a walk (the stick at 100 is 54
 *                       after PADClamp, under the run's 55), with run at full tilt
 *   walk_to HIT stop [MAX]  the same towards hit object HIT, stopping there
 *   walk_to npc NAME|N [MAX]  the same after an NPC (its name in the map's scripts,
 *                       UTF-8, or its index in the NPC table) wherever it goes
 *   walk_to item NAME [MAX]  the same into a field item (`where items`' name) until it is
 *                       picked up (gone; one not there counts as picked up)
 *   swim_to X Y [MAX] [fire]  Bowser's swim (kpa_03, a side view: X across, Y up): the stick towards X,
 *                       a stroke whenever he is below height Y (he rides from Y to ~45 above it); stuck at
 *                       a wall, strokes and none by turns; fire: over a foe ahead (a Blooper) and down onto it
 *                       (a stomp), and his breath at an NPC close ahead; stopped at X
 *   breathe [MAX]       Bowser (a side view) stands still facing where he faces and breathes fire (B held)
 *                       whenever an NPC is in his flame's reach (0..150 ahead, at his own height +-30); done once
 *                       no NPC is within 250 of him for 30 frames (burnt), else MAX frames (default 1800) on
 *   wave_dodge X [MAX]  Boat Mode through dou_10's waves (the S_nami objects, lanes z -125/-50/25/100,
 *                       1.35 a frame west): east to X in a lane no wave will reach him in, the lane
 *                       changed or the boat held back when his own is about to be hit
 *   firebar_to X Z [MAX]  running to X, Z past las_04's fire bars: each frame on the ground a plan of where
 *                       they will be (stopping, backing off, jumps forward or in place: the first jump's heights
 *                       measured; with Vivian out, her Veil to wait a bar out) and its first move; a hit (back to
 *                       where he last stood) counted, the walk goes on
 *   firebar_run X Z [MAX]  a player's run past las_04's turning bars: on at a run; a bar meeting him in 2-5 frames
 *                       jumped, one about to cross ahead waited out (or hopped where he stands); a hit (back to
 *                       where he last stood) counted with his HP and the run goes on (default MAX 6000)
 *   fight [MAX] [any]   the same into the nearest enemy NPC (as `battle` picks it) until the
 *                       battle its touch starts is over and it is beaten ("[input] frame F:
 *                       fight enemy: beaten after N frames"): a field battle, its defeat
 *                       script run (unlike `battle`); no enemy ends the test (exit 6), or with
 *                       any the step passes on (an enemy that ran into Mario first was fought already)
 *   wait_seq N [MAX]    no input until the game sequence is N (seqdrv.h:
 *                       1 title, 2 field, 4 battle, 6 file select), at most
 *                       MAX frames (default 3600), else exit 5
 *   wait_seq N MAX fought  the same, or met at once if a battle began since the last walk_to began
 *                       (the walk ran into the enemy it went to strike)
 *   wait_map NAME [MAX] no input until NAME is the current map, as wait_seq
 *   wait_flag FLAG MAP [MAX]  no input until saved flag FLAG (GSWF, by name or number) is set or MAP is the
 *                       current map, as wait_seq: a random fight's end either way (won: its flag; lost: thrown
 *                       out to MAP, e.g. the Punies' Jabbi fight in mri_08)
 *   wait_lswf N V [MAX] no input until the area's own flag LSWF N is V (0/1), as wait_seq: a minigame's
 *                       window (aji_06's potion machine: LSWF 8 while a pour counts)
 *   press_until_lswf KEYS N V [MAX]  the same, pressing KEYS every 30 frames until it is (the press that
 *                       sets it is the last)
 *   wait_battle N       no input for N frames, or until no battle is up; never fails (a long fight's stills)
 *   wait_command WHO [MAX]  no input until a battle command menu takes input: WHO mario, partner or
 *                       any (a move played out, the enemies' turn over), as wait_seq
 *   wait_y Y [MAX]      no input until Mario is at height Y or above (riding a lift)
 *   swap_to N [MAX]     the quick swap pressed (once a second, while Mario has control) until partner N
 *                       (1 Goombella, 2 Koops, 3 Bobbery, 4 Yoshi, 5 Flurrie, 6 Vivian, 7 Ms. Mowz) is out, as wait_seq
 *                       (MAX 600): the swaps a player makes, however many the partner out at the start needs
 *   glide_to X [MAX]    Plane Mode (after Y on a panel): the glide held up by nose-up pulses until Mario is at
 *                       X, then B (he drops out of the plane there); over once he is down, as wait_seq (MAX 900);
 *                       far [END]: the nose held up only while the plane is under the line from its take-off
 *                       to (X, END) (default 150 below the take-off) and not slower than 2: a long flight
 *   run_jump X1 [X2 X3 X4]  running jumps along x (a side-on room): the stick held towards X1 for the whole
 *                       step, a full jump (A) each time Mario is on the ground at or past the next X; over when
 *                       he lands from the last (dou_09's barrels: from a standstill a jump falls short). X>L:
 *                       that jump's stick is let go in the air at L, so he comes down there (a short hop);
 *                       a battle on the way is sat out, and a jump that did not get across is taken again;
 *                       on Yoshi's back each is his flutter: A from the ground at X, held 66 frames (X>L: A let
 *                       go at L too, so the flutter ends and he drops there)
 *   jump_to X Z [MAX]   one jump from where Mario stands to the point X, Z: the stick at it, A held from the 3rd
 *                       frame (on Yoshi's back that is his flutter), the stick let go once he is over the point;
 *                       over when he has landed, or MAX frames on (default 150); never fails by itself
 *   wait_punies N [MAX] the Great Tree: no input until N Punies follow Mario (on the map, not strays), at most
 *                       MAX frames (default 1800); never fails: its line says how many came
 *   dance [MAX]         Peach's waltz (aji_17): each prompt's button pressed as it comes up, nothing else, until
 *                       the map is another (the scene after it over); as wait_seq (default MAX 6000).
 *                       dance N for: the same for N frames, then the next step (no failure: a still mid-dance)
 *   wait_choice [MAX]   no input until a choice (a message's yes/no, its options) takes keys, as wait_seq:
 *                       the next step's press lands on its first frame
 *   press_until_choice KEYS [MAX]  the same, KEYS pressed every 30 frames meanwhile (a talk's messages before
 *                       it): a choice answered by the script's own presses where the story tester's hooks
 *                       are off (a replay's recording)
 *   wait_bros [N] [MAX] no input until N Bros. Attacks (default 1) have ended this run, both brothers home (a
 *                       countered one ends as the counter lands) (default MAX 3000): a clip cut at the attack's end
 *   wait_duo [N] [MAX]  no input until N duo moves (default 1) have ended this run (default MAX 3000): a clip
 *                       cut at the move's end, not the next command menu after the enemies' turns
 *   wait_vfx NAME [MAX] no input until an effect named NAME (its type: GonbabaBreath, Nokotarou)
 *                       was drawn with something showing (port/include/port/vfx_trace.h), as wait_seq
 *                       (default MAX 600): a capture of the effect right after it, whenever it came
 *   wait_bindings [MAX] no input until no key or button is being asked for (Controls > Bindings, the
 *                       Start menu's Bindings page: a test's own answer, $TTYD_REBIND_TEST), as wait_seq
 *   wait_peer WHAT [MAX] online tests: no input until another game in the session shows WHAT: "card" (a
 *                       player's card open, its player message's), "paused" (the host's world held by a
 *                       Start menu), "here" (linked), "fresh" (every linked player's link live both ways: heard and answering pings), "battle", "field", "room" (in this one's room),
 *                       "coop" (a co-op guest), "free" (in the field, keys on), "busy" (a player not
 *                       free: title, loading, battle, scene, menu), "map=NAME", "look=P,N" (this game took
 *                       player P's Wardrobe colours N times: each change one more); a count after it ("here3") asks that many
 *                       players; "unpaused" (the host here, its world not held); "!card" / "!paused" ... none
 *                       shows it (the host out of reach too); "<here3" fewer than that many (for 5 s on end); as wait_seq. Two
 *                       games' scripts
 *                       meet so, however far apart they started (launches are staggered under load)
 *   wait_hit HIT x|y|z >=|<= V  no input until hit object HIT's centre is there (a
 *                       moving platform come alongside), at most 3600 frames; r: how far it has turned in the
 *                       screen's plane (0..360, its first triangle's corner about its centre: a rotating
 *                       platform, aji_13's clockwork, whose centre stays put), r2 the same over a half turn (0..180,
 *                       a platform alike every half turn). "... and HIT2 AXIS OP V2 [and ...]": the first one's
 *                       moment counts only when the others hold then (a lift taken on the cycle the clockwork
 *                       beside it is turned right: aji_13's, whatever time the run reached it at); never met
 *                       otherwise, so its next moment is waited for
 *   wait_npc NAME|N|any x|y|z|d >=|<= V  the same for an NPC's position (N: its index in the NPC table, as
 *                       `where npcs` lists it; any: the first one on the map): an enemy
 *                       come down to where it can be met (kpa_04's Goomba); d: its distance across the floor
 *                       to Mario (las_05's Dark Bones coming past Mario hidden under Vivian's Veil)
 *   press_until_seq KEYS N [MAX]  press KEYS every 30 frames until sequence N
 *   press_until_control KEYS [MAX]  the same until Mario has had control a second; the keys
 *                       are pressed only while he has none (next to an NPC, A would talk again)
 *   press_until_menu KEYS [MAX]  the same until the Start menu is open (default MAX 600): a Start that
 *                       the game takes only once it lets the menu open (a room's first moments)
 *   press_until_tab KEYS ID [MAX]  the same until the Start menu's tabs have the cursor on tab ID (settings,
 *                       modes, online, wardrobe or its number; default MAX 600): a tab by name, whatever the story's
 *                       tabs before it. wardrobe (a page over the Mario tab from 0.6.0, port/include/port/menu3.h):
 *                       the Mario tab, and the Wardrobe asked for as its page next opens (the A after it)
 *   press_until_journal_map KEYS [MAX]  the same until the Journal's world map page is up (from the Journal's tab:
 *                       a, its first entry; default MAX 600; Aurora)
 *   wait_journal_map [AREA|-] [MAX]  no input until the Journal's map is drawn, its panel in place; AREA (a place's
 *                       area, tubuDt's: gor, hou, eki, sin...): the cursor put on that place (shown by then) and
 *                       its name in the help box first (default MAX 600; port/include/port/remake_worldmap.h)
 *   press_until_log KEYS ENTRY [MAX]  the same until the Journal's list has the cursor on ENTRY (map, stars,
 *                       badges, recipes, tattle, photos, progress, notes; a book that is a part of another from
 *                       0.6.0 stops on the book that holds it: stats, records, recap, scrapbook on Progress,
 *                       tracker and quests on Notes, pm64 and cards on the Tattle Log)
 *   wait_live [MAX]     no input until the field is on screen 10 frames running (port/screen_live.h: the fades done), as wait_seq
 *                       (default MAX 1800): a fresh pipeline cache holds a room's fade in closed for seconds
 *   wait_page [MAX]     no input until a page of Paper Cut's is up in the Start menu (over a tab, or a Journal
 *                       book of its own), as wait_seq (default MAX 300)
 *   wait_tab ID [MAX]   no input until the Start menu's tab ID (press_until_tab's, or journal, badges) has its page
 *                       open and taking keys (ten frames; wardrobe: the Wardrobe up over a page), as wait_seq
 *                       (default MAX 300)
 *   wait_dm [MAX]       no input until the dungeon master's move menu or target choice is up (default MAX 1800)
 *   press_until_map KEYS NAME [MAX]  the same, until NAME is the current map
 *                       (screens that ignore input during their intro)
 *   give ID             the item, key item or badge ID (pouchGetItem)
 *   keep ID             the item ID put in storage (pouchAddKeepItem: the Save Block's and shops' stored items)
 *   loadout_store N     badge loadout N (1-based) made from the badges Mario wears now (portLoadoutStore, as the
 *                       Badges page's Store does): a co-op player's set to pick
 *   join N / party N    partner N joins / joins and comes out (1 Goombella..7)
 *   leave N             partner N leaves the party (the story's partyLeft: Doopliss in jin_04)
 *   yoshi_color N       Yoshi's colour bits in the pouch set to N (0-7: 7 is no colour, a garbled one's)
 *   story N / flag N    the story (GSW 0) set to N / switch GSWF N set
 *   story_played N      the story set to N as a script of the game's writes it (port/scrapbook.h: a chapter's
 *                       end it crosses is the player's, its card comes up; story N's jump brings up none)
 *   mail N              letter N received, unread (pouchReceiveMail)
 *   audience N, coins N, sp N, fp N   those set (sp: star power, in 1/100 units)
 *   maxsp N, maxhp N, maxfp N   the maximums set (maxhp and maxfp also fill them)
 *   foe_hp N            in a battle, every enemy's HP and maximum N (a run of moves outlasts their damage)
 *   partner_sleep N     in a battle, the partner asleep for N turns (the stagehand's rule: a helpless partner)
 *   partner_confuse N   in a battle, the partner confused for N turns (a Pixl wearing the place: its own moves)
 *   extra_sleep N, extra_confuse N   in a battle, player 3's own fighter (else player 4's) asleep or confused N turns
 *   extra_hp N          in a battle, player 3's own fighter (else player 4's) at N HP (an enemy's hit then fells it)
 *   lottery_day RANK    the save as on the day a held lottery number wins prize RANK (0 the jackpot .. 3): the
 *                       board in Rogueport's west side (gor_03, case A_kuzi) then pays it
 *   gsw N V             saved byte GSW N set to V (story values, area progress)
 *   lsw N V             the area's own byte LSW N set to V
 *   bgm_off             the music on both BGM channels faded out (a game that never had a scene's music)
 *   level N             Mario's level set to N
 *   bros_hp N, bros_fp N  Brothers mode's Luigi's HP or FP between battles set to N
 *   star_rank N         Mario's own rank set to N (0 Rookie .. 3 Superstar: a battle stage's nozzles
 *                       and iron frame from 1 up; `rank` is the partners')
 *   stars MASK          the special moves obtained (bit 0: Sweet Treat ...)
 *   swap                the next partner out, in the partner menu's order (the quick-swap control,
 *                       on whether or not Enhancements has it on); `party N` for a given one
 *   companion item N [T] / companion partner N
 *                       a tap on the second screen (port/include/port/companion.h):
 *                       the bag's item N used on Mario (T 1: the partner), or
 *                       a switch to partner N
 *   companion tap NX NY / companion button a|b|x|y|z|up|down|left|right|l|r / companion shot NAME
 *                       a tap at NX, NY (0-1) on the second screen's Start menu,
 *                       or one of its buttons (port/include/port/companion_menu.h)
 *   companion down|move|up NX NY
 *                       a finger put down, moved, lifted there (touch mode only: the Lab second_screen_controls; else logged, skipped)
 *   companion ask N     the second screen's ask N (port/include/port/companion.h PORT_COMPANION_ASK_*; 2: the
 *                       Ragged Diary read, as Important Items reads it)
 *   travel N            Enhancements fast travel to hub N (0 Rogueport, 1 Petalburg ...)
 *   map_music AREA|-    Music on the map as the Journal's map plays it (port/niceties.h): from this step on, each
 *                       frame the glove rests on AREA's place (gor, hei, nok ...; its track after a rest); "-" the
 *                       map closed (the room's own track back), as the menu closing on a fast travel does. The
 *                       map's UI is the Aurora backend's: this is its music for a headless run
 *   mobj_event NAME     run map object NAME's event, as hitting it would (a
 *                       switch's, a block's)
 *   map_anim NAME [MODE]  the map's animation NAME played as a script's evt_map_playanim does (MODE 0 once,
 *                       1 looping, 2 at its end; default 0): a gate, a bush or a statue moved without its scene
 *   mobj_hit NAME       map object NAME hit, as from below or by the hammer (its kind's own
 *                       work: a Heart Block's heal)
 *   talk NAME|N [MAX]   talk to that NPC as A in front of it does (only where the map blocks the
 *                       real way: across a counter); A and B as talk_all presses them. NAME (here and in
 *                       walk_to npc) is UTF-8, or sjis:HEX, the name's Shift-JIS bytes, for letters the JP
 *                       font map lacks
 *   talk_all [MAX]      talk to every NPC of the map in turn (not those parked
 *                       below the map), as A in front of one does (its talk script), A pressed every 20 frames
 *                       and B now and then to get through; each one at most
 *                       MAX frames (default 900); stops if the map changes
 *   mobj_all [MAX]      the same with every map object's event (switches,
 *                       blocks, chests)
 *   tattle_all [MAX]    Goombella's field Tattle (her own script) of every NPC talk_all
 *                       would talk to, then of the map; she must be out
 *   tap NX NY           a tap at NX, NY (0-1 across the picture) on a selection
 *                       list's rows (port/src/common/menu_tap_pc.c)
 *   hover NX NY         the mouse pointer moved to NX, NY (menus)
 *   drag NX NY          the pointer moved to NX, NY held down (the mouse's left button or a finger: a number's
 *                       bar in the Start menu's Settings tab follows it; a hover elsewhere)
 *   back / wheel N      a right click / N notches of the wheel (up > 0), with a
 *                       menu up; wheel also over the settings page's list, as the mouse's wheel there
 *                       (port/include/port/ui_click.h portUiWheelQueue)
 *   rclick              a right click anywhere: B with a menu or message up, else
 *                       Start (the Start menu; menu_mouse.cpp, portMenuRightClick)
 *   shadow STEP         STEP in $TTYD_INPUT_SHADOW games only (online tests: the
 *                       other players' own tap, hover, back or wheel)
 *   hands STEP / nohands STEP  STEP only in a run with $TTYD_HANDS (battles fought for real: a boss fight's
 *                       captures) / only without it (the god chain's crutches: foe_hp); dropped as the script loads
 *   on_map NAME STEP    STEP only if NAME is the map when it comes up, else passed over (the steps that
 *                       finish a walk a battle on the way may have left short)
 *   select N|list       open selection window type N (0-18; key items, items,
 *                       badges, partners, ...), or a window of a list of items
 *                       as a locked door's script opens; press keys to close it
 *   random N [SEED]     N frames of made-up play (walking, jumps, the hammer,
 *                       partner abilities, the menus and back out; the same
 *                       for the same SEED, default 1), to shake out crashes
 *                       and stalls (tools/port/monkey.py; randAction below)
 *   state save|load N   save state slot N (1-4) saved or loaded at the end of
 *                       this frame (Aurora, port/src/aurora/savestate_aurora.c)
 *   resume_continue     quick resume's last snapshot written out and loaded as the launcher's Continue
 *                       loads it (Aurora, port/src/aurora/resume_aurora.c)
 *   npc_pin NAME|N X Y Z  an NPC put at X Y Z and its regular script (its wander) stopped: a capture's set-up
 *   where [npcs|hits|mobjs]  print the map, Mario's place, the story, the sequence, control;
 *                       npcs: each NPC of the map too (index, name, x y z); hits: each hit
 *                       object (centre, box; exits and cases first, marked *; `where hits NAME`: those
 *                       named with NAME in it, with their triangles); mobjs: each map object;
 *                       items: each item lying in the field (name, item, mode, place)
 *   where flag|gsw NAME|N ...  saved flags (GSWF) or bytes (GSW) by name (evt_story.h) or number
 *                       (a long name: one a line)
 *   where have N ...    how many of item N (mario_pouch.h's ItemType) the pouch holds (pouchCheckItem)
 *   where floor [STEP [BELOW]]  a top-down text map of the floor's height, STEP units a cell (the
 *                       highest floor under height BELOW: one storey of a tower)
 *   where words         every saved flag set and saved byte not 0 (GSWF, LSWF, GSW, LSW)
 *   where windows       the game's windows still open (message, select, item lists): how many, then
 *                       each one's slot, type, state and alpha
 *   where sfx           the sound effects playing now (pmario_sound.c's slots): how many, their names
 *   where bgm           the BGM channels heard now (a track on them, not fading out or held): how many, their
 *                       tracks
 *   where effects       the effects alive now (effdrv.c's entries in use): how many, their types
 *   where screen        "live" (the field on screen: the 3D camera and the map drawn, the fades done) or what
 *                       hides it ("black: the 3D camera is off", a fade ended out, ...), the Start menu, Mario
 *   where punies [X Z [R [BAND]]] | list  the Great Tree's Punies (mri only): how many are on the map (of 101), strays,
 *                       in a gust, and within R (default 50) of X, Z (default -50 60, mri_13's platform) at
 *                       Mario's height +- BAND (default 20), as mri_13's platform counts them; `list`: each
 *                       stray, trapped or trap-marked Puni on its own line (slot, mode, x y z) before the count
 *   dev STEP           a device flow's step (port/src/common/flows_pc.c): a virtual controller plugged in
 *                       or pressed, a keyboard key, a touch control, a wait or an expectation, with
 *                       controller 1 left to those devices (never written by the script) meanwhile
 *   pad N KEYS [FRAMES] controller N (2-4) plugged in (from now on), KEYS held on it FRAMES (default 2;
 *                       KEYS "none": only plugged in); the script goes on at once (co-op players' presses).
 *                       With Co-op on it plays at once; $TTYD_SCRIPT_PADS_JOIN=1: only once its Start joins
 *                       (as a real controller; second_player_pc.c's localSeated)
 *   unplug N [FRAMES] / plug N   controller N pulled out (for FRAMES, else until plug N) / back in
 *   online leave / online join CODE|ADDRESS   as the Start menu's Leave the room / Join (online tests)
 *   online leave end   the host's End the room for everyone (nobody takes the room on)
 *   online handoff N [leave]   as the Multiplayer page's Pass the room (to player N; leave: Leave's pick)
 *   online last_pause   this game's pauses from now on marked its last (a guest's "wait_peer paused_last")
 *   online quit         the app closes on purpose, as its window's close (AURORA_EXIT): the room left first
 *   online stall MS     this game stands still MS milliseconds, nothing read or sent (a loaded machine)
 *   online enemy_to_seat  the host: $TTYD_SYNC_ENEMY_TO_SEAT's enemy put now (its frame 0: at this step)
 *   online spectate_tap the spectator strip's next $TTYD_SPECTATE_CLICK name now ($TTYD_SPECTATE_CLICK_STEP=1)
 *   online hold_pause on|off  this game reads to the others as paused until off (where Start opens nothing)
 *   together PICK / together seat S W   the Multiplayer page's pick (versus, raid, bossrush, quiz, cards,
 *                       bingo, dm2-dm4, together) / Who's who swap of seats S and W, as its button (Aurora)
 *   key NAME [FRAMES]   a keyboard key (SDL's name: Escape, Return...) held FRAMES (default 2), as the
 *                       window's own key event (Aurora: the pages' and menus' keys)
 *   press_until_pick KEYS N [MAX]  KEYS every 30 frames until the room's pick is N (1 the adventure,
 *                       10-16 a party game; port/together.h portTogetherPicked), as press_until_seq
 *   where coop [MAX]    an "[mp] where:" line: every player's character, menus, control, and "settled"
 *                       or "NOT SETTLED: why" (someone mid-move; port/players.h's portCoopWhere), once
 *                       everyone is settled or MAX frames on (default 0: now); never fails by itself
 *   ui_click ITEM       a settings page button pressed, as a click on it does: queued, taken by the first
 *                       button drawn that ITEM names ("##" id or shown text; ITEM=VALUE: what its dialog or
 *                       text box would give it), the page open (port/include/port/ui_click.h)
 * Playing through (0.6.0: hold the controls through every transition, and expect control back without letting go):
 *   through [KEYS]      the keys of the last step that held any (or KEYS) kept held under every step after this,
 *   through stick X Y [KEYS]  as a player keeps holding them: a step's own stick wins while it has one, buttons
 *                       add; waits and checks hold them too. Not under dev steps or random play; under walk_to
 *                       only its buttons (Koops's shell held out while Mario walks away)
 *   release [stick|buttons]  what through carries let go (all of it by default)
 *   expect control [WITHIN]  Mario back under the player's own control within WITHIN frames (default 45), the
 *                       controls still held: the field, his keys and control on, no forced move (a spin, a
 *                       script's walk), no Start menu; else "[input] FAIL: expect control"
 *   expect motion NAME [WITHIN]  his motion NAME within WITHIN frames (default 30): stand, walk, run (at the walk's
 *                       or the run's own speed: a run's motion at a crawl is no run), move (walk or run), rest,
 *                       spin (the PM64 Spin Dash), jump, fall, air, land, hammer, spinjump, spring, paper, tube,
 *                       plane, boat, yoshi, swim, partner, or a motion number; not:NAME, never NAME over them
 *   expect moved D [FRAMES]  Mario covers D units across the floor within FRAMES frames (default 30)
 *   watch N [LIMIT]     N frames, what through carries held, checked each frame: a jump, hop, fall, hammer or
 *                       spin not back to rest in LIMIT frames (default 90; slower motions 6 LIMIT), the field
 *                       without control for LIMIT frames, or his place lost, is "[input] STUCK: watch: ..."
 *   end                 exit (0) once any capture is written
 * Each command is logged as "[input] frame F: <line>". */
#include "port/spm.h" /* portSpmPixlJustJoined */
#include "port/file_pc.h"
#include "port/achievements.h"
#include "driver/effdrv.h"
EffectWork* portEffWork(void); /* src/driver/effdrv.c: "where effects" */
#include "port/special_places.h"
#include "port/ac_cue.h"
#include "port/music.h" /* portMusicBgmHeard */
#include "port/bindings.h"
#include "port/brothers.h"
#include "port/coop_abilities.h" /* drop_by_p2: the character player 2 walks (portCoopHelperEntry) */
#include "port/companion.h"
#include "port/view.h" /* mouse_look: the free camera's mouse */
#include "port/companion_menu.h"
#include "port/gameplus.h"
#include "port/menu_tap.h"
#include "port/menu_buttons.h"
#include "port/menu3.h" /* press_until_tab, wait_tab: the Modes tab's id; the Wardrobe, a page over the Mario tab */
/* press_until_tab's and wait_tab's "wardrobe" (no tab of its own from 0.6.0): not a tab's id */
#define INPUT_TAB_WARDROBE 100
#include "port/crowd.h"
#include "port/partner_grab.h" /* (portPartnerGrabUnderWay: walk_to's item on the way) */
#include "port/practice.h"
#include "port/practice_more.h"
#include "port/members.h"
#include "port/look_hp.h"
#include "port/practice_tools.h"
#include "port/practice_jump.h"
#include "port/practice_states.h"
#include "port/warp_map.h"
#include "port/dev_view.h"
#include "port/postgame_extra.h"
#include "port/mods.h"
#include "port/playmodes.h"
#include "port/replay.h"
#include "port/settings.h"
#include "port/scrapbook.h" /* story_played: a script's write of the story, counted */
#include "port/statesync.h"
#include "port/players.h"
#include "port/story_test.h"
#include "port/coop_extras.h" /* extra_sleep, extra_confuse, extra_hp: players 3 and 4's own fighters */
#include "port/together.h"
#include "port/ui_click.h"
#include "port/screen_live.h"
#include "port/rel_pc.h" /* where punies */
#include "port/niceties.h"
#include "port/remake_names.h" /* wait_journal_map: a remake place by its key */
#ifdef PORT_TOUCH_OVERLAY
#include "port/touch_overlay.h"
#endif
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "driver/camdrv.h" /* (before windows.h: its 'near' macro) */
#include "driver/windowdrv.h" /* where windows */
#include "driver/msgdrv.h"    /* msg: portMsgHas, msgWindow_ForceClose */
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <time.h>
#endif
#include <dolphin/os.h>

static float hitTurn(const char* name); /* (wait_hit HIT r, where hits: below) */
static BOOL walkHitPos(const char* name, Vec* to);
#include "port/platform.h"
#include "data/mapdata.h"
#include "driver/casedrv.h"
#include "driver/fadedrv.h"
#include "eff/eff_break.h"     /* fx: the pop-ups spawned for the remake look's rows */
#include "eff/eff_levelup.h"
#include "eff/eff_minigame.h"
#include "eff/eff_nice.h"
#include "eff/eff_pointget.h"
#include "eff/eff_rankup.h"
#include "eff/eff_stageclear.h"
#include "eff/eff_updown.h"
#include "driver/hitdrv.h"
#include "driver/mapdrv.h"
#include "driver/swdrv.h"
#include "evt/evt_story.h"
#include "manager/cardmgr.h"
#include "driver/npcdrv.h"
#include "evt/evt_bero.h"
#include "evt/evt_cmd.h"
#include "evt/evt_npc.h"
#include "evt/evt_msg.h" /* msg: MSG_PRINT_DIRECT */
#include "manager/evtmgr.h"
#include "mario/mario.h"
#include "mot/mot_walk.h" /* expect motion walk|run: their own speeds */
#include "mario/mario_pouch.h"
#include "data/item_data.h"
#include "mario/mariost.h"
#include "mario/mario_party.h"
#include "driver/mobjdrv.h"
#include "driver/itemdrv.h"
ItemWork* portItemGetWork(void);
#include "party.h"
#include "party/party_vivian.h" /* firebar_to: the Veil (vivianGetStatus) */
#include "party/party_yoshi.h" /* run_jump on Yoshi's back (yoshiGetStatus) */
#include "pmario_sound.h"
EventEntry* mobjRunEvent(MapObjectEntry* entry, EvtWord* eventCode); /* mobjdrv.c */
s32 kpaGetLevel(void); /* koopa.c (breathe: small Bowser's flame reach) */
#include "driver/seqdrv.h"
#include "port/vfx_trace.h"
#include "port/tr.h"

/* an NPC by the name a test gives (UTF-8): the game's names are Shift-JIS on every release (tools/port/sjis_src.py),
   so a Japanese one is looked up converted (Dazzle, tik_00: "no such NPC"). The conversion knows only the letters
   the JP font map has (gor_01's innkeeper 宿店員 wasn't found): "sjis:" and the name's bytes in hex
   (sjis:8f68935888f5) name any NPC exactly */
static NpcEntry* npcByTestName(const char* name) {
    NpcEntry* npc;
    const char* p;
    if (strncmp(name, "sjis:", 5) == 0) {
        char raw[64];
        size_t n = 0;
        unsigned int byte;
        for (p = name + 5; n + 1 < sizeof(raw) && sscanf(p, "%2x", &byte) == 1 && p[1] != 0; p += 2) {
            raw[n++] = (char)byte;
        }
        raw[n] = 0;
        return n > 0 ? npcNameToPtr_NoAssert(raw) : NULL;
    }
    npc = npcNameToPtr_NoAssert(name);
    for (p = name; npc == NULL && *p != 0; p++) {
        if ((unsigned char)*p >= 0x80) {
            char sjis[64];
            portTextSjis(name, sjis, sizeof(sjis));
            return sjis[0] != 0 ? npcNameToPtr_NoAssert(sjis) : NULL;
        }
    }
    return npc;
}

#define MAX_LINES 4096

/* the device flows' steps (flows_pc.c) */
int portFlowsStep(const char* args);
int portFlowsStepDone(void);
void portFlowsFrame(void);
int portFlowsHolds(const char* cond, int begin);  /* until COND */
void portFlowsStateLine(char* out, size_t size); /* (its FAIL line's state) */

/* shot NAME: the script held until its capture is taken (portShotQueued), so the next step's change is never
   in it; at most SHOT_HOLD_MAX frames */
#define SHOT_HOLD_MAX 240
static char sShotHold[128];
static int sShotHoldFrames, sShotHoldDev;
int portMsgWaiting(int* sel, int* numSel, const char** tag); /* msgdrv.c (wait_choice) */

typedef struct Step {
    char text[96];
    u16 buttons;
    s8 stickX, stickY, substickX, substickY;
    u8 trigL, trigR;
    s32 frames; /* -1: shot, -2: end, -3: battle, -4: hp, -5: wait_seq, -6: wait_map, ... (load) */
    char name[160]; /* (where gsw|flag|have: its whole list) */
    s32 waitMax; /* wait_seq / wait_map */
    u32 seed;    /* random: its generator's seed (0: none, plain input) */
    char onMap[16]; /* on_map NAME STEP: the step only while NAME is the map, else passed over ("" always) */
    char unless[24]; /* unless COND; STEP: passed over while COND holds ("" never) */
    u8 fought;       /* wait_seq N MAX fought: a battle begun since the last walk_to began meets it too */
} Step;

/* the script's own controllers 2-4 (pad N KEYS, unplug N, plug N): each plugged in from its first "pad" (or
 * there all along with its $TTYD_PN_PRESS), its keys held for so many frames, pulled out for so many (-1: until
 * "plug") */
static struct {
    int plugged;
    int pulled;
    u16 buttons;
    s8 stickX, stickY, substickX, substickY;
    u8 trigL, trigR;
    int left;
} sScriptPad[4];
static int sCoopWherePending; /* where coop: printed at the end of this frame's input (portInputApply) */
static int sCoopSettledSeen;  /* where coop MAX: the frames in a row everyone was settled, at each frame's input's end */
static unsigned long long sCoopSettledMs; /* ssNetMs() as that run began (half a second by the clock too: the other
                                             games settle at their pace, a fast paced one's 30 frames are a blink) */
#define COOP_SETTLED_FRAMES 30
#define COOP_SETTLED_MS 500ull
#ifdef TTYD_BACKEND_AURORA
static char sKeyName[32]; /* key NAME FRAMES: the key held, and the frames until it is let go */
static int sKeyLeft;
static int sKeyFresh; /* (the frame it went down: the frames held count from the next, so FRAMES 1 is one read) */
#endif

static void scriptPadStep(const Step* s) {
    const int c = s->waitMax; /* 1-3: controller 2-4 */
    if (c < 1 || c > 3) {
        return;
    }
    if (s->frames == -32) {
        sScriptPad[c].plugged = 1;
        sScriptPad[c].buttons = s->buttons;
        sScriptPad[c].stickX = s->stickX;
        sScriptPad[c].stickY = s->stickY;
        sScriptPad[c].substickX = s->substickX;
        sScriptPad[c].substickY = s->substickY;
        sScriptPad[c].trigL = s->trigL;
        sScriptPad[c].trigR = s->trigR;
        sScriptPad[c].left = (int)s->seed;
    } else if (s->frames == -33) {
        sScriptPad[c].pulled = s->seed > 0 ? (int)s->seed : -1;
        sScriptPad[c].left = 0;
    } else {
        sScriptPad[c].pulled = 0;
        sScriptPad[c].plugged = 1;
    }
}

/* random N [SEED]: N frames of made-up play, the same for the same seed.
 * Play is a run of "actions" drawn from one generator, weighted towards what a
 * player does: walking and running, jumps (A, held for height), checks and
 * talks (A taps), the hammer (B), the partner's ability (X, held), Mario's
 * paper modes (Y), spins and charges (Z, L, R), the camera (C-stick), and the
 * menus: Start or a D-pad direction (the item, partner-swap, badge and Mario
 * menus), a few moves and choices there, then B until they're closed. Never
 * the GameCube's reset combination (START + B + X): an action holds one
 * button at most. $TTYD_RANDOM_LOG=1 logs each action ("[random] #I frame F:
 * ..."), and $TTYD_RANDOM_SKIP=I,J-K plays those actions as no input for as
 * long (the generator still draws them, so every other action stays as it
 * was): what tools/port/monkey.py shrinks a failing seed with. */
static u32 sRand;
static PADStatus sRandPad;
static u32 sFrame;

#define RAND_SEGS 48
typedef struct RandSeg {
    u16 button;
    s8 sx, sy, cx, cy;
    s32 frames;
} RandSeg;
static RandSeg sRandSeg[RAND_SEGS];
static s32 sRandSegCount, sRandSegCur, sRandSegLeft;
static s32 sRandAction;   /* actions drawn since the seed was set */
static BOOL sRandMuted;   /* $TTYD_RANDOM_SKIP has the action being played */
static int sRandLog = -1; /* $TTYD_RANDOM_LOG */

static u32 nextRand(void) {
    sRand = sRand * 1664525u + 1013904223u;
    return sRand >> 8;
}

static s32 randRange(s32 lo, s32 hi) { /* lo..hi inclusive */
    return lo + (s32)(nextRand() % (u32)(hi - lo + 1));
}

static void randSeg(u16 button, s32 sx, s32 sy, s32 frames) {
    if (sRandSegCount < RAND_SEGS && frames > 0) {
        RandSeg* g = &sRandSeg[sRandSegCount++];
        memset(g, 0, sizeof(*g));
        g->button = button;
        g->sx = (s8)sx;
        g->sy = (s8)sy;
        g->frames = frames;
    }
}

/* a stick direction: any angle, mostly at full tilt (a run), sometimes half (a walk) */
static void randStick(s32* sx, s32* sy) {
    const u32 a = nextRand() % 360;
    const f32 tilt = nextRand() % 4 == 0 ? 60.0f : 120.0f;
    *sx = (s32)(tilt * cosf(a * 0.017453292f));
    *sy = (s32)(tilt * sinf(a * 0.017453292f));
}

static BOOL randSkipped(s32 action) {
    const char* p = getenv("TTYD_RANDOM_SKIP");
    while (p != NULL && *p != '\0') {
        char* end;
        long lo = strtol(p, &end, 10), hi = lo;
        if (end == p) {
            break;
        }
        if (*end == '-') {
            hi = strtol(end + 1, &end, 10);
        }
        if (action >= lo && action <= hi) {
            return TRUE;
        }
        if (*end != ',') {
            break;
        }
        p = end + 1;
    }
    return FALSE;
}

/* the next action's segments */
static void randAction(void) {
    static const struct { const char* name; s32 weight; } kActions[] = {
        {"walk", 24}, {"jump", 11}, {"a", 12}, {"hammer", 8}, {"partner", 9}, {"paper", 2}, {"spin", 4},
        {"camera", 2}, {"idle", 4}, {"mash", 5}, {"start menu", 6}, {"quick menu", 7}, {"running jump", 6},
    };
    s32 total = 0, r, k, i, n, sx, sy;
    sRandSegCount = 0;
    sRandSegCur = 0;
    for (k = 0; k < (s32)(sizeof(kActions) / sizeof(kActions[0])); k++) {
        total += kActions[k].weight;
    }
    r = (s32)(nextRand() % (u32)total);
    for (k = 0; r >= kActions[k].weight; k++) {
        r -= kActions[k].weight;
    }
    switch (k) {
    case 0: /* walk or run somewhere */
        randStick(&sx, &sy);
        randSeg(0, sx, sy, randRange(15, 100));
        break;
    case 1: /* jumps on the spot or running, A held 2-20 frames for the height */
        randStick(&sx, &sy);
        if (nextRand() % 3 == 0) {
            sx = sy = 0;
        }
        n = randRange(1, 3);
        for (i = 0; i < n; i++) {
            randSeg(0, sx, sy, randRange(4, 20));
            randSeg(PAD_BUTTON_A, sx, sy, randRange(2, 20));
        }
        randSeg(0, sx, sy, randRange(10, 30));
        break;
    case 2: /* A taps: check, talk, read on */
        n = randRange(1, 4);
        for (i = 0; i < n; i++) {
            randSeg(PAD_BUTTON_A, 0, 0, 3);
            randSeg(0, 0, 0, randRange(4, 20));
        }
        break;
    case 3: /* the hammer, standing or on the move */
        randStick(&sx, &sy);
        if (nextRand() % 2 == 0) {
            sx = sy = 0;
        }
        randSeg(0, sx, sy, randRange(2, 10));
        randSeg(PAD_BUTTON_B, sx, sy, randRange(3, 8));
        randSeg(0, sx, sy, randRange(15, 40));
        break;
    case 4: /* the partner's ability: X, perhaps held (Koops' shell, Flurrie, Yoshi, Bobbery), moving */
        randStick(&sx, &sy);
        randSeg(PAD_BUTTON_X, 0, 0, randRange(3, 8));
        randSeg(nextRand() % 2 ? PAD_BUTTON_X : 0, sx, sy, randRange(10, 70));
        if (nextRand() % 3 == 0) {
            randSeg(PAD_BUTTON_A, sx, sy, 3); /* Yoshi's flutter, a jump off */
        }
        randSeg(0, sx, sy, randRange(10, 40));
        break;
    case 5: /* Mario's paper modes (Y, on their panels) */
        randSeg(PAD_BUTTON_Y, 0, 0, randRange(3, 40));
        randStick(&sx, &sy);
        randSeg(0, sx, sy, randRange(20, 60));
        break;
    case 6: /* Z, L or R held a while */
        n = (s32)(nextRand() % 3);
        randStick(&sx, &sy);
        if (nextRand() % 2 == 0) {
            sx = sy = 0;
        }
        randSeg(n == 0 ? PAD_TRIGGER_Z : n == 1 ? PAD_TRIGGER_L : PAD_TRIGGER_R, sx, sy, randRange(5, 60));
        randSeg(0, 0, 0, randRange(5, 20));
        break;
    case 7: /* the camera */
        randSeg(0, 0, 0, randRange(10, 40));
        sRandSeg[0].cx = (s8)(nextRand() % 2 ? 127 : -127);
        sRandSeg[0].cy = (s8)((s32)(nextRand() % 255) - 127);
        break;
    case 8: /* nothing pressed */
        randSeg(0, 0, 0, randRange(10, 60));
        break;
    case 9: /* A mashed (a cutscene, a message, an action command) */
        n = randRange(5, 20);
        for (i = 0; i < n; i++) {
            randSeg(PAD_BUTTON_A, 0, 0, 2);
            randSeg(0, 0, 0, randRange(2, 6));
        }
        break;
    case 10:   /* the Start menu: tabs and rows, perhaps a choice, then B out */
    case 11: { /* a D-pad menu: items, partner swap, badges, Mario */
        static const u16 kDpad[] = {PAD_BUTTON_UP, PAD_BUTTON_DOWN, PAD_BUTTON_LEFT, PAD_BUTTON_RIGHT};
        static const u16 kMove[] = {PAD_BUTTON_UP, PAD_BUTTON_DOWN, PAD_BUTTON_LEFT, PAD_BUTTON_RIGHT, PAD_BUTTON_UP,
                                    PAD_BUTTON_DOWN, PAD_TRIGGER_L, PAD_TRIGGER_R, PAD_TRIGGER_Z};
        randSeg(k == 10 ? PAD_BUTTON_START : kDpad[nextRand() % 4], 0, 0, 3);
        randSeg(0, 0, 0, randRange(20, 40));
        n = randRange(1, 8);
        for (i = 0; i < n; i++) {
            const u32 m = nextRand() % 10;
            if (m < 7) {
                randSeg(kMove[nextRand() % (sizeof(kMove) / sizeof(kMove[0]))], 0, 0, 3);
            } else if (m < 9) {
                randSeg(0, 0, nextRand() % 2 ? 100 : -100, randRange(3, 12)); /* the stick through a list */
            } else {
                randSeg(PAD_BUTTON_A, 0, 0, 3); /* a choice: an item used, a partner out, a badge on */
            }
            randSeg(0, 0, 0, randRange(5, 20));
        }
        n = randRange(3, 6);
        for (i = 0; i < n; i++) {
            randSeg(PAD_BUTTON_B, 0, 0, 3);
            randSeg(0, 0, 0, randRange(8, 16));
        }
        break;
    }
    default: /* a running jump over something, then on */
        randStick(&sx, &sy);
        randSeg(0, sx, sy, randRange(10, 30));
        randSeg(PAD_BUTTON_A, sx, sy, randRange(10, 20));
        randSeg(0, sx, sy, randRange(10, 40));
        break;
    }
    sRandMuted = randSkipped(sRandAction);
    if (sRandLog < 0) {
        const char* v = getenv("TTYD_RANDOM_LOG");
        sRandLog = v != NULL && v[0] != '0';
    }
    if (sRandLog) {
        s32 len = 0;
        for (i = 0; i < sRandSegCount; i++) {
            len += sRandSeg[i].frames;
        }
        printf("[random] #%d frame %u: %s, %d frames%s\n", (int)sRandAction, (unsigned)sFrame, kActions[k].name,
               (int)len, sRandMuted ? " (skipped)" : "");
        fflush(stdout);
    }
    sRandAction++;
    sRandSegLeft = sRandSeg[0].frames;
}

static void randomStart(u32 seed) {
    sRand = seed;
    sRandSegCount = sRandSegCur = sRandSegLeft = 0;
    sRandAction = 0;
}

static void randomInput(PADStatus* out) {
    const RandSeg* g;
    while (sRandSegCur >= sRandSegCount || sRandSegLeft <= 0) {
        if (sRandSegCur < sRandSegCount && ++sRandSegCur < sRandSegCount) {
            sRandSegLeft = sRandSeg[sRandSegCur].frames;
        } else {
            randAction();
        }
    }
    g = &sRandSeg[sRandSegCur];
    sRandSegLeft--;
    memset(&sRandPad, 0, sizeof(sRandPad));
    if (!sRandMuted) {
        sRandPad.button = g->button;
        sRandPad.stickX = g->sx;
        sRandPad.stickY = g->sy;
        sRandPad.substickX = g->cx;
        sRandPad.substickY = g->cy;
    }
    *out = sRandPad;
    out->err = PAD_ERR_NONE;
    out->triggerLeft = (sRandPad.button & PAD_TRIGGER_L) ? 255 : 0;
    out->triggerRight = (sRandPad.button & PAD_TRIGGER_R) ? 255 : 0;
    out->analogA = (sRandPad.button & PAD_BUTTON_A) ? 255 : 0;
    out->analogB = (sRandPad.button & PAD_BUTTON_B) ? 255 : 0;
}

static s32 sWaitFrames = -1; /* frames spent in the current wait_seq / wait_map, -1: none */
static unsigned long long sWaitStartMs; /* ssNetMs() as the wait began (wait_peer's wall-clock floor) */

/* A wait's MAX run out: its frames, and online its time by the clock too (MAX at 60 a second). Online the other
   games set the pace of what a wait waits on (the host's room, a shared battle, everyone settled), and a fast
   paced headless game (TTYD_FAST, TTYD_SYNC_PACE 300: some 250 frames a second) ran its frames out in a few
   seconds of theirs (r62_mpfix6's "<here2", r51's "never linked") */
static int waitRanOut(s32 waitMax) {
    return sWaitFrames >= waitMax &&
           (!portStateSyncOn() || ssNetMs() - sWaitStartMs >= (unsigned long long)waitMax * 1000ull / 60ull);
}
static s32 sBattleFieldSince; /* battle's wait (-90): 1 + the wait's frame the field was first set up, 0 not */
/* the field's fights as they begin (applyScriptSteps): how many, the frame of the last; sBattlesTaken those a battle
 * step has had (its own, or one an enemy began first, sBattleOwn: that step then starts none) */
static u32 sBattleStarts, sBattleStartFrame, sBattlesTaken;
static BOOL sBattleWasIn, sBattleOwn;
static s32 sWalkFrames = -1; /* walk_to: frames spent, -1: none */
static s32 sWalkStuck, sWalkDetour, sWalkTries, sWalkScene;
/* walk_to: a map change ran during the walk (a door into the same map, e.g. las_08's looping corridor) */
static BOOL sWalkReload;
/* walk_to: a battle ran during the walk (walk_to npc after an enemy: it is gone after it) */
static BOOL sWalkBattle;
static BOOL sWalkItem; /* a walk_to X Z: an item picked up on the way (its "You got" text), not a scene of its end */
static u32 sWalkBattleStarts; /* sBattleStarts as the last walk_to began (wait_seq N MAX fought) */
static s32 sFightNpc = -1; /* fight: the enemy's index in the NPC table */
static Vec sWalkPrev;
static char sWalkMap[16];

/* talk_all / mobj_all: the item being run, -1 when none */
MapObjectWork* portMobjGetWork(void); /* mobjdrv.c */
EventEntry* mobjRunEvent(MapObjectEntry* entry, EvtWord* eventCode);
static s32 sSweepKind; /* 0 none, 1 talk, 2 mobj, 3 Goombella's Tattle */
static char sMapMusicArea[8]; /* map_music's place, "" none */
extern EvtWord kurio_msg_evt[]; /* party_kuribo.c: her field Tattle */
/* tattle_all: Goombella in use while her Tattle runs, as her ability has her (evt_party.c's use flag): without it the
 * game took the sweep's Tattle for a cutscene and slid the letterbox in, its top band over the bubble's first line,
 * g3t_tattles tattles_plus_field_trophy */
static void sweepTattleUse(int on) {
    static int sOn;
    PartyEntry* party = partyGetPtr(0);
    if (party != NULL && on) {
        sOn = !(party->flags & PARTY_FLAG_IS_BEING_USED);
        party->flags |= PARTY_FLAG_IS_BEING_USED;
    } else if (party != NULL && sOn) {
        party->flags &= ~PARTY_FLAG_IS_BEING_USED;
        sOn = 0;
    }
}
static s32 sSweepIndex, sSweepEvt, sSweepFrames, sSweepMax, sSweepDone;
static s32 sSweepOne = -1; /* talk NAME: only that NPC (its index), -1: every one */
static NpcEntry* sSweepNpc;
static char sSweepMap[32];

static Step sSteps[MAX_LINES];
static s32 sCount, sCur = -1, sLeft;
/* the script's step now (online co-op's follow lines, statesync_follow_pc.inc): its number from 1 and its text; 0
   and "" with no script running */
int portInputStepNow(const char** text) {
    if (sCur >= 0 && sCur < sCount) {
        if (text != NULL) {
            *text = sSteps[sCur].text;
        }
        return sCur + 1;
    }
    if (text != NULL) {
        *text = "";
    }
    return 0;
}
/* loop: the frame (sFrame) a looping script ends at ($TTYD_EXIT_FRAMES; 0 no loop yet), and that end come */
static u32 sLoopUntil;
static BOOL sLoopEnd;
static int sState = -1; /* -1 unread, 0 off, 1 loaded, 2 running, 3 ended */

/* --- playing through (0.6.0): a player keeps holding the controls through a move's end, and expects the game to
 * hand Mario back without being let go. through / release, expect control|motion|moved, watch --- */

/* through: the keys carried under every following step's own (throughApply) until release */
static struct {
    int on;
    u16 buttons;
    s8 stickX, stickY, substickX, substickY;
    u8 trigL, trigR;
} sThrough;
static s32 sLastHeld = -1; /* the last plain step that held anything (a bare `through` carries its keys) */
static s32 sCheckFrames = -1; /* expect control|motion|moved, watch: frames into the step, -1 none */
static Vec sCheckFrom;        /* expect moved: Mario's place as it began */
static s32 sCheckLost;        /* watch: frames in a row in the field with no control */
static s32 sCheckBusy;        /* watch: frames in a row of a busy motion (a jump, a hammer, a spin...) */
static s32 sCheckMotion;      /* watch: the motion last seen (its summary line) */
static BOOL sCheckStuck;      /* watch: said STUCK this step */
static char sCheckSeen[96];   /* watch: the motions it went through, in order */
int portFlowsMarioBusy(int motion); /* flows_pc.c: 0 at rest (standing, walking, running), 1 quick, 2 slow */

/* Mario under the player's own control, by the game's own state: the field (no battle, no map change), his keys
 * and control on (marioChkKey, marioChkCtrl), no forced move (a PM64 spin, a script's walk), no Start menu up.
 * why: what is missing when he is not */
static BOOL playerFree(const char** why) {
    extern BOOL winCheck(void); /* win_main.c: the Start menu open */
    const MarioWork* m = marioGetPtr();
    const char* w = NULL;
    if (gp == NULL || seqGetSeq() != SEQ_GAME) {
        w = "not in the field";
    } else if (gp->inBattle) {
        w = "a battle";
    } else if (m == NULL) {
        w = "no Mario";
    } else if (!marioChkKey()) {
        w = "his keys off";
    } else if (!marioChkCtrl()) {
        w = "his control off";
    } else if (m->flags & MARIO_FLAG_FORCED_MOVEMENT) {
        w = "a forced move (a spin, a script's walk)";
    } else if (winCheck()) {
        w = "the Start menu up";
    }
    if (why != NULL) {
        *why = w;
    }
    return w == NULL;
}

/* the ground Mario covered a frame over the last CHECK_PACE frames of a check (-1: not that many frames yet) */
#define CHECK_PACE 5
static float sCheckPace = -1.0f;

/* expect motion NAME: whether Mario's motion now is NAME. run and walk are at the run's or the walk's own speed, by
 * the ground he really covers (sCheckPace: 0.5.1's Spin Dash ended into the run's motion at the run's baseSpeed, yet
 * crawled, its forced stick left in place); spin is the PM64 Spin Dash (the run's motion, forced); rest is
 * standing, walking or running freely; a number is that motion id. -1: no such name */
static int motionIs(const char* name, const MarioWork* m) {
    const int id = (int)m->currMotionId;
    const BOOL forced = (m->flags & MARIO_FLAG_FORCED_MOVEMENT) != 0;
    if (isdigit((unsigned char)name[0])) {
        return id == atoi(name);
    }
    if (strcmp(name, "stand") == 0) {
        return id == MARIO_MOTION_STAY;
    }
    if (strcmp(name, "walk") == 0) {
        return id == MARIO_MOTION_WALK && !forced && sCheckPace >= 0.6f * marioGetWalkSpd();
    }
    if (strcmp(name, "run") == 0) {
        return id == MARIO_MOTION_DASH && !forced && sCheckPace >= 0.6f * marioGetDashSpd();
    }
    if (strcmp(name, "move") == 0) {
        return motionIs("walk", m) == 1 || motionIs("run", m) == 1;
    }
    if (strcmp(name, "rest") == 0) {
        return (id == MARIO_MOTION_STAY || id == MARIO_MOTION_WALK || id == MARIO_MOTION_DASH) && !forced;
    }
    if (strcmp(name, "spin") == 0) {
        return id == MARIO_MOTION_DASH && forced;
    }
    if (strcmp(name, "jump") == 0 || strcmp(name, "air") == 0) {
        const BOOL jump = id == MARIO_MOTION_JUMP || id == MARIO_MOTION_JUMP_NPC || id == MARIO_MOTION_JUMP_SW ||
                          id == MARIO_MOTION_JUMP_STAND || id == MARIO_MOTION_JUMP_2 || id == MARIO_MOTION_JUMP_3 ||
                          id == MARIO_MOTION_JUMP_SMALL;
        return jump || (name[0] == 'a' && (id == MARIO_MOTION_FALL || id == MARIO_MOTION_FALL_2));
    }
    if (strcmp(name, "fall") == 0) {
        return id == MARIO_MOTION_FALL || id == MARIO_MOTION_FALL_2;
    }
    if (strcmp(name, "land") == 0) {
        return id == MARIO_MOTION_LAND;
    }
    if (strcmp(name, "hammer") == 0) {
        return id == MARIO_MOTION_HAMMER || id == MARIO_MOTION_HAMMER_2;
    }
    if (strcmp(name, "spinjump") == 0) {
        return id == MARIO_MOTION_HIP || id == MARIO_MOTION_HIP_2;
    }
    if (strcmp(name, "spring") == 0) {
        return id == MARIO_MOTION_JABARA;
    }
    if (strcmp(name, "paper") == 0) {
        return id == MARIO_MOTION_SLIT;
    }
    if (strcmp(name, "tube") == 0) {
        return id == MARIO_MOTION_ROLL;
    }
    if (strcmp(name, "plane") == 0) {
        return id == MARIO_MOTION_PLANE;
    }
    if (strcmp(name, "boat") == 0) {
        return id == MARIO_MOTION_SHIP;
    }
    if (strcmp(name, "yoshi") == 0) {
        return id == MARIO_MOTION_YOSHI;
    }
    if (strcmp(name, "swim") == 0) {
        return id == MARIO_MOTION_KPA_SWIM;
    }
    if (strcmp(name, "partner") == 0) {
        return id == MARIO_MOTION_PARTY_USE;
    }
    return -1;
}

/* Mario's state for a check's line */
static void checkState(char* out, size_t size) {
    const MarioWork* m = marioGetPtr();
    const char* why = NULL;
    const BOOL have = playerFree(&why);
    if (m == NULL) {
        snprintf(out, size, "no Mario");
        return;
    }
    snprintf(out, size, "motion %d, speed %.2f, pace %.2f a frame (walk %.2f, run %.2f), at %.0f %.0f %.0f, %s%s, "
             "map '%s'", (int)m->currMotionId, m->baseSpeed, sCheckPace, marioGetWalkSpd(), marioGetDashSpd(),
             m->position.x, m->position.y,
             m->position.z, have ? "control" : "no control: ", have ? "" : why, gp != NULL ? gp->currentMapName : "");
}

/* through: what it carries laid under this frame's own input (a step's own stick wins where it has one; buttons
 * and triggers add). Not under a dev step (the devices own controller 1), random play or a talk_all / mobj_all
 * sweep. Under walk_to's own walking only its buttons (Koops's shell held out on X while Mario walks away: las_20's
 * and las_22's timed bridges); the stick and triggers are the walk's */
static void throughApply(PADStatus* pad) {
    const Step* s = sCur >= 0 && sCur < sCount ? &sSteps[sCur] : NULL;
    if (!sThrough.on || sState != 2 || s == NULL || s->frames == -40 || (s->frames > 0 && s->seed != 0) ||
        sSweepKind != 0) {
        return;
    }
    if (sWalkFrames >= 0) {
        pad[0].button |= sThrough.buttons;
        if (pad[0].button & PAD_BUTTON_A) {
            pad[0].analogA = 255;
        }
        return;
    }
    pad[0].err = PAD_ERR_NONE;
    pad[0].button |= sThrough.buttons;
    if (pad[0].stickX == 0 && pad[0].stickY == 0) {
        pad[0].stickX = sThrough.stickX;
        pad[0].stickY = sThrough.stickY;
    }
    if (pad[0].substickX == 0 && pad[0].substickY == 0) {
        pad[0].substickX = sThrough.substickX;
        pad[0].substickY = sThrough.substickY;
    }
    if (sThrough.trigL > pad[0].triggerLeft) {
        pad[0].triggerLeft = sThrough.trigL;
    }
    if (sThrough.trigR > pad[0].triggerRight) {
        pad[0].triggerRight = sThrough.trigR;
    }
    if (pad[0].button & PAD_BUTTON_A) {
        pad[0].analogA = 255;
    }
    if (pad[0].button & PAD_BUTTON_B) {
        pad[0].analogB = 255;
    }
}

/* expect control|motion|moved, watch: one frame of the step under way (sCheckFrames >= 0). TRUE while it goes on
 * (this frame's input is nothing but what `through` carries), FALSE once it is over (the next step this frame) */
static BOOL checkFrame(PADStatus* pad) {
    const Step* w = &sSteps[sCur];
    const MarioWork* m = marioGetPtr();
    char state[256];
    BOOL done = FALSE, ok = FALSE;
    static Vec sRing[CHECK_PACE + 1]; /* his place each frame, the last CHECK_PACE + 1 (sCheckPace) */
    memset(&pad[0], 0, sizeof(pad[0]));
    pad[0].err = PAD_ERR_NONE;
    if (sCheckFrames == 0) {
        sCheckFrom = m != NULL ? m->position : sCheckFrom;
        sCheckLost = sCheckBusy = 0;
        sCheckMotion = m != NULL ? (int)m->currMotionId : -1;
        sCheckStuck = FALSE;
        snprintf(sCheckSeen, sizeof(sCheckSeen), "%d", (int)sCheckMotion);
    }
    sCheckPace = -1.0f;
    if (m != NULL) {
        sRing[sCheckFrames % (CHECK_PACE + 1)] = m->position;
        if (sCheckFrames >= CHECK_PACE) {
            const Vec* was = &sRing[(sCheckFrames - CHECK_PACE) % (CHECK_PACE + 1)];
            sCheckPace = hypotf(m->position.x - was->x, m->position.z - was->z) / (float)CHECK_PACE;
        }
    }
    if (w->frames == -82) {
        ok = playerFree(NULL);
        done = ok || sCheckFrames >= w->waitMax;
        if (done) {
            checkState(state, sizeof(state));
            if (ok) {
                printf("[input] frame %u: expect control: back after %d frames (%s)\n", (unsigned)sFrame,
                       (int)sCheckFrames, state);
            } else {
                printf("[input] FAIL: expect control: not back within %d frames, the controls held (%s)\n",
                       (int)w->waitMax, state);
            }
        }
    } else if (w->frames == -83) {
        const BOOL negate = strncmp(w->name, "not:", 4) == 0;
        const char* name = negate ? w->name + 4 : w->name;
        const int is = m != NULL ? motionIs(name, m) : 0;
        if (is < 0) {
            printf("[input] FAIL: expect motion %s: no such motion (stand walk run move rest spin jump fall air land "
                   "hammer spinjump spring paper tube plane boat yoshi swim partner, or a number)\n", w->name);
            done = TRUE;
        } else if (negate) {
            done = is == 1 || sCheckFrames >= w->waitMax;
            ok = is != 1;
        } else {
            done = is == 1 || sCheckFrames >= w->waitMax;
            ok = is == 1;
        }
        if (done && is >= 0) {
            checkState(state, sizeof(state));
            if (ok) {
                printf("[input] frame %u: expect motion %s: ok after %d frames (%s)\n", (unsigned)sFrame, w->name,
                       (int)sCheckFrames, state);
            } else {
                printf("[input] FAIL: expect motion %s: %s within %d frames (%s)\n", w->name,
                       negate ? "it was" : "not", (int)w->waitMax, state);
            }
        }
    } else if (w->frames == -85) {
        const float want = (float)atof(w->name);
        const float dx = m != NULL ? m->position.x - sCheckFrom.x : 0.0f;
        const float dz = m != NULL ? m->position.z - sCheckFrom.z : 0.0f;
        const float d = sqrtf(dx * dx + dz * dz);
        ok = d >= want;
        done = ok || sCheckFrames >= w->waitMax;
        if (done) {
            checkState(state, sizeof(state));
            if (ok) {
                printf("[input] frame %u: expect moved %s: %.0f units in %d frames (%s)\n", (unsigned)sFrame, w->name,
                       d, (int)sCheckFrames, state);
            } else {
                printf("[input] FAIL: expect moved %s: only %.0f units in %d frames, the controls held (%s)\n",
                       w->name, d, (int)w->waitMax, state);
            }
        }
    } else {
        /* watch N LIMIT */
        const int limit = atoi(w->name) > 0 ? atoi(w->name) : 90;
        const char* why = NULL;
        const BOOL have = playerFree(&why);
        /* where control is the player's to have (the field, no battle, no Start menu, no scene: his keys on) */
        const BOOL counts = gp != NULL && seqGetSeq() == SEQ_GAME && !gp->inBattle && m != NULL;
        if (m != NULL && (int)m->currMotionId != sCheckMotion) {
            const size_t len = strlen(sCheckSeen);
            sCheckMotion = (int)m->currMotionId;
            if (len + 8 < sizeof(sCheckSeen)) {
                snprintf(sCheckSeen + len, sizeof(sCheckSeen) - len, ">%d", (int)sCheckMotion);
            }
        }
        if (counts) {
            const int busy = (m->flags & MARIO_FLAG_FORCED_MOVEMENT) && m->currMotionId == MARIO_MOTION_DASH
                                 ? 1 /* (a spin: forced, in the run's motion) */
                                 : portFlowsMarioBusy((int)m->currMotionId);
            sCheckBusy = busy != 0 ? sCheckBusy + 1 : 0;
            sCheckLost = !have && marioChkKey() ? sCheckLost + 1 : 0; /* (a scene's keys off: not the move's) */
            if (!sCheckStuck && sCheckBusy > (busy == 1 ? limit : limit * 6)) {
                checkState(state, sizeof(state));
                printf("[input] STUCK: watch: motion %d for %d frames, the controls held (%s)\n", (int)m->currMotionId,
                       (int)sCheckBusy, state);
                sCheckStuck = TRUE;
            } else if (!sCheckStuck && sCheckLost > limit) {
                checkState(state, sizeof(state));
                printf("[input] STUCK: watch: %d frames in the field with no control, the controls held (%s)\n",
                       (int)sCheckLost, state);
                sCheckStuck = TRUE;
            } else if (!sCheckStuck && (m->position.x != m->position.x || m->position.y != m->position.y ||
                                        m->position.z != m->position.z || m->position.y < -2000.0f)) {
                checkState(state, sizeof(state));
                printf("[input] STUCK: watch: Mario's place lost (%s)\n", state);
                sCheckStuck = TRUE;
            }
        }
        done = sCheckFrames >= w->waitMax;
        if (done) {
            checkState(state, sizeof(state));
            printf("[input] frame %u: watch %d: %s; motions %s (%s)\n", (unsigned)sFrame, (int)w->waitMax,
                   sCheckStuck ? "STUCK said" : "ok", sCheckSeen, state);
        }
    }
    if (done) {
        fflush(stdout);
        sCheckFrames = -1;
        return FALSE;
    }
    sCheckFrames++;
    return TRUE;
}

static BOOL parseKeys(Step* s, char* keys) {
    char* k;
    for (k = strtok(keys, "+"); k != NULL; k = strtok(NULL, "+")) {
        static const struct { const char* name; u16 button; s8 sx, sy, cx, cy; u8 l, r; } kKeys[] = {
            {"a", PAD_BUTTON_A}, {"b", PAD_BUTTON_B}, {"x", PAD_BUTTON_X}, {"y", PAD_BUTTON_Y},
            {"z", PAD_TRIGGER_Z}, {"l", PAD_TRIGGER_L, 0, 0, 0, 0, 255, 0}, {"r", PAD_TRIGGER_R, 0, 0, 0, 0, 0, 255},
            {"start", PAD_BUTTON_START},
            {"left", 0, -127, 0}, {"right", 0, 127, 0}, {"up", 0, 0, 127}, {"down", 0, 0, -127},
            {"dleft", PAD_BUTTON_LEFT}, {"dright", PAD_BUTTON_RIGHT}, {"dup", PAD_BUTTON_UP},
            {"ddown", PAD_BUTTON_DOWN},
            {"cleft", 0, 0, 0, -127, 0}, {"cright", 0, 0, 0, 127, 0}, {"cup", 0, 0, 0, 0, 127},
            {"cdown", 0, 0, 0, 0, -127},
            {"none", 0}, /* (press_until_story none N: a wait for the story, nothing pressed) */
        };
        size_t i;
        for (i = 0; i < sizeof(kKeys) / sizeof(kKeys[0]); i++) {
            if (strcmp(k, kKeys[i].name) == 0) {
                s->buttons |= kKeys[i].button;
                if (kKeys[i].sx) s->stickX = kKeys[i].sx;
                if (kKeys[i].sy) s->stickY = kKeys[i].sy;
                if (kKeys[i].cx) s->substickX = kKeys[i].cx;
                if (kKeys[i].cy) s->substickY = kKeys[i].cy;
                if (kKeys[i].l) s->trigL = kKeys[i].l;
                if (kKeys[i].r) s->trigR = kKeys[i].r;
                break;
            }
        }
        if (i == sizeof(kKeys) / sizeof(kKeys[0])) {
            return FALSE;
        }
    }
    return TRUE;
}

/* port/src/aurora/savestate_aurora.c defines it; the headless build has no save states */
__attribute__((weak)) void portSaveStateRequest(int slot, int load) {
    (void)slot;
    (void)load;
}

/* port/src/aurora/resume_aurora.c: quick resume's snapshot written and Continued, as the launcher's Continue
   (tests); the headless build has no quick resume */
__attribute__((weak)) void portResumeContinueTest(void) {
}

/* port/src/aurora/rewind_aurora.c: the Rewind control held for frames (tests) */
__attribute__((weak)) void portRewindTest(int frames) {
    (void)frames;
}

/* One whole line of the script, however long (a long comment, a malformed
 * line): the first size-1 characters, the rest read past. A line cut by
 * fgets used to come back as more lines, each "cannot parse". */
static BOOL readLine(FILE* f, char* line, int size) {
    int len;
    if (fgets(line, size, f) == NULL) {
        return FALSE;
    }
    len = (int)strlen(line);
    if (len > 0 && line[len - 1] != '\n') {
        int c;
        while ((c = fgetc(f)) != EOF && c != '\n') {
        }
    }
    return TRUE;
}

/* A test script that cannot run: quit at once, as the other test exits do
 * (_Exit, no teardown). exit() ran the C++ static destructors while Aurora's
 * threads were still up, and the pipeline cache's writer thread, still
 * joinable, aborted the game (std::terminate) instead of exit code 2. */
__attribute__((noreturn)) static void loadFail(void) {
    fflush(stdout);
    fflush(stderr);
    portTestExit(2);
}

static void load(const char* path) {
    FILE* f = portFopen(path, "r");
    char line[512];
    int n = 0;
    if (f == NULL) {
        fprintf(stderr, "TTYD_INPUT: cannot open %s\n", path);
        loadFail();
    }
    while (sCount < MAX_LINES - 1 && readLine(f, line, sizeof(line))) {
        char cmd[32] = "", a1[64] = "", a2[64] = "", a3[16] = "", a4[32] = "";
        char* hash = strchr(line, '#');
        Step* s = &sSteps[sCount];
        n++;
        if (hash) *hash = '\0';
        if (strncmp(line, "shadow ", 7) == 0) {
            /* shadow STEP: the step in $TTYD_INPUT_SHADOW games only (online tests: the other
             * players' own mouse in a menu, tap, hover, back, wheel: no frames of their own, so the
             * script's timing is the same in every game) */
            static int sShadowLoad = -1;
            if (sShadowLoad < 0) {
                sShadowLoad = getenv("TTYD_INPUT_SHADOW") != NULL;
            }
            if (!sShadowLoad) {
                continue;
            }
            memmove(line, line + 7, strlen(line + 7) + 1);
        }
        if (strncmp(line, "hands ", 6) == 0 || strncmp(line, "nohands ", 8) == 0) {
            /* hands STEP / nohands STEP: STEP only in a run with $TTYD_HANDS (the battles fought for real:
             * a boss fight's pictures, its longer waits) or only without it (the god chain's own crutches) */
            const int forHands = line[0] == 'h';
            const char* hv = getenv("TTYD_HANDS");
            const int handsOn = hv != NULL && atoi(hv) != 0;
            if (forHands != handsOn) {
                continue;
            }
            memmove(line, line + (forHands ? 6 : 8), strlen(line + (forHands ? 6 : 8)) + 1);
        }
        char onMap[16] = "";
        if (strncmp(line, "on_map ", 7) == 0) {
            /* on_map NAME STEP: STEP only if NAME is the map when it comes up (a way that a battle on it can
             * leave unfinished: the steps to finish it, passed over once the walk got there) */
            int used = 0;
            if (sscanf(line + 7, "%15s %n", onMap, &used) < 1 || used == 0) {
                goto bad;
            }
            memmove(line, line + 7 + used, strlen(line + 7 + used) + 1);
        }
        char unless[24] = "";
        if (strncmp(line, "unless ", 7) == 0) {
            /* unless COND; STEP: STEP passed over when COND (flows_pc.c's checks) holds as it comes up (a game's
             * presses skipped once it is over: "unless cards over; press a") */
            const char* semi = strchr(line, ';');
            const char* rest;
            if (semi == NULL || semi - (line + 7) <= 0 || semi - (line + 7) >= (int)sizeof(unless)) {
                goto bad;
            }
            snprintf(unless, sizeof(unless), "%.*s", (int)(semi - (line + 7)), line + 7);
            for (rest = semi + 1; *rest == ' ' || *rest == '\t'; rest++) {
            }
            memmove(line, rest, strlen(rest) + 1);
        }
        if (sscanf(line, "%31s %63s %63s %15s %31s", cmd, a1, a2, a3, a4) < 1) {
            continue;
        }
        memset(s, 0, sizeof(*s));
        snprintf(s->onMap, sizeof(s->onMap), "%s", onMap);
        snprintf(s->unless, sizeof(s->unless), "%s", unless);
        snprintf(s->text, sizeof(s->text), "%s %s %s %s %s", cmd, a1, a2, a3, a4);
        if (strcmp(cmd, "ui_click") == 0 && a1[0]) {
            /* ui_click ITEM: a settings page button pressed, as a click does (port/include/port/ui_click.h) */
            const char* rest = strstr(line, "ui_click") + 8;
            while (*rest == ' ' || *rest == '\t') {
                rest++;
            }
            s->frames = -13;
            snprintf(s->name, sizeof(s->name), "ui:%s", rest);
        } else if (strcmp(cmd, "wait") == 0) {
            s->frames = atoi(a1);
        } else if (strcmp(cmd, "dev") == 0) {
            /* dev ...: a device flow's step (flows_pc.c), controller 1 left to the devices meanwhile */
            const char* rest = strstr(line, "dev") + 3;
            while (*rest == ' ' || *rest == '\t') {
                rest++;
            }
            s->frames = -40;
            snprintf(s->name, sizeof(s->name), "%.*s", (int)strcspn(rest, "\r\n"), rest);
        } else if (strcmp(cmd, "hold") == 0) {
            s->frames = atoi(a2);
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "press") == 0) {
            Step* rel = &sSteps[sCount + 1];
            s->frames = 2;
            if (!parseKeys(s, a1)) goto bad;
            memset(rel, 0, sizeof(*rel));
            snprintf(rel->text, sizeof(rel->text), "(release)");
            rel->frames = 2;
            sCount++;
        } else if (strcmp(cmd, "stick") == 0) {
            /* stick X Y N [KEYS]: KEYS' buttons held too (a running jump: stick 127 0 20 a) */
            if (a4[0] && !parseKeys(s, a4)) goto bad;
            s->stickX = (s8)atoi(a1);
            s->stickY = (s8)atoi(a2);
            s->frames = atoi(a3);
        } else if (strcmp(cmd, "shot") == 0) {
            s->frames = -1;
            snprintf(s->name, sizeof(s->name), "%s", a1);
        } else if ((strcmp(cmd, "until") == 0 && a1[0]) || (strcmp(cmd, "press_until_holds") == 0 && a2[0])) {
            /* until COND [MAX]: no input until COND holds (flows_pc.c's checks); a number at the end is MAX.
             * press_until_holds KEYS COND [MAX]: the same, KEYS pressed every 30 frames meanwhile (the script's
             * controller walking to what a check names: "press_until_holds right cards playable=0 300") */
            const int keyed = cmd[0] == 'p';
            const char* rest = strstr(line, cmd) + strlen(cmd);
            char* sp;
            while (*rest == ' ' || *rest == '\t') {
                rest++;
            }
            if (keyed) {
                rest += strcspn(rest, " \t"); /* (past KEYS) */
                while (*rest == ' ' || *rest == '\t') {
                    rest++;
                }
                if (!parseKeys(s, a1)) goto bad;
            }
            s->frames = -94;
            snprintf(s->name, sizeof(s->name), "%.*s", (int)strcspn(rest, "\r\n#"), rest);
            for (sp = s->name + strlen(s->name); sp > s->name && (sp[-1] == ' ' || sp[-1] == '\t');) {
                *--sp = '\0';
            }
            s->waitMax = 3600;
            sp = strrchr(s->name, ' ');
            if (sp != NULL && atoi(sp + 1) > 0 && strspn(sp + 1, "0123456789") == strlen(sp + 1)) {
                /* (not a count the check itself takes: lan rooms N, partner N, players N, port P) */
                const char* prev = sp;
                while (prev > s->name && prev[-1] != ' ') {
                    prev--;
                }
                if (!((sp - prev == 5 && strncmp(prev, "rooms", 5) == 0) ||
                      (sp - prev == 7 && strncmp(prev, "partner", 7) == 0) ||
                      (sp - prev == 7 && strncmp(prev, "players", 7) == 0) ||
                      (sp - prev == 4 && strncmp(prev, "port", 4) == 0))) {
                    s->waitMax = atoi(sp + 1);
                    *sp = '\0';
                }
            }
        } else if (strcmp(cmd, "setting") == 0) {
            s->frames = -41;
            snprintf(s->name, sizeof(s->name), "%s %s", a1, a2);
        } else if (strcmp(cmd, "battle") == 0) {
            /* first a wait (-90) for the field to be set up: the room in, Mario posed, his control back (or 120
             * frames of that without it: a scene's battle), at most 600, never a failure. r40's gm_bandit gave
             * battle 12 five frames after jon_00's name came up: the floor's script was still setting its enemy
             * up (its own setup overwrote the entry) and Mario had no pose yet, so the fight's way back crashed
             * in mot_stay. Then the battle itself */
            Step* b = &sSteps[sCount + 1];
            memset(b, 0, sizeof(*b));
            snprintf(b->text, sizeof(b->text), "%s", s->text);
            snprintf(b->onMap, sizeof(b->onMap), "%s", s->onMap);
            snprintf(b->unless, sizeof(b->unless), "%s", s->unless);
            s->frames = -90;
            s->waitMax = 600;
            snprintf(s->text, sizeof(s->text), "battle: the field set up");
            b->frames = -3;
            /* optional: an entry of the area's table; "battle N foe" gives it to the nearest enemy NPC */
            snprintf(b->name, sizeof(b->name), "%s%s", a1, strcmp(a2, "foe") == 0 ? " foe" : "");
            sCount++;
        } else if (strcmp(cmd, "wait_seq") == 0 || strcmp(cmd, "wait_map") == 0) {
            s->frames = cmd[5] == 's' ? -5 : -6;
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->waitMax = a2[0] ? atoi(a2) : 3600;
            s->fought = strcmp(a3, "fought") == 0; /* (wait_seq N MAX fought) */
        } else if (strcmp(cmd, "press_until_seq") == 0 || strcmp(cmd, "press_until_map") == 0) {
            /* a wait_seq / wait_map that also presses KEYS every 30 frames */
            s->frames = strcmp(cmd, "press_until_seq") == 0 ? -5 : -6;
            snprintf(s->name, sizeof(s->name), "%s", a2);
            s->waitMax = a3[0] ? atoi(a3) : 3600;
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "wait_flag") == 0) {
            /* wait_flag FLAG MAP [MAX]: until the flag is set or MAP is the map */
            if (!a1[0] || !a2[0]) goto bad;
            s->frames = -45;
            snprintf(s->name, sizeof(s->name), "%s %s", a1, a2);
            s->waitMax = a3[0] ? atoi(a3) : 3600;
        } else if (strcmp(cmd, "swap_to") == 0 && a1[0]) {
            /* swap_to N [MAX]: the quick swap pressed until partner N is out */
            s->frames = -91;
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->waitMax = a2[0] ? atoi(a2) : 600;
        } else if (strcmp(cmd, "wait_lswf") == 0 && a2[0]) {
            /* wait_lswf N V [MAX]: no input until the area's flag LSWF N is V (0 or 1) */
            s->frames = -47;
            snprintf(s->name, sizeof(s->name), "%s %s", a1, a2);
            s->waitMax = a3[0] ? atoi(a3) : 3600;
        } else if (strcmp(cmd, "press_until_lswf") == 0 && a3[0]) {
            /* press_until_lswf KEYS N V [MAX]: a wait_lswf that also presses KEYS every 30 frames (aji_06's pours:
             * A until LSWF 7, the pour taken, is set; it ends the frame it is, so no second press) */
            s->frames = -47;
            snprintf(s->name, sizeof(s->name), "%s %s", a2, a3);
            s->waitMax = a4[0] ? atoi(a4) : 3600;
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "wait_battle") == 0) {
            /* wait_battle N: no input for N frames, or until no battle is up; never fails (a long fight's
             * stills, a shot every N frames while it lasts) */
            s->frames = -46;
            s->waitMax = a1[0] ? atoi(a1) : 600;
        } else if (strcmp(cmd, "wait_command") == 0) {
            /* wait_command mario|partner|any [MAX]: no input until that one's battle command menu takes input */
            s->frames = -42;
            snprintf(s->name, sizeof(s->name), "%s", a1[0] ? a1 : "any");
            s->waitMax = a2[0] ? atoi(a2) : 3600;
        } else if (strcmp(cmd, "save") == 0) {
            /* save: the open file, here and now, as a Save Block does
             * (cardWrite); waits until the card is done. A checkpoint: a later
             * run resumes with load_file.txt */
            s->frames = -10;
            s->waitMax = a1[0] ? atoi(a1) : 1200;
        } else if (strcmp(cmd, "wait_hit") == 0) {
            /* wait_hit HIT x|y|z >=|<= V: no input until hit object HIT's centre is
             * there (a moving platform come alongside), at most 3600 frames */
            const char* rest = strstr(line, "wait_hit") + 8;
            while (*rest == ' ' || *rest == '\t') {
                rest++;
            }
            s->frames = -27;
            snprintf(s->name, sizeof(s->name), "%s", rest);
            s->name[strcspn(s->name, "#\r\n")] = '\0';
            s->waitMax = 3600;
        } else if (strcmp(cmd, "wait_npc") == 0 && a4[0]) {
            /* wait_npc NAME|any x|y|z >=|<= V: wait_hit's step, an NPC's position for the hit's centre */
            s->frames = -27;
            snprintf(s->name, sizeof(s->name), "npc:%s %s %s %s", a1, a2, a3, a4);
            s->waitMax = 3600;
        } else if (strcmp(cmd, "wait_bindings") == 0) {
            s->frames = -31;
            s->waitMax = a1[0] ? atoi(a1) : 3600;
        } else if (strcmp(cmd, "wait_peer") == 0 && a1[0]) {
            /* wait_peer WHAT [MAX]: no input until another game shows WHAT (portStateSyncPeerShows) */
            s->frames = -29;
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->waitMax = a2[0] ? atoi(a2) : 3600;
        } else if (strcmp(cmd, "wait_punies") == 0 && a1[0]) {
            /* wait_punies N [MAX]: no input until N Punies follow Mario, or MAX frames */
            s->frames = -76;
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->waitMax = a2[0] ? atoi(a2) : 1800;
        } else if (strcmp(cmd, "dance") == 0) {
            /* dance [MAX] [for]: Peach's waltz, each prompt's button pressed (for: MAX frames of it, then on) */
            s->frames = -77;
            s->waitMax = a1[0] ? atoi(a1) : 6000;
            s->seed = strcmp(a2, "for") == 0;
        } else if (strcmp(cmd, "glide_to") == 0 && a1[0]) {
            /* glide_to X [MAX] [far [END]]: Plane Mode's glide carried to X, then dropped out of */
            s->frames = -78;
            snprintf(s->name, sizeof(s->name), "%s %s", a1, a4); /* (atof reads X; far's END after it) */
            s->waitMax = a2[0] ? atoi(a2) : 900;
            s->seed = strcmp(a3, "far") == 0; /* far: the nose held up under a line to (X, END) */
        } else if (strcmp(cmd, "jump_to") == 0 && a2[0]) {
            /* jump_to X Z [MAX]: one jump (on Yoshi: a flutter) to that point, the stick let go over it */
            s->frames = -80;
            snprintf(s->name, sizeof(s->name), "%s %s", a1, a2);
            s->waitMax = a3[0] ? atoi(a3) : 150;
        } else if (strcmp(cmd, "run_jump") == 0 && a1[0]) {
            /* run_jump X1 [X2 X3 X4]: running jumps along x, one at each X, the stick never let go */
            s->frames = -79;
            snprintf(s->name, sizeof(s->name), "%s %s %s %s", a1, a2, a3, a4);
            s->waitMax = 900;
        } else if (strcmp(cmd, "wait_y") == 0) {
            /* wait_y Y [MAX]: no input until Mario is at height Y or above (a lift) */
            s->frames = -26;
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->waitMax = a2[0] ? atoi(a2) : 3600;
        } else if (strcmp(cmd, "wait_choice") == 0) {
            /* wait_choice [MAX]: no input until a choice takes keys */
            s->frames = -44;
            s->waitMax = a1[0] ? atoi(a1) : 3600;
        } else if (strcmp(cmd, "press_until_choice") == 0 && a1[0]) {
            /* press_until_choice KEYS [MAX]: KEYS every 30 frames (the talk's messages) until a choice takes keys
             * (its own code: met as wait_choice's -44) */
            s->frames = -88;
            s->waitMax = a2[0] ? atoi(a2) : 3600;
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "wait_crowd") == 0 && a1[0]) {
            /* wait_crowd N [MAX]: no input until N of the stream chat's commands have been taken in all (Crowd
             * Control, port/crowd.h: a chat comes on the wall clock, so a held battle waits for it), at most MAX
             * frames (default 60000) */
            s->frames = -73; /* (apart from wait_battle's -46) */
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->waitMax = a2[0] ? atoi(a2) : 60000;
        } else if (strcmp(cmd, "wait_duo") == 0) {
            /* wait_duo [N] [MAX]: no input until N duo moves have ended this run */
            s->frames = -123; /* (-94 is until's) */
            snprintf(s->name, sizeof(s->name), "%s", a1[0] ? a1 : "1");
            s->waitMax = a2[0] ? atoi(a2) : 3000;
        } else if (strcmp(cmd, "wait_bros") == 0) {
            /* wait_bros [N] [MAX]: no input until N Bros. Attacks (default 1) have ended this run */
            s->frames = -93;
            snprintf(s->name, sizeof(s->name), "%s", a1[0] ? a1 : "1");
            s->waitMax = a2[0] ? atoi(a2) : 3000;
        } else if (strcmp(cmd, "wait_vfx") == 0 && a1[0]) {
            /* wait_vfx NAME [MAX]: no input until effect NAME was drawn showing something */
            s->frames = -30;
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->waitMax = a2[0] ? atoi(a2) : 600;
        } else if (strcmp(cmd, "press_until_story") == 0) {
            /* press KEYS every 30 frames until the story (GSW 0) reaches N */
            s->frames = -11;
            snprintf(s->name, sizeof(s->name), "%s", a2);
            s->waitMax = a3[0] ? atoi(a3) : 3600;
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "press_until_menu") == 0) {
            /* press KEYS every 30 frames until the Start menu is open (-75, apart from the other areas' steps) */
            s->frames = -75;
            s->waitMax = a2[0] ? atoi(a2) : 600;
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "press_until_tab") == 0 && a2[0]) {
            /* press KEYS every 30 frames until the Start menu's tabs have the cursor on tab ID (settings, modes,
             * online, wardrobe or its number): by name, not a count of presses (the tabs before Settings come with
             * the story: a file at 405 has eight, an early one fewer). wardrobe: the Mario tab, the Wardrobe asked
             * for there (INPUT_TAB_WARDROBE, where the wait is met) */
            s->frames = -92;
            snprintf(s->name, sizeof(s->name), "%d",
                     strcmp(a2, "settings") == 0   ? 5
                     : strcmp(a2, "modes") == 0    ? PORT_PAUSE_MODES_TAB
                     : strcmp(a2, "wardrobe") == 0 ? INPUT_TAB_WARDROBE
                     : strcmp(a2, "online") == 0   ? 7
                     : strcmp(a2, "journal") == 0  ? 4 /* (as wait_tab's: unnamed, atoi gave 0, Mario's tab) */
                     : strcmp(a2, "badges") == 0   ? 3
                                                   : atoi(a2)); /* (port/pause_settings.h's PORT_PAUSE_*_TAB) */
            s->waitMax = a3[0] ? atoi(a3) : 600;
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "press_until_journal_map") == 0) {
            /* press KEYS every 30 frames until the Journal's world map page is up (src/window/win_log.c state 10) */
            s->frames = -96;
            s->waitMax = a2[0] ? atoi(a2) : 600;
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "wait_journal_map") == 0) {
            /* no input until the Journal's map is drawn and its panel in place; AREA: the cursor on that place */
            s->frames = -97;
            snprintf(s->name, sizeof(s->name), "%s", a1[0] && strcmp(a1, "-") != 0 ? a1 : "");
            s->waitMax = a2[0] ? atoi(a2) : 600;
        } else if (strcmp(cmd, "press_until_log") == 0 && a2[0]) {
            /* press KEYS every 30 frames until the Journal's list has the cursor on entry ENTRY (by name: map,
             * stars, badges, recipes, tattle, photos, stats, tracker, pm64, quests, recap, scrapbook, cards, notes;
             * or its id, win_log.c's winLogAddMenu): an entry by name, whatever the file's entries before it. The
             * names are the ids of before 0.6.0 (kEntries' order); a book that is a part of another now is looked
             * for as the book that holds it, where the wait is met (-120). progress: the Scrapbook's entry, the
             * Progress book; records: the Stats' */
            static const char* const kEntries[] = {"map",   "stars",   "badges", "recipes", "tattle",
                                                   "photos", "stats",  "tracker", "pm64",   "quests",
                                                   "recap", "scrapbook", "cards", "notes"};
            int id = atoi(a2), k;
            for (k = 0; k < (int)(sizeof(kEntries) / sizeof(kEntries[0])); k++) {
                if (strcmp(a2, kEntries[k]) == 0) {
                    id = k;
                }
            }
            if (strcmp(a2, "progress") == 0) {
                id = 11;
            } else if (strcmp(a2, "records") == 0) {
                id = 6;
            }
            s->frames = -120;
            snprintf(s->name, sizeof(s->name), "%d", id);
            s->waitMax = a3[0] ? atoi(a3) : 600;
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "wait_live") == 0) {
            /* wait_live [MAX]: no input until the field is on screen, its fades done (port/screen_live.h) */
            s->frames = -127;
            s->waitMax = a1[0] ? atoi(a1) : 1800;
        } else if (strcmp(cmd, "wait_page") == 0) {
            /* wait_page [MAX]: no input until one of Paper Cut's pages is up in the Start menu (a page over a tab,
             * port/pause_forms.h, or one of the Journal's books: Photos, Stats, Tracker, PM64, Quests, Scrapbook,
             * Tattle card players), as wait_seq (default MAX 300): a shot as soon as it shows, no fixed wait */
            s->frames = -121;
            s->waitMax = a1[0] ? atoi(a1) : 300;
        } else if (strcmp(cmd, "wait_tab") == 0 && a1[0]) {
            /* wait_tab ID [MAX]: no input until the Start menu's tab ID (as press_until_tab's) has its page open
             * and taking input, as wait_seq (default MAX 300): the keys after it reach the tab, none lost to its
             * opening */
            s->frames = -122;
            snprintf(s->name, sizeof(s->name), "%d",
                     strcmp(a1, "settings") == 0   ? 5
                     : strcmp(a1, "modes") == 0    ? PORT_PAUSE_MODES_TAB
                     : strcmp(a1, "wardrobe") == 0 ? INPUT_TAB_WARDROBE /* (the Wardrobe up: where the wait is met) */
                     : strcmp(a1, "online") == 0   ? 7
                     : strcmp(a1, "journal") == 0  ? 4
                     : strcmp(a1, "badges") == 0   ? 3
                                                   : atoi(a1));
            s->waitMax = a2[0] ? atoi(a2) : 300;
        } else if (strcmp(cmd, "wait_dm") == 0) {
            /* wait_dm [MAX]: no input until the dungeon master's move menu (or its target choice) is up, as wait_seq
             * (default MAX 1800): the enemy's turn under the second player's hand */
            s->frames = -124; /* (-123 is wait_duo's) */
            s->waitMax = a1[0] ? atoi(a1) : 1800;
        } else if (strcmp(cmd, "press_until_control") == 0) {
            /* press KEYS every 30 frames until Mario can be moved (cutscenes
             * and messages over) and has been for a second */
            s->frames = -9;
            s->waitMax = a2[0] ? atoi(a2) : 3600;
            s->seed = strcmp(a3, "quiet") == 0; /* (accepted: every press_until_control is quiet now) */
            if (strcmp(a3, "fresh") == 0 || strcmp(a4, "fresh") == 0) {
                /* fresh: the second of control counted from this step on, not carried over from the last one
                   (a "press a" whose scene starts a few frames late: tou_09's stall door, 48c); opt-in, so the
                   recorded segments keep their timing */
                s->seed = 2;
            }
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "hp") == 0) {
            s->frames = -4;
            s->stickX = 0;
            snprintf(s->name, sizeof(s->name), "%s", a1);
        } else if (strcmp(cmd, "map_music") == 0 && a1[0]) {
            s->frames = -98;
            snprintf(s->name, sizeof(s->name), "%s", a1);
        } else if (strcmp(cmd, "goto") == 0) {
            /* goto HIT: Mario onto a hit object (an exit's zone, a door), as
             * evt_mario_set_pos does; the script then walks or presses into it */
            s->frames = -8;
            if (a3[0]) { /* goto X Y Z: a position */
                snprintf(s->name, sizeof(s->name), "%s %s %s", a1, a2, a3);
            } else {
                snprintf(s->name, sizeof(s->name), "%s", a1);
            }
        } else if (strcmp(cmd, "npc_pin") == 0 && a4[0]) {
            /* npc_pin NAME|N X Y Z: an NPC put at X Y Z (game units) and its regular script (its wander) stopped, so
             * a capture finds it where a reference frame has it (a capture's set-up, as goto is Mario's) */
            s->frames = -13;
            snprintf(s->name, sizeof(s->name), "npcpin:%s %s %s %s", a1, a2, a3, a4);
        } else if (strcmp(cmd, "pause") == 0) {
            s->frames = -7;
            snprintf(s->name, sizeof(s->name), "%s", a1);
        } else if (strcmp(cmd, "give") == 0 || strcmp(cmd, "keep") == 0 || strcmp(cmd, "loadout_store") == 0 || strcmp(cmd, "join") == 0 ||
                   strcmp(cmd, "leave") == 0 ||
                   strcmp(cmd, "party") == 0 ||
                   strcmp(cmd, "story") == 0 || strcmp(cmd, "story_played") == 0 || strcmp(cmd, "flag") == 0 ||
                   strcmp(cmd, "audience") == 0 ||
                   strcmp(cmd, "coins") == 0 || strcmp(cmd, "sp") == 0 || strcmp(cmd, "fp") == 0 ||
                   strcmp(cmd, "maxsp") == 0 || strcmp(cmd, "maxhp") == 0 || strcmp(cmd, "stars") == 0 ||
                   strcmp(cmd, "swap") == 0 || strcmp(cmd, "travel") == 0 || strcmp(cmd, "special") == 0 || strcmp(cmd, "level") == 0 ||
                   strcmp(cmd, "gsw") == 0 || strcmp(cmd, "lsw") == 0 || strcmp(cmd, "maxfp") == 0 ||
                   strcmp(cmd, "drop") == 0 || strcmp(cmd, "drop_ahead") == 0 || strcmp(cmd, "drop_by_p2") == 0 || strcmp(cmd, "bros_hp") == 0 || strcmp(cmd, "bros_fp") == 0 ||
                   strcmp(cmd, "maxbp") == 0 || strcmp(cmd, "rank") == 0 || strcmp(cmd, "star_rank") == 0 ||
                   strcmp(cmd, "audience_throw") == 0 || strcmp(cmd, "foe_hp") == 0 || strcmp(cmd, "mail") == 0 ||
                   strcmp(cmd, "partner_sleep") == 0 || strcmp(cmd, "partner_confuse") == 0 || strcmp(cmd, "lottery_day") == 0 ||
                   strcmp(cmd, "mario_status") == 0 || strcmp(cmd, "foe_status") == 0 ||
                   strcmp(cmd, "extra_sleep") == 0 || strcmp(cmd, "extra_confuse") == 0 || strcmp(cmd, "extra_hp") == 0 ||
                   strcmp(cmd, "starpoints") == 0 || strcmp(cmd, "yoshi_color") == 0 || strcmp(cmd, "bgm_off") == 0) {
            /* state set-up for a test, at once (audience_throw: in a battle, an audience member winds up a
             * throw, as the crowd's own start) */
            s->frames = -13;
            snprintf(s->name, sizeof(s->name), "%s", cmd);
            s->waitMax = (s32)strtol(a1, NULL, 0);
            s->seed = (u32)strtol(a2, NULL, 0); /* gsw: the value */
        } else if (strcmp(cmd, "sfx") == 0 && a1[0]) {
            /* sfx NAME: the game plays sound effect NAME (psndSFXOn, as a script's evt_snd_sfxon does: the pick's
             * voices and sounds apply), for the audio captures; sfx NAME DX DY DZ: from that far from Mario
             * (psndSFXOn_3D: its pan, and its caption's side) */
            s->frames = -13;
            if (a4[0]) {
                snprintf(s->name, sizeof(s->name), "sfx:%s@%s,%s,%s", a1, a2, a3, a4);
            } else {
                snprintf(s->name, sizeof(s->name), "sfx:%s", a1);
            }
        } else if (strcmp(cmd, "msg") == 0 && a1[0]) {
            /* msg ID: the game's message window with text ID (msgSearch's tag), opened as a script's evt_msg_print
             * opens it (Mario's keys off until it closes; A turns its pages), so a row can capture any line of the
             * game's text; msg close: the one it opened closed. An ID with no text is "[flows] FAIL" */
            s->frames = -13;
            snprintf(s->name, sizeof(s->name), "msg:%s", a1);
        } else if (strcmp(cmd, "fx") == 0 && a1[0]) {
            /* fx NAME [TYPE] [N] [DUR]: a pop-up effect spawned as its game callers do, for the remake look's rows:
             * minigame, break, levelup, pointget (2D, at their callers' places), stageclear, rankup, updown, nice (in the
             * field or a battle, 50 above Mario); N the number (pointget, updown), DUR its time where it takes one */
            s->frames = -13;
            snprintf(s->name, sizeof(s->name), "fx:%s %s %s %s", a1, a2[0] ? a2 : "0", a3[0] ? a3 : "1",
                     a4[0] ? a4 : "120");
        } else if (strcmp(cmd, "fade") == 0 && a1[0]) {
            /* fade TYPE [MS] [R,G,B]: fadeEntry(TYPE, MS, colour) as a script's evt_fade_entry starts it (fadedrv.h's
             * FadeType numbers; the widescreen sweep's wipes, curtains and pages); fade tec|soft|white on|off: the
             * dark and light overlays and the 3D's white-out (fadeTecOn, fadeSoftFocusOn, fadeWhiteOutOn) */
            s->frames = -13;
            snprintf(s->name, sizeof(s->name), "fade:%s %s %s", a1, a2[0] ? a2 : "0", a3[0] ? a3 : "0,0,0");
        } else if (strcmp(cmd, "practice") == 0) {
            /* practice wear BADGE | practice partner P hp|maxhp|rank VALUE | practice stat NAME VALUE |
             * practice member M hp|rank VALUE | practice member M join|wear|show | practice partytab ttyd|pm64|spm |
             * practice show | practice items | practice warp MAP [ENTRANCE] | practice jump POINT |
             * practice timer start|split|reset | practice state save|load FOLDER NAME | practice noclip on|off |
             * practice warpmap | practice replay list|pick N|play|race|stop|record here|title|delete [yes|no] |
             * practice mods | practice mod on|off|up|down ID | practice tricks |
             * practice trick N|save NAME|reload (Aurora):
             * the Practice tab's own calls (practice_more.h), as its buttons make them */
            s->frames = -28;
            if (strcmp(a1, "mod") == 0 && strstr(line, " mod ") != NULL) {
                /* (practice mod ...: its path or id whole, as written; a3's 15 characters cut longer ones apart) */
                size_t end;
                for (end = strlen(line); end > 0 && (unsigned char)line[end - 1] <= 0x20; end--) {
                    line[end - 1] = 0; /* (the line's end: the step's name and text are printed with a result) */
                }
                snprintf(s->name, sizeof(s->name), "%s", strstr(line, " mod ") + 1);
                snprintf(s->text, sizeof(s->text), "%s", line);
            } else {
                snprintf(s->name, sizeof(s->name), "%s %s %s %s", a1, a2, a3, a4);
            }
        } else if (strcmp(cmd, "companion") == 0) {
            s->frames = -13;
            snprintf(s->name, sizeof(s->name), "companion_%s %s %s", a1, a2, a3);
            s->waitMax = (s32)strtol(a2, NULL, 0);
            s->seed = (u32)strtoul(a3, NULL, 0);
        } else if (strcmp(cmd, "random") == 0) {
            s->frames = atoi(a1);
            s->seed = a2[0] ? (u32)strtoul(a2, NULL, 0) : 1u;
            if (s->seed == 0) {
                s->seed = 1;
            }
        } else if (strcmp(cmd, "talk") == 0 && a1[0]) {
            /* talk NAME|INDEX [MAX]: that NPC's talk, as A in front of it starts it
             * (only where the map blocks the real thing: across a counter) */
            s->frames = -16;
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->waitMax = a2[0] ? atoi(a2) : 900;
        } else if (strcmp(cmd, "talk_all") == 0 || strcmp(cmd, "mobj_all") == 0 || strcmp(cmd, "tattle_all") == 0) {
            s->frames = cmd[0] == 'm' ? -17 : -16;
            s->waitMax = a1[0] ? atoi(a1) : 900;
            if (cmd[1] == 'a' && cmd[2] == 't') {
                snprintf(s->name, sizeof(s->name), "%s", "*tattle"); /* (talk_all's own step, Goombella's Tattle) */
            }
        } else if (strcmp(cmd, "tap") == 0 || strcmp(cmd, "hover") == 0 || strcmp(cmd, "drag") == 0) {
            /* (drag -71 and rclick -72: apart from the other areas' new step numbers) */
            s->frames = cmd[0] == 't' ? -18 : cmd[0] == 'h' ? -19 : -71;
            snprintf(s->name, sizeof(s->name), "%s %s", a1, a2);
        } else if (strcmp(cmd, "back") == 0) {
            s->frames = -20;
        } else if (strcmp(cmd, "rclick") == 0) {
            s->frames = -72;
        } else if (strcmp(cmd, "wheel") == 0) {
            s->frames = -21;
            snprintf(s->name, sizeof(s->name), "%s", a1);
        } else if (strcmp(cmd, "mouse_look") == 0) {
            /* mouse_look DX DY: a move of the mouse by DX, DY pixels, as the window's motion event hands it to the
             * free camera (view_pc.c portViewMouse: its "Mouse camera" rules decide there) */
            s->frames = -74; /* (apart from wait_battle's -46) */
            snprintf(s->name, sizeof(s->name), "%s %s", a1, a2);
        } else if (strcmp(cmd, "walk_to") == 0) {
            /* walk_to HIT [MAX]: the stick towards a hit object (an exit's
             * zone) until the map changes, jumping when stuck; at most MAX
             * frames (default 1800), then "[input] walk_to: not reached" */
            char* end1;
            char* end2;
            s->frames = -23;
            (void)strtod(a1, &end1);
            (void)strtod(a2, &end2);
            if (a2[0] && *end1 == '\0' && *end2 == '\0') {
                /* walk_to X Z [MAX]: to that point of the map, until Mario is
                 * there (or the map changes) */
                /* (walk_to X Z [MAX] run: at full tilt, a run; plain, the stick at 100 is 54 after PADClamp:
                 * a walk) */
                const BOOL run = strcmp(a3, "run") == 0 || strcmp(a4, "run") == 0;
                snprintf(s->name, sizeof(s->name), "%s %s", a1, a2);
                s->stickX = 1;
                s->trigR = run ? 1 : 0;
                s->waitMax = a3[0] && strcmp(a3, "run") != 0 ? atoi(a3) : 1800;
            } else if (strcmp(a1, "npc") == 0 && a2[0]) {
                /* walk_to npc NAME|INDEX [MAX]: after an NPC wherever it goes,
                 * until Mario is next to it (the name as the map's scripts
                 * give it, UTF-8, or its index in the NPC table) */
                snprintf(s->name, sizeof(s->name), "%s", a2);
                s->stickX = 2;
                s->waitMax = a3[0] ? atoi(a3) : 1800;
            } else if (strcmp(a1, "item") == 0 && a2[0]) {
                /* walk_to item NAME [MAX]: into a field item (its name as `where items` gives it) until it is
                 * picked up (gone); one that isn't there is taken as picked up already */
                snprintf(s->name, sizeof(s->name), "%s", a2);
                s->stickX = 4;
                s->waitMax = a3[0] ? atoi(a3) : 1800;
            } else if (strcmp(a2, "stop") == 0) {
                /* walk_to HIT stop [MAX]: to the hit object, stopping there
                 * (a door, an NPC's place: then press A) */
                snprintf(s->name, sizeof(s->name), "%s", a1);
                s->stickX = 1;
                s->waitMax = a3[0] ? atoi(a3) : 1800;
            } else {
                snprintf(s->name, sizeof(s->name), "%s", a1);
                s->waitMax = a2[0] ? atoi(a2) : 1800;
            }
        } else if (strcmp(cmd, "swim_to") == 0 && a2[0]) {
            /* swim_to X Y [MAX] [fire]: Bowser's swim (kpa_03), the stick towards X, a stroke whenever he is
             * below height Y (a walk_to of its own: its end lines) */
            const BOOL fire = strcmp(a3, "fire") == 0 || strcmp(a4, "fire") == 0;
            snprintf(s->name, sizeof(s->name), "%s %s%s", a1, a2, fire ? " fire" : "");
            s->frames = -23;
            s->stickX = 5;
            s->waitMax = a3[0] && strcmp(a3, "fire") != 0 ? atoi(a3) : 1800;
        } else if (strcmp(cmd, "breathe") == 0) {
            /* breathe [MAX]: Bowser's breath at an NPC that comes into reach (a walk_to of its own: its end
             * lines) */
            snprintf(s->name, sizeof(s->name), "npc");
            s->frames = -23;
            s->stickX = 7;
            s->waitMax = a1[0] ? atoi(a1) : 1800;
        } else if (strcmp(cmd, "wave_dodge") == 0 && a1[0]) {
            /* wave_dodge X [MAX]: the boat east through dou_10's waves to X, lane by lane (a walk_to of its
             * own: its end lines) */
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->frames = -23;
            s->stickX = 6;
            s->waitMax = a2[0] ? atoi(a2) : 6000;
        } else if (strcmp(cmd, "firebar_to") == 0 && a2[0]) {
            /* firebar_to X Z [MAX]: to that point past las_04's fire bars, stopping, backing off and jumping
             * as a plan of their turns gives (a walk_to of its own: its end lines) */
            snprintf(s->name, sizeof(s->name), "%s %s", a1, a2);
            s->frames = -23;
            s->stickX = 8;
            s->waitMax = a3[0] ? atoi(a3) : 3000;
        } else if (strcmp(cmd, "firebar_run") == 0 && a2[0]) {
            /* firebar_run X Z [MAX]: a player's run past las_04's turning bars: on, jumping a bar about to
             * reach him, waiting one about to cross ahead; a hit taken and the run started again */
            snprintf(s->name, sizeof(s->name), "%s %s", a1, a2);
            s->frames = -23;
            s->stickX = 9;
            s->waitMax = a3[0] ? atoi(a3) : 6000;
        } else if (strcmp(cmd, "fight") == 0) {
            /* fight [MAX]: walk_to npc into the nearest enemy until the touch's battle is over and it is
             * beaten (a field battle, the enemy's own defeat script run: the Pit's pipe rises after it) */
            snprintf(s->name, sizeof(s->name), "enemy");
            s->frames = -23;
            s->stickX = 3;
            s->waitMax = a1[0] ? atoi(a1) : 1800;
            s->seed = strcmp(a2, "any") == 0; /* fight MAX any: none left is no failure (it ran into Mario first) */
        } else if (strcmp(cmd, "map_part") == 0 && a2[0] &&
                   (strcmp(a1, "show") == 0 || strcmp(a1, "hide") == 0 || strcmp(a1, "goto") == 0)) {
            /* map_part show|hide NAME: the map group NAME shown or hidden as a room script's
             * evt_mapobj_flag_onoff(MAPOBJ_GROUP, ..., MAPOBJ_FLAG_HIDE) does (a reveal, a wall gone);
             * map_part goto NAME: Mario onto the middle of the group's world box (its drawing parts joined, whatever
             * their flags), so the camera frames it, the box logged; nothing shown or hidden */
            s->frames = -126;
            snprintf(s->name, sizeof(s->name), "%s", a2);
            s->waitMax = strcmp(a1, "hide") == 0 ? 1 : strcmp(a1, "goto") == 0 ? 2 : 0;
        } else if (strcmp(cmd, "map_anim") == 0 && a1[0]) {
            s->frames = -125;
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->waitMax = a2[0] ? atoi(a2) : 0;
        } else if (strcmp(cmd, "mobj_event") == 0 || strcmp(cmd, "mobj_hit") == 0) {
            s->frames = -15;
            snprintf(s->name, sizeof(s->name), "%s%s", cmd[5] == 'h' ? "hit:" : "", a1);
        } else if (strcmp(cmd, "select") == 0) {
            s->frames = -14;
            s->waitMax = strcmp(a1, "list") == 0 ? -1 : atoi(a1);
        } else if (strcmp(cmd, "rewind") == 0) {
            /* rewind N: the Rewind control held for the next N frames */
            s->frames = -22;
            s->waitMax = atoi(a1);
        } else if (strcmp(cmd, "resume_continue") == 0) {
            s->frames = -87; /* (0.5.1 used -46, which is wait_battle here) */
        } else if (strcmp(cmd, "state") == 0) {
            s->frames = -24;
            s->waitMax = atoi(a2) - 1;
            s->stickX = strcmp(a1, "load") == 0;
            if (strcmp(a1, "load") != 0 && strcmp(a1, "save") != 0) goto bad;
        } else if (strcmp(cmd, "where") == 0) {
            s->frames = -25;
            /* where npcs / hits / mobjs: each NPC, hit object or map object too */
            s->stickX = strcmp(a1, "npcs") == 0 ? 1 : strcmp(a1, "hits") == 0 ? 2 : strcmp(a1, "mobjs") == 0 ? 3
                      : strcmp(a1, "flag") == 0 ? 4 : strcmp(a1, "gsw") == 0 ? 5 : strcmp(a1, "floor") == 0 ? 6
                      : strcmp(a1, "items") == 0 ? 7 : strcmp(a1, "words") == 0 ? 8
                      : strcmp(a1, "have") == 0 ? 9 : strcmp(a1, "windows") == 0 ? 10
                      : strcmp(a1, "screen") == 0 ? 11 : strcmp(a1, "punies") == 0 ? 12
                      : strcmp(a1, "sfx") == 0 ? 13 : strcmp(a1, "effects") == 0 ? 14
                      : strcmp(a1, "bgm") == 0 ? 15 : 0;
            /* where flag|gsw|have: every name or number to the line's end (from the line itself: the
               split above keeps three, and a3 only 15 characters, so a longer list or name was cut) */
            {
                const char* rest = line;
                size_t len;
                int k;
                for (k = 0; k < 2; k++) { /* past "where" and its kind */
                    rest += strspn(rest, " \t");
                    rest += strcspn(rest, " \t\r\n");
                }
                rest += strspn(rest, " \t");
                len = strcspn(rest, "\r\n");
                if (len >= sizeof(s->name)) {
                    goto bad; /* (a list too long for one step: split it over two where lines) */
                }
                snprintf(s->name, sizeof(s->name), "%.*s", (int)len, rest);
            }
            if (strcmp(a1, "coop") == 0) {
                /* where coop [MAX]: once everyone is settled, at most MAX frames on (default 0: now) */
                s->frames = -35;
                s->waitMax = atoi(a2);
            }
        } else if (strcmp(cmd, "pad") == 0 && atoi(a1) >= 2 && atoi(a1) <= 4 && a2[0]) {
            /* pad N KEYS [FRAMES]: controller N (2-4) plugged in, KEYS held on it for FRAMES (default 2); the
             * script goes on at once (a co-op player beside player 1; "wait" for the press to land) */
            s->frames = -32;
            s->waitMax = atoi(a1) - 1;
            s->seed = a3[0] ? (u32)atoi(a3) : 2u;
            if (strcmp(a2, "none") != 0 && !parseKeys(s, a2)) goto bad;
        } else if (strcmp(cmd, "online") == 0 && strcmp(a1, "last_pause") == 0) {
            /* online last_pause: this game's pauses from now on are marked its last (a guest's "wait_peer
             * paused_last" waits for that one, however many it missed while away). (-36's codes: 0 leave, 1 join,
             * 2/3 handoff, 4 last_pause, 5/6 hold_pause on/off, 7 quit, 8 stall) */
            s->frames = -36;
            s->stickX = 4;
        } else if (strcmp(cmd, "online") == 0 && strcmp(a1, "hold_pause") == 0 &&
                   (strcmp(a2, "on") == 0 || strcmp(a2, "off") == 0)) {
            /* online hold_pause on|off: this game reads to the others as paused (its Start menu up) until off,
             * where Start opens nothing (Peach's interludes): a test's last pause there */
            s->frames = -36;
            s->stickX = strcmp(a2, "on") == 0 ? 5 : 6;
        } else if (strcmp(cmd, "online") == 0 && strcmp(a1, "quit") == 0) {
            /* online quit: the app closes on purpose (its window's close: vi_aurora.c's AURORA_EXIT), at a step of
             * the script ($TTYD_SYNC_BACKGROUND_AT=F:0:quit is at a fixed frame: a fast headless host's script
             * ended before it, or it came before the others were there) */
            s->frames = -36;
            s->stickX = 7;
        } else if (strcmp(cmd, "online") == 0 && strcmp(a1, "spectate_tap") == 0) {
            /* online spectate_tap: the spectator strip's next name ($TTYD_SPECTATE_CLICK, its clicks or taps) at
             * this step of the script, with $TTYD_SPECTATE_CLICK_STEP=1 (its own 300-frame clock started before
             * the script's stills and they came out of step with the taps, review grad_spectate_in_touch) */
            s->frames = -36;
            s->stickX = 9;
        } else if (strcmp(cmd, "online") == 0 && strcmp(a1, "enemy_to_seat") == 0) {
            /* online enemy_to_seat: $TTYD_SYNC_ENEMY_TO_SEAT's enemy put at this step (its frame 0), not a fixed
             * frame (a row's last game came in late on a loaded machine) */
            s->frames = -36;
            s->stickX = 10;
        } else if (strcmp(cmd, "online") == 0 && strcmp(a1, "stall") == 0 && atoi(a2) > 0) {
            /* online stall MS: this game stands still MS milliseconds there, nothing read or sent (a loaded
             * machine's game held up, at a step of the script: $TTYD_SYNC_STALL_AT is at a fixed frame) */
            s->frames = -36;
            s->stickX = 8;
            snprintf(s->name, sizeof(s->name), "%s", a2);
        } else if (strcmp(cmd, "online") == 0 && (strcmp(a1, "leave") == 0 || (strcmp(a1, "join") == 0 && a2[0]) ||
                                                  (strcmp(a1, "handoff") == 0 && a2[0]))) {
            /* online leave / online join CODE|ADDRESS: as the Start menu's Leave the room and Join (headless has
             * no Multiplayer page; $TTYD_SYNC_LEAVE_AT and _MENU_JOIN_AT at a step of the script, not a frame);
             * online handoff N [leave]: its Pass the room (statesync_handoff_pc.inc) */
            s->frames = -36;
            s->stickX = strcmp(a1, "join") == 0 ? 1 : strcmp(a1, "handoff") == 0 ? (strcmp(a3, "leave") == 0 ? 3 : 2) : 0;
            snprintf(s->name, sizeof(s->name), "%s", a2);
        } else if (strcmp(cmd, "press_until_pick") == 0 && a2[0]) {
            /* press_until_pick KEYS N [MAX]: KEYS every 30 frames until the room's pick (port/together.h's
             * portTogetherPicked: 1 the adventure, 10-16 a party game) is N (Aurora) */
            s->frames = -38;
            snprintf(s->name, sizeof(s->name), "%s", a2);
            s->waitMax = a3[0] ? atoi(a3) : 3600;
            if (!parseKeys(s, a1)) goto bad;
        } else if (strcmp(cmd, "key") == 0 && a1[0]) {
            /* key NAME [FRAMES]: a keyboard key (SDL's name: Escape, Return, Backspace...) held FRAMES (default 2),
             * as the window's own key event (Aurora: the pages and menus' keys); the script goes on at once */
            s->frames = -39;
            snprintf(s->name, sizeof(s->name), "%s", a1);
            s->waitMax = a2[0] ? atoi(a2) : 2;
        } else if (strcmp(cmd, "together") == 0 && a1[0]) {
            /* together PICK / together seat S W: the Multiplayer page's pick (versus, raid, bossrush, quiz, cards,
             * bingo, dm2..dm4, together) or Who's who swap, as its button (Aurora: port/together.h) */
            s->frames = -37;
            snprintf(s->name, sizeof(s->name), "%s %s %s", a1, a2, a3);
        } else if ((strcmp(cmd, "unplug") == 0 || strcmp(cmd, "plug") == 0) && atoi(a1) >= 2 && atoi(a1) <= 4) {
            /* unplug N [FRAMES]: controller N pulled out (for FRAMES, else until "plug N"); plug N: back */
            s->frames = strcmp(cmd, "unplug") == 0 ? -33 : -34;
            s->waitMax = atoi(a1) - 1;
            s->seed = a2[0] ? (u32)atoi(a2) : 0u;
        } else if (strcmp(cmd, "through") == 0) {
            /* through / through KEYS / through stick X Y [KEYS]: those keys (none named: the last step's that held
             * any) carried under every step after this until `release`, as a player keeps holding them (0.6.0's
             * "play it through": below, throughApply) */
            s->frames = -81;
            if (strcmp(a1, "stick") == 0 && a3[0]) {
                s->stickX = (s8)atoi(a2);
                s->stickY = (s8)atoi(a3);
                if (a4[0] && !parseKeys(s, a4)) goto bad;
                s->waitMax = 1;
            } else if (a1[0]) {
                if (!parseKeys(s, a1)) goto bad;
                s->waitMax = 1;
            }
        } else if (strcmp(cmd, "release") == 0) {
            /* release [stick|buttons]: what `through` carries let go (all of it, or only the stick or the buttons) */
            s->frames = -86;
            s->waitMax = strcmp(a1, "stick") == 0 ? 1 : strcmp(a1, "buttons") == 0 ? 2 : 0;
            if (a1[0] && s->waitMax == 0 && strcmp(a1, "all") != 0) goto bad;
        } else if (strcmp(cmd, "expect") == 0 && strcmp(a1, "control") == 0) {
            /* expect control [WITHIN]: Mario back under the player's own control (below, playerFree) within WITHIN
             * frames (default 45), what `through` carries still held; else "[input] FAIL: expect control" */
            s->frames = -82;
            s->waitMax = a2[0] ? atoi(a2) : 45;
        } else if (strcmp(cmd, "expect") == 0 && strcmp(a1, "motion") == 0 && a2[0]) {
            /* expect motion NAME|not:NAME [WITHIN]: Mario's motion is NAME (motionIs) within WITHIN frames (default
             * 30); not:NAME, it is never NAME over those frames */
            s->frames = -83;
            snprintf(s->name, sizeof(s->name), "%s", a2);
            s->waitMax = a3[0] ? atoi(a3) : 30;
        } else if (strcmp(cmd, "expect") == 0 && strcmp(a1, "moved") == 0 && a2[0]) {
            /* expect moved D [FRAMES]: Mario covers D units (across the floor) within FRAMES frames (default 30) */
            s->frames = -85;
            snprintf(s->name, sizeof(s->name), "%s", a2);
            s->waitMax = a3[0] ? atoi(a3) : 30;
        } else if (strcmp(cmd, "watch") == 0 && a1[0]) {
            /* watch N [LIMIT]: N frames, what `through` carries held, checked every frame: no motion busy past LIMIT
             * frames (default 90; anything slower than a jump 6 LIMIT), no field without control past LIMIT, no
             * lost position; "[input] STUCK: ..." when one is */
            s->frames = -84;
            s->waitMax = atoi(a1);
            snprintf(s->name, sizeof(s->name), "%d", a2[0] ? atoi(a2) : 90);
        } else if (strcmp(cmd, "end") == 0) {
            s->frames = -2;
        } else if (strcmp(cmd, "loop") == 0) {
            /* loop: back to the script's first step (a run longer than MAX_LINES steps hold: the online soak's
             * games stood still the last 45% of its 2 game-hours, their scripts used up); $TTYD_EXIT_FRAMES
             * ends it */
            s->frames = -43;
        } else {
            goto bad;
        }
        sCount++;
        continue;
    bad:
        line[strcspn(line, "\r\n")] = '\0';
        fprintf(stderr, "TTYD_INPUT: %s:%d: cannot parse '%.80s%s'\n", path, n, line, strlen(line) > 80 ? "..." : "");
        loadFail();
    }
    if (sCount >= MAX_LINES - 1 && readLine(f, line, sizeof(line))) {
        /* the steps after this would have been dropped without a word */
        fprintf(stderr, "TTYD_INPUT: %s: more than %d steps\n", path, MAX_LINES - 1);
        loadFail();
    }
    fclose(f);
}

/* pause MS: as the window being minimized for MS of real time (portPause);
 * reports how far the game clock moved meanwhile (should be ~0). */
static void pauseFor(int ms) {
    OSTime before;
    portPause();
    before = (OSTime)portGameClockPeek();
#ifdef _WIN32
    Sleep((DWORD)ms);
#else
    {
        struct timespec ts = {ms / 1000, (long)(ms % 1000) * 1000000};
        nanosleep(&ts, NULL);
    }
#endif
    printf("[input] paused %d ms; game clock moved %lld us\n", ms,
           (long long)OSTicksToMicroseconds((OSTime)portGameClockPeek() - before));
    fflush(stdout);
    portResume();
}

static char sBattleNpc[32];

/* select N|list: a selection window (winmgr.c's select_desc_tbl type N,
 * or a list of items, as a door or chest asking for a key passes) */
USER_FUNC(evt_win_item_select);
EVT_BEGIN(input_select_evt)
    CALL(evt_win_item_select, 1, LW(0), LW(1), LW(2))
    RETURN
EVT_END()
static s32 sSelectList[] = {0x001F, 0x0021, 0x0001, -1}; /* key items' ids; any list will do */

/* msg ID: text ID in the game's message window, as a script prints it (the msg hook: a row captures any line of
 * the game's text); the tag is kept here while the window is up (it is the window's tag too: msg close). A text
 * with no <k> of its own (a menu's or a name's: it never waits for A, so it would close as it opened) is printed
 * as its text with <k> after it (evt_msg_print's MSG_PRINT_DIRECT, the window's tag "DIRECT") */
USER_FUNC(evt_mario_key_onoff);
static char sMsgTag[96];
static char* sMsgDirect; /* (the last such text, kept until the next) */
EVT_BEGIN(input_msg_evt)
    CALL(evt_mario_key_onoff, 0)
    CALL(evt_msg_print, LW(1), LW(0), 0, 0)
    CALL(evt_mario_key_onoff, 1)
    RETURN
EVT_END()

static void inputMsgStep(const char* tag) {
    EventEntry* e = NULL;
    if (strcmp(tag, "close") == 0) {
        if (sMsgTag[0] != '\0') {
            msgWindow_ForceClose(sMsgDirect != NULL ? "DIRECT" : sMsgTag); /* (its script goes on: keys back) */
        }
        printf("[input] msg close\n");
    } else if (gp == NULL || seqGetSeq() != SEQ_GAME || gp->inBattle) {
        printf("[flows] FAIL: msg %s: not on the field\n", tag);
    } else if (!portMsgHas(tag)) {
        printf("[flows] FAIL: msg %s: no such text\n", tag);
    } else {
        const char* text = msgSearch(tag);
        snprintf(sMsgTag, sizeof(sMsgTag), "%s", tag);
        free(sMsgDirect);
        sMsgDirect = NULL;
        if (text != NULL && strstr(text, "<k>") == NULL) {
            const size_t n = strlen(text);
            sMsgDirect = (char*)malloc(n + 4);
            if (sMsgDirect != NULL) {
                memcpy(sMsgDirect, text, n);
                memcpy(sMsgDirect + n, "<k>", 4);
            }
        }
        e = evtEntry(input_msg_evt, 0, 0);
        if (e != NULL) {
            e->lwData[0] = sMsgDirect != NULL ? (EvtWord)sMsgDirect : (EvtWord)sMsgTag;
            e->lwData[1] = sMsgDirect != NULL ? MSG_PRINT_DIRECT : 0;
        }
        printf("[input] msg %s: %s%s\n", tag, e != NULL ? "opened" : "no script slot",
               sMsgDirect != NULL ? " (its text has no <k>: printed with one)" : "");
    }
    fflush(stdout);
}

EVT_BEGIN(input_battle_evt)
    CALL(evt_npc_battle_start, PTR(sBattleNpc), 0)
    CALL(evt_npc_wait_battle_end) /* as a map script does: Mario gets his control back after it */
    RETURN
EVT_END()

/* battle N: entry N of the current area's battle table (relSetBtlAddr),
 * given to the nearest NPC, as a script's evt_npc_set_battle_info does for a
 * scripted fight: every enemy formation can be fought from one map of its
 * area. FALSE (logged) if there is no such entry. */
static BOOL setBattleEntry(NpcEntry* npc, s32 n) {
    char area[4] = {gp->currentMapName[0], gp->currentMapName[1], gp->currentMapName[2], '\0'};
    AreaData* data = areaDataPtr(area);
    NpcSetupBattleInfo* tbl = data != NULL ? (NpcSetupBattleInfo*)data->btlSetupTbl : NULL;
    s32 count = 0;
    while (tbl != NULL && tbl[count].name != NULL) {
        count++;
    }
    if (n < 0 || n >= count) {
        printf("[input] battle: area %s has no battle %d (%d entries)\n", area, (int)n, (int)count);
        fflush(stdout);
        return FALSE;
    }
    npcSetBattleInfo(npc, n);
    printf("[input] battle %d of %s (%d entries)\n", (int)n, area, (int)count);
    return TRUE;
}

/* fight: the index of the nearest live enemy NPC (as startBattle picks it), or -1 */
static s32 nearestEnemy(void) {
    NpcWork* wp = npcGetWorkPtr();
    MarioWork* mario = marioGetPtr();
    s32 i, best = -1, pass;
    f32 bestDist = 1e30f;
    /* (first one Mario can touch: a hidden, intangible helper, a Dry Bones' bone at 0 0 0, is a fight walked
       towards for ever; then any, an enemy hidden for the moment) */
    for (pass = 0; pass < 2 && best < 0; pass++) {
    for (i = 0; i < wp->total; i++) {
        NpcEntry* npc = &wp->entries[i];
        f32 dx, dz;
        if (pass == 0 && (npc->flags & (NPC_FLAG_HIDDEN | NPC_FLAG_INTANGIBLE))) {
            continue;
        }
        /* (not one already beaten whose defeat script still runs: the last fight ended on its dead flag and it is
           deleted a frame later; the Roguelike area rows' second fight took it and failed "no such NPC") */
        if (!(npc->flags & NPC_FLAG_USED) || npc->battleInfo.groupSetup == NULL || npc->deadEvent == NULL ||
            npc->position.y < -500.0f || (npc->jumpFlags & NPC_STATUS_DEAD)) {
            continue;
        }
        dx = npc->position.x - mario->position.x;
        dz = npc->position.z - mario->position.z;
        if (dx * dx + dz * dz < bestDist) {
            bestDist = dx * dx + dz * dz;
            best = i;
        }
    }
    }
    return best;
}

/* an environment variable as UTF-8 (Windows' getenv gives the ANSI code page's: a Japanese name came back as
 * question marks, so TTYD_BATTLE_NPC's "!パックン" matched nothing and every Pale Piranha stayed a candidate) */
static const char* envUtf8(const char* name, char* buf, size_t size) {
#ifdef _WIN32
    wchar_t wname[64];
    const wchar_t* w;
    size_t i, n = 0;
    for (i = 0; name[i] != 0 && i + 1 < sizeof(wname) / sizeof(wname[0]); i++) {
        wname[i] = (wchar_t)(unsigned char)name[i];
    }
    wname[i] = 0;
    if ((w = _wgetenv(wname)) == NULL) {
        return NULL;
    }
    for (; *w != 0; w++) {
        unsigned c = (unsigned)*w;
        if (c >= 0xD800 && c < 0xDC00 && w[1] >= 0xDC00 && w[1] < 0xE000) {
            c = 0x10000 + ((c - 0xD800) << 10) + ((unsigned)w[1] - 0xDC00);
            w++;
        }
        if (n + 5 > size) {
            break;
        }
        if (c < 0x80) {
            buf[n++] = (char)c;
        } else if (c < 0x800) {
            buf[n++] = (char)(0xC0 | (c >> 6));
            buf[n++] = (char)(0x80 | (c & 0x3F));
        } else if (c < 0x10000) {
            buf[n++] = (char)(0xE0 | (c >> 12));
            buf[n++] = (char)(0x80 | ((c >> 6) & 0x3F));
            buf[n++] = (char)(0x80 | (c & 0x3F));
        } else {
            buf[n++] = (char)(0xF0 | (c >> 18));
            buf[n++] = (char)(0x80 | ((c >> 12) & 0x3F));
            buf[n++] = (char)(0x80 | ((c >> 6) & 0x3F));
            buf[n++] = (char)(0x80 | (c & 0x3F));
        }
    }
    buf[n] = 0;
    return buf;
#else
    (void)buf;
    (void)size;
    return getenv(name);
#endif
}

/* The nearest live NPC with a battle group (an enemy), as a map script names
 * it; with entry >= 0 the nearest live NPC, which gets that battle (foe: the nearest enemy NPC, as `battle`
 * picks it: a fight the Paper Mario 64 story enemies take, which leave a townsfolk NPC's alone). */
static void startBattle(s32 entry, BOOL foe) {
    NpcWork* wp = npcGetWorkPtr();
    MarioWork* mario = marioGetPtr();
    NpcEntry* best = NULL;
    f32 bestDist = 1e30f;
    s32 i;
    /* tests: $TTYD_BATTLE_NPC=TEXT only NPCs whose name holds TEXT, "!TEXT" none whose name does (UTF-8, as the
     * map's scripts name them; the candidates are logged), so a row fights a chosen enemy, not just the nearest */
    char onlyUtf8[64];
    const char* only = envUtf8("TTYD_BATTLE_NPC", onlyUtf8, sizeof(onlyUtf8));
    const BOOL notIt = only != NULL && only[0] == '!';
    char onlySjis[64];
    if (notIt) {
        only++;
    }
    if (only != NULL) { /* (the game's names are Shift-JIS: npcByTestName's conversion) */
        const char* p;
        for (p = only; *p != 0 && (unsigned char)*p < 0x80; p++) {
        }
        if (*p != 0) {
            portTextSjis(only, onlySjis, sizeof(onlySjis));
            only = onlySjis;
        }
    }
    for (i = 0; i < wp->total; i++) { /* (count is how many are used: they sit anywhere below total) */
        NpcEntry* npc = &wp->entries[i];
        f32 dx, dz;
        /* as the field battle check (npcdrv.c): a battle group and a defeat
         * script; story NPCs with only a group would fight out of context */
        if (!(npc->flags & NPC_FLAG_USED) || (npc->jumpFlags & NPC_STATUS_DEAD) ||
            ((entry < 0 || foe) && (npc->battleInfo.groupSetup == NULL || npc->deadEvent == NULL ||
                                    (foe && !(npc->flags & NPC_FLAG_ENEMY))))) {
            continue;
        }
        if (only != NULL && only[0] != '\0') {
            const BOOL has = strstr(npc->description, only) != NULL;
            printf("[input] battle: '%s' %s ($TTYD_BATTLE_NPC)\n", npc->description, has != notIt ? "may" : "may not");
            if (has == notIt) {
                continue;
            }
        }
        dx = npc->position.x - mario->position.x;
        dz = npc->position.z - mario->position.z;
        if (dx * dx + dz * dz < bestDist) {
            bestDist = dx * dx + dz * dz;
            best = npc;
        }
    }
    if (best == NULL) {
        /* a test's failure, not a step passed over: 135 PM64 battle scenarios on tik_15 (no field enemy) passed
         * without ever fighting */
        printf("[input] battle: no %s on this map (use `battle N` on a map with an NPC)\n",
               entry < 0 ? "enemy NPC" : "NPC");
        fflush(stdout);
        portTestExit(6);
        return;
    }
    if (entry >= 0 && !setBattleEntry(best, entry)) {
        portTestExit(6);
    }
    snprintf(sBattleNpc, sizeof(sBattleNpc), "%s", best->description);
    printf("[input] battle with '%s'\n", sBattleNpc);
    fflush(stdout);
    evtEntry(input_battle_evt, 0, 0);
}

BOOL portInputActive(void) {
    if (sState < 0) {
        const char* path = getenv("TTYD_INPUT");
        sState = 0;
        if (path != NULL && *path) {
            load(path);
            sState = 1;
        }
    }
    return sState > 0;
}

/* The map warp calls this once the map is reached; without the warp the
 * script starts on the first frame. */
void portInputStart(void) {
    if (portInputActive() && sState == 1) {
        sState = 2;
    }
}

/* An NPC A could talk to (in the map, not parked below it) within dist of Mario. Enemies never talk
 * (NPC_FLAG_ENEMY): one hovering by a door kept the stuck walk's A from it, and an A door stayed shut (85d's
 * Phantom Ember by las_07's e_bero_1, online: Mario pushed at the door 600 frames, os1210b/rel1210f). Not Brothers
 * mode's story Luigi out of sight (port/brothers.h): he stands where our Luigi does, always beside Mario, and A
 * talks to him only when the game would (portBrothersStandInTalk): brothers_place_buildings, _inn. */
static BOOL npcNear(const MarioWork* m, f32 dist) {
    NpcWork* nw = npcGetWorkPtr();
    s32 i;
    for (i = 0; i < nw->total; i++) {
        const NpcEntry* npc = &nw->entries[i];
        const f32 dx = npc->position.x - m->position.x, dz = npc->position.z - m->position.z;
        if (portBrothersStandIn(npc) && portBrothersStandInTalk() != npc) {
            continue;
        }
        if ((npc->flags & NPC_FLAG_USED) && !(npc->flags & NPC_FLAG_ENEMY) && npc->position.y > -500.0f &&
            dx * dx + dz * dz < dist * dist) {
            return TRUE;
        }
    }
    return FALSE;
}

/* where hits [NAME]: each hit object of the map, its centre and box; those with an
 * exit (a bero) or a case (A in front, standing on, ...) first, marked. With NAME, only
 * those whose name has NAME in it, each with its triangles (bars, walls with openings). */
static void whereHitList(BOOL marked, const char* only) {
    MapWork* mw = mapGetWork();
    s32 i, j, k, c;
    for (i = 0; i < mw->entries->count; i++) {
        MapEntry* map = &mw->entries[i];
        HitEntry* hit = map->hitEntries;
        for (j = 0; j < map->hitNumJoints; j++, hit++) {
            const char* name = hit->joint != NULL ? hit->joint->name : NULL;
            const char* bero = NULL;
            char cases[64] = "";
            Vec lo = {1e9f, 1e9f, 1e9f}, hi = {-1e9f, -1e9f, -1e9f}, centre;
            if (name == NULL || (hit->flags & HIT_FLAG_DELETED) || (only[0] && strstr(name, only) == NULL)) {
                continue;
            }
            for (k = 0; k < (s32)(sizeof(BeroINFOARR) / sizeof(BeroINFOARR[0])); k++) {
                if (BeroINFOARR[k] != NULL && BeroINFOARR[k]->hitName != NULL &&
                    strcmp(BeroINFOARR[k]->hitName, name) == 0) {
                    bero = BeroINFOARR[k]->nextMapName != NULL ? BeroINFOARR[k]->nextMapName : "-";
                }
            }
            for (c = 0; c < 64; c++) {
                const CaseEntry* ce = caseIdToPtr(c);
                if (ce != NULL && strcmp(ce->hitObjName, name) == 0 && strlen(cases) < sizeof(cases) - 8) {
                    snprintf(cases + strlen(cases), sizeof(cases) - strlen(cases), "%s%d", cases[0] ? "," : "",
                             (int)(ce->conditionId & 0xFF));
                }
            }
            if ((bero != NULL || cases[0]) != marked) {
                continue;
            }
            for (k = 0; k < hit->vectorCount; k++) {
                const Vec* v[3] = {&hit->vectors[k].v0, &hit->vectors[k].v1, &hit->vectors[k].v2};
                s32 n;
                for (n = 0; n < 3; n++) {
                    lo.x = v[n]->x < lo.x ? v[n]->x : lo.x, hi.x = v[n]->x > hi.x ? v[n]->x : hi.x;
                    lo.y = v[n]->y < lo.y ? v[n]->y : lo.y, hi.y = v[n]->y > hi.y ? v[n]->y : hi.y;
                    lo.z = v[n]->z < lo.z ? v[n]->z : lo.z, hi.z = v[n]->z > hi.z ? v[n]->z : hi.z;
                }
            }
            hitObjGetPos(name, &centre);
            printf("[input] where hit%s '%s' at %.0f %.0f %.0f", marked ? " *" : "", name, centre.x, centre.y,
                   centre.z);
            if (hit->vectorCount > 0) {
                printf(", box %.0f..%.0f %.0f..%.0f %.0f..%.0f, %d tris, turn %.0f", lo.x, hi.x, lo.y, hi.y, lo.z,
                       hi.z, (int)hit->vectorCount, hitTurn(name));
            }
            if (bero != NULL) {
                printf(", exit to %s", bero);
            }
            if (cases[0]) {
                printf(", case %s", cases); /* CaseCondition (casedrv.h): 9 A in front (doors), 4/6 pipes, ... */
            }
            if (hitGetAttr(hit) != 0) {
                printf(", attr 0x%x", (unsigned)hitGetAttr(hit)); /* HIT_ATTR_* (hitdrv.h): 0x2000 a paper slit */
            }
            printf("%s\n", (hit->flags & HIT_FLAG_OFF) ? ", off" : "");
            if (only[0]) {
                /* each triangle, to see what a wall ray meets where (bars: a paper slit and its solid twin) */
                for (k = 0; k < hit->vectorCount; k++) {
                    const HitVector* hv = &hit->vectors[k];
                    printf("[input]   tri %d: %.3f %.3f %.3f / %.3f %.3f %.3f / %.3f %.3f %.3f, normal %.3f %.3f %.3f\n",
                           (int)k, hv->v0.x, hv->v0.y, hv->v0.z, hv->v1.x, hv->v1.y, hv->v1.z, hv->v2.x, hv->v2.y,
                           hv->v2.z, hv->normal.x, hv->normal.y, hv->normal.z);
                }
                printf("[input]   cull mode %d\n", (int)hit->joint->drawMode->cullMode);
            }
        }
    }
}

static void whereHits(const char* only) {
    whereHitList(TRUE, only);
    whereHitList(FALSE, only);
}

/* where floor [STEP [BELOW]]: a top-down map of the highest surface at each cell
 * (a ray cast down, from height BELOW: a tower's one storey), one character a cell: its height band, ' ' nothing
 * (a pit, outside the map), M Mario. Rows run from -z (up the screen in the
 * field camera) to +z, columns from -x to +x. */
static void whereFloor(s32 step, f32 below) {
    static const char kBands[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    MapWork* mw = mapGetWork();
    const MarioWork* m = marioGetPtr();
    Vec lo = {1e9f, 0.0f, 1e9f}, hi = {-1e9f, 0.0f, -1e9f};
    f32 ylo = 1e9f;
    s32 i, j, k, cols, rows, r, c;
    static f32 sHeights[100 * 100];
    for (i = 0; i < mw->entries->count; i++) {
        MapEntry* map = &mw->entries[i];
        HitEntry* hit = map->hitEntries;
        for (j = 0; j < map->hitNumJoints; j++, hit++) {
            if (hit->flags & (HIT_FLAG_DELETED | HIT_FLAG_OFF)) {
                continue;
            }
            for (k = 0; k < hit->vectorCount; k++) {
                const Vec* v[3] = {&hit->vectors[k].v0, &hit->vectors[k].v1, &hit->vectors[k].v2};
                s32 n;
                for (n = 0; n < 3; n++) {
                    lo.x = v[n]->x < lo.x ? v[n]->x : lo.x, hi.x = v[n]->x > hi.x ? v[n]->x : hi.x;
                    lo.z = v[n]->z < lo.z ? v[n]->z : lo.z, hi.z = v[n]->z > hi.z ? v[n]->z : hi.z;
                }
            }
        }
    }
    if (lo.x > hi.x) {
        printf("[input] where floor: no hit objects\n");
        return;
    }
    if (step < 5) {
        step = 25;
    }
    while ((hi.x - lo.x) / step >= 100 || (hi.z - lo.z) / step >= 100) {
        step *= 2;
    }
    cols = (s32)((hi.x - lo.x) / step) + 1;
    rows = (s32)((hi.z - lo.z) / step) + 1;
    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            f32 x, y, z, dist = below + 3000.0f, nx, ny, nz;
            const f32 px = lo.x + c * step + step * 0.5f, pz = lo.z + r * step + step * 0.5f;
            sHeights[r * cols + c] = hitCheckFilter(NULL, &x, &y, &z, &dist, &nx, &ny, &nz, px, below, pz, 0.0f,
                                                    -1.0f, 0.0f) != NULL
                                         ? y
                                         : -1e9f;
            if (sHeights[r * cols + c] > -1e8f && sHeights[r * cols + c] < ylo) {
                ylo = sHeights[r * cols + c];
            }
        }
    }
    if (ylo < below - 875.0f) {
        /* the bands (36 of them) end at BELOW: a high storey's floors in range, what lies below them '0' */
        ylo = below - 875.0f;
    }
    printf("[input] where floor: x %.0f..%.0f (columns), z %.0f..%.0f (rows), %d units a cell; height bands of 25 "
           "from y %.0f: 0 = %.0f, 1 = %.0f, ..., ' ' none, M Mario\n",
           lo.x, hi.x, lo.z, hi.z, (int)step, ylo, ylo, ylo + 25.0f);
    for (r = 0; r < rows; r++) {
        char line[104];
        for (c = 0; c < cols; c++) {
            const f32 h = sHeights[r * cols + c];
            const f32 cx = lo.x + c * step, cz = lo.z + r * step;
            if (m->position.x >= cx && m->position.x < cx + step && m->position.z >= cz && m->position.z < cz + step) {
                line[c] = 'M';
            } else if (h < -1e8f) {
                line[c] = ' ';
            } else {
                s32 band = (s32)((h - ylo) / 25.0f);
                line[c] = kBands[band < 0 ? 0 : band > 35 ? 35 : band];
            }
        }
        line[cols] = '\0';
        printf("[input] floor z %5.0f |%s|\n", lo.z + r * step, line);
    }
}

/* where words: every saved word that isn't 0, one kind a line (GSWF and LSWF
 * by number, GSW and LSW as number=value): two saves compared line by line */
static void whereWords(void) {
    static const char* const kKinds[] = {"gswf", "lswf"};
    char line[4096];
    size_t n;
    s32 i, k;
    for (k = 0; k < 2; k++) {
        const u32* f = k == 0 ? gp->gswf : gp->lswf;
        const s32 count = k == 0 ? 0x100 * 32 : 0x10 * 32;
        n = (size_t)snprintf(line, sizeof(line), "[input] where words %s:", kKinds[k]);
        for (i = 0; i < count; i++) {
            if (((f[i / 32] >> (i % 32)) & 1) && n < sizeof(line) - 16) {
                n += (size_t)snprintf(line + n, sizeof(line) - n, " %d", (int)i);
            }
        }
        printf("%s\n", line);
    }
    for (k = 0; k < 2; k++) {
        const u8* w = k == 0 ? gp->gsw : gp->lsw;
        const s32 count = k == 0 ? 0x800 : 0x400;
        n = (size_t)snprintf(line, sizeof(line), "[input] where words %s: 0=%d", k == 0 ? "gsw" : "lsw",
                             k == 0 ? (int)gp->gsw0 : (int)w[0]);
        for (i = 1; i < count; i++) {
            if (w[i] != 0 && n < sizeof(line) - 16) {
                n += (size_t)snprintf(line + n, sizeof(line) - n, " %d=%d", (int)i, (int)w[i]);
            }
        }
        printf("%s\n", line);
    }
    fflush(stdout);
}

/* where punies: mri.rel's report (mri_puni.c registers it as it sets its tables up) */
static PortPuniReport sPuniReport;

void portInputSetPuniReport(PortPuniReport report) {
    sPuniReport = report;
}

static void (*sPuniSave)(void); /* save: mri.rel's Puni save, as its Save Blocks run it */

void portInputSetPuniSave(void (*save)(void)) {
    sPuniSave = save;
}

/* wait_npc: the named NPC's position ("any": the first one on the map); FALSE while there is none */
static BOOL waitNpcPos(const char* name, Vec* out) {
    NpcWork* nw = npcGetWorkPtr();
    s32 i;
    /* (a number: its index in the NPC table, as walk_to npc N and `where npcs` give it: a name in Shift-JIS can't
       be written in a row) */
    const int index = name[0] >= '0' && name[0] <= '9' ? atoi(name) : -1;
    for (i = 0; i < nw->total; i++) {
        const NpcEntry* n = &nw->entries[i];
        if (!(n->flags & NPC_FLAG_USED) || n->position.y < -500.0f) {
            continue;
        }
        if (index >= 0 ? i == index : strcmp(name, "any") == 0 || strcmp(n->description, name) == 0) {
            *out = n->position;
            return TRUE;
        }
    }
    return FALSE;
}

/* one wait_hit / wait_npc condition, "HIT x|y|z|r|r2|d >=|<= V" ("npc:NAME ..." an NPC's): it holds now */
static int hitCondHolds(const char* cond) {
    char hit[64], axis[4], op[4];
    float v = 0.0f;
    Vec pos = {0.0f, 0.0f, 0.0f};
    int met = 0;
    if (sscanf(cond, "%63s %3s %3s %f", hit, axis, op, &v) == 4 &&
        (strncmp(hit, "npc:", 4) == 0 ? waitNpcPos(hit + 4, &pos) : walkHitPos(hit, &pos))) {
        const MarioWork* wm = marioGetPtr();
        const int npc = strncmp(hit, "npc:", 4) == 0;
        /* (d: the distance across the floor to Mario: wait_npc NAME d <= R; r, r2: a hit object's turn) */
        const float c = axis[0] == 'r' && !npc ? (axis[1] == '2' ? fmodf(hitTurn(hit), 180.0f) : hitTurn(hit))
                        : axis[0] == 'd' && wm != NULL
                            ? sqrtf((pos.x - wm->position.x) * (pos.x - wm->position.x) +
                                    (pos.z - wm->position.z) * (pos.z - wm->position.z))
                        : axis[0] == 'x' ? pos.x
                        : axis[0] == 'y' ? pos.y
                                         : pos.z;
        if (axis[0] == 'r' && !npc && hitTurn(hit) < 0.0f) {
            return 0; /* (no triangles: no turn) */
        }
        met = op[0] == '>' ? c >= v : c <= v;
        if (npc && (met || sWaitFrames % 60 == 0)) {
            printf("[input] frame %u: wait_npc %s: at %.0f %.0f %.0f%s\n", (unsigned)sFrame, hit + 4, pos.x, pos.y,
                   pos.z, met ? " (there)" : "");
            fflush(stdout);
        }
    }
    return met;
}

/* wait_punies: how many Punies follow Mario now (0 outside the Great Tree), its line into out */
static int punisFollowing(char* out, int size) {
    const char* rel = portRelCurrentName();
    const MarioWork* m = marioGetPtr();
    out[0] = '\0';
    if (sPuniReport == NULL || rel == NULL || strcmp(rel, "mri") != 0 || m == NULL) {
        return 0;
    }
    return sPuniReport(out, size, m->position.x, m->position.z, 150.0f, m->position.y, 40.0f);
}

/* dance: the waltz's last prompt (aji_17.c's port_dance_cue): its buttons, the frame it came, how many so far */
static unsigned sDanceCue;
static u32 sDanceCueFrame;
static int sDanceCues;

static u32 sDanceQuietUntil; /* the story test's idle A off until this frame */

int portInputDanceQuiet(void) {
    return sFrame < sDanceQuietUntil;
}

void portInputDanceCue(unsigned buttons) {
    if (buttons == 0) {
        /* the dance starts (or starts again): quiet until its first prompt, about 7 seconds on */
        sDanceQuietUntil = sFrame + 900;
        printf("[input] frame %u: dance starts\n", (unsigned)sFrame);
        fflush(stdout);
        return;
    }
    sDanceQuietUntil = sFrame + 150; /* (a prompt every 2 seconds: quiet through the next one's window) */
    sDanceCue = buttons;
    sDanceCueFrame = sFrame;
    sDanceCues++;
    printf("[input] frame %u: dance prompt %d: %s\n", (unsigned)sFrame, sDanceCues,
           buttons == PAD_BUTTON_A ? "a" : buttons == PAD_BUTTON_B ? "b" : "x");
    fflush(stdout);
}

/* where mobjs: each map object (switches, blocks, chests, save blocks) */
static void whereMobjs(void) {
    MapObjectWork* wp = portMobjGetWork();
    s32 i;
    for (i = 0; i < wp->count; i++) {
        const MapObjectEntry* m = &wp->entries[i];
        if (m->flags & MOBJ_FLAG_USED) {
            printf("[input] where mobj %d: '%s' (%s) at %.0f %.0f %.0f%s, state %d, timer %d\n", (int)i, m->name,
                   m->animName, m->position.x, m->position.y, m->position.z, m->event != 0 ? ", event" : "",
                   (int)m->state, (int)m->timer);
        }
    }
}

/* where items: each item lying in the field (coins, hearts, keys, badges) */
static void whereItems(void) {
    ItemWork* wp = portItemGetWork();
    s32 i;
    for (i = 0; i < wp->count; i++) {
        const ItemEntry* it = &wp->entries[i];
        if (it->flags & ITEM_FLAG_USED) {
            printf("[input] where item %d: '%s' (item %d, mode %d, status 0x%x) at %.0f %.0f %.0f\n", (int)i, it->name,
                   (int)it->itemId, (int)it->mode, (unsigned)it->status, it->position.x, it->position.y,
                   it->position.z);
        }
    }
}

/* talk_all / mobj_all cutting a script off at its frame cap: the script and
 * every inline event it started (a brother's spawner chain leads to it; the
 * game's own delete leaves those running: an inn's paper loop froze Mario) */
static void sweepCut(s32 id) {
    EventWork* ew = evtGetWork();
    EventEntry* root = NULL;
    s32 i;
    for (i = 0; i < ew->count; i++) {
        if ((ew->entries[i].flags & 1) && ew->entries[i].eventId == id) {
            root = &ew->entries[i];
        }
    }
    for (i = 0; root != NULL && i < ew->count; i++) {
        EventEntry* e = &ew->entries[i];
        EventEntry* up;
        s32 depth = 0;
        if (!(e->flags & 1) || e == root) {
            continue;
        }
        for (up = e; up != NULL && up != root && depth < 64; depth++) {
            up = up->brotherEvent != NULL ? up->brotherEvent : up->waitingEvent;
        }
        if (up == root) {
            evtDeleteID(e->eventId);
        }
    }
    evtDeleteID(id);
}

/* The stick for walking along world direction (dx, dz) at tilt: by the field
 * camera's facing (eye to target), as the stick moves Mario. The usual camera
 * looks down -z (stick right +x, up -z): then exactly the old sums. */
static void walkStick(PADStatus* pad, float dx, float dz, float tilt) {
    const CameraEntry* cam = camGetPtr(CAMERA_3D);
    float fx = 0.0f, fz = -1.0f, fl;
    if (cam != NULL) {
        fx = cam->cameraAt.x - cam->cameraPos.x;
        fz = cam->cameraAt.z - cam->cameraPos.z;
    }
    fl = sqrtf(fx * fx + fz * fz);
    if (fl < 1e-3f || (fabsf(fx) < 0.02f * fl && fz < 0.0f)) {
        pad->stickX = (s8)(dx * tilt);
        pad->stickY = (s8)(-dz * tilt);
        return;
    }
    fx /= fl;
    fz /= fl;
    /* up = forward (fx, fz); right = (-fz, fx) */
    pad->stickX = (s8)((dx * -fz + dz * fx) * tilt);
    pad->stickY = (s8)((dx * fx + dz * fz) * tilt);
}

/* wave_dodge: dou_10's waves. Each is a map object S_nami1..15 that nami_running moves by mapObjTranslate
 * (a tenth of the map's units; parked at y -1000 when idle); it runs west 1.35 a frame in one of four lanes,
 * the near ones (-125, -50) sinking 0.4 a frame from x 200 and gone at 0, the far ones (25, 100) from -340 and
 * gone at -540; it hits Mario (dou_namiatari_check) when |dx| <= w + 20 and |dz| <= w + 10, w 30 shrinking
 * as it sinks from y -5 to -45. */
typedef struct {
    float x, y, z;
} WaveDodge;

static int waveDodgeRead(WaveDodge* out) {
    int i, n = 0;
    for (i = 1; i <= 15; i++) {
        char name[16];
        MapObject* obj;
        snprintf(name, sizeof(name), "S_nami%d", i);
        obj = mapGetMapObj(name);
        if (obj == NULL || !(obj->flags & MAPOBJ_FLAG_TRANSFORM_MTX)) {
            continue;
        }
        out[n].x = obj->transformMtx[0][3] * 10.0f;
        out[n].y = obj->transformMtx[1][3] * 10.0f;
        out[n].z = obj->transformMtx[2][3] * 10.0f;
        if (out[n].y > -500.0f) {
            n++;
        }
    }
    return n;
}

/* The first frame (1..T) a wave hits Mario on a plan: he moves vx a frame in x and towards lane z tz at up to
 * 2 a frame; T+1 when none does. */
static int waveDodgeHitTime(const WaveDodge* w, int n, float mx, float mz, float vx, float tz, int T) {
    int t, i, first = T + 1;
    for (i = 0; i < n; i++) {
        const BOOL nearLane = w[i].z < -10.0f;
        const float sinkAt = nearLane ? 200.0f : -340.0f, endAt = nearLane ? 0.0f : -540.0f;
        float y = w[i].y + 10.0f; /* (its bob, 5 sin - 5, taken at its top: the higher, the wider) */
        float x = w[i].x;
        float z = mz;
        float px = mx;
        for (t = 1; t < first; t++) {
            float ww = 30.0f;
            x -= 1.35f;
            if (x > 840.0f) {
                /* (a new one, from 1040, rising from -50 to 0 at 0.35 a frame) */
                y = y + 0.35f > 0.0f ? 0.0f : y + 0.35f;
            }
            if (x < sinkAt) {
                y -= 0.4f;
            }
            if (x < endAt || (x <= 840.0f && y <= -45.0f)) {
                break;
            }
            px += vx;
            z += tz > z ? (tz - z > 2.0f ? 2.0f : tz - z) : (z - tz > 2.0f ? -2.0f : tz - z);
            if (y <= -45.0f) {
                continue;
            }
            if (y <= -5.0f) {
                ww *= (50.0f + y) / 45.0f;
            }
            if (fabsf(x - px) <= ww + 20.0f + 6.0f && fabsf(w[i].z - z) <= ww + 10.0f + 6.0f) {
                first = t;
                break;
            }
        }
    }
    return first;
}

/* firebar_to: las_04's fire bars (rels/las/src/las_04.c). Each bar is an event blocked in
 * CALL(firebar_entry, PTR(&firebardesc[k])) whose userdatap[0] is its work, _mapAlloc'd; found by that shape
 * (one parameter left, the work in the map heap and its setup the call's argument). The layouts below are
 * las_04.c's own. Type 0 turns about its pivot (balls at radius + i spacing, angle stepped by
 * speed (1 + hitCount / 10) a frame); type 1 slides along x (grows, slides to endX, shrinks, restarts).
 * A bar hits Mario (_firebar_hitCheck2) when he is near its height (above it by under 12 scale, or below by
 * under his box's height) and inside the capsule from its first ball to its last (r = 10 + box x along it,
 * box x / 2 + 5 scale across). */
typedef struct {
    s32 pose;
    Vec pos;
} FbBall;
typedef struct {
    u8 type, count, pad_2[2];
    Vec pos;
    f32 spacing, ballSize, speed;
    void* callback;
    f32 angleOrEndX, radius;
} FbSetup;
typedef struct {
    u8 type, count;
    u16 flags;
    Vec pos;
    f32 prevAngle, angle, speed, spacing, ballSize, scale, endX, radius;
    void* callback;
    s32 hitCount, sfxId, state;
    f32 shadowAngle;
    FbBall* balls;
    FbSetup* setup;
} FbWork;
extern void* mapalloc_base_ptr;
extern u32 mapalloc_size;

static BOOL fbInHeap(const void* p, size_t n) {
    const char* b = (const char*)mapalloc_base_ptr;
    return b != NULL && (const char*)p >= b && (const char*)p + n <= b + mapalloc_size;
}

static int fbRead(FbWork** out, int max) {
    EventWork* ew = evtGetWork();
    int i, n = 0;
    if (gp == NULL || strncmp(gp->currentMapName, "las_04", 6) != 0) {
        return 0;
    }
    for (i = 0; i < ew->count && n < max; i++) {
        EventEntry* e = &ew->entries[i];
        FbWork* fw;
        if (!(e->flags & 1) || e->opcode != OPCODE_USER_FUNC || e->blocked != 1 || e->params != 1 ||
            e->args == NULL) {
            continue;
        }
        fw = (FbWork*)e->userdatap[0];
        if (fw == NULL || !fbInHeap(fw, sizeof(FbWork)) || (void*)fw->setup != (void*)(uintptr_t)e->args[0] ||
            fw->setup == NULL || fw->type > 1 || fw->count < 2 || fw->count > 16 ||
            !fbInHeap(fw->balls, fw->count * sizeof(FbBall))) {
            continue;
        }
        if (fw->flags & 8) {
            continue; /* (jumped over ten times: going) */
        }
        out[n++] = fw;
    }
    return n;
}

/* One bar's capsule t frames on (t >= 1): its first ball, its direction and length, and whether it can hit */
typedef struct {
    float x0, z0, ux, uz, len, y, scale;
    BOOL live;
} FbAt;

#define FB_H 300   /* plan horizon (frames) */
#define FB_J 64    /* a jump's frames at most */
#define FB_S 512   /* path steps (FB_BACK of them behind him) */
#define FB_BACK 40
#define FB_MAXBARS 12

static FbAt sFbAt[FB_H + FB_J + 2][FB_MAXBARS];
static u16 sFbOver[FB_H + FB_J + 2][FB_S]; /* bars whose capsule holds Mario at (t, s) */
static u8 sFbAct[FB_H + 1][FB_S];          /* how (t, s) was reached: 0 not, 1 forward, 2 stopped, 3 back,
                                              4 a jump forward, 5 a jump in place */
static s16 sFbPrevS[FB_H + 1][FB_S];
static s16 sFbPrevT[FB_H + 1][FB_S];
static float sFbProf[FB_J + 1]; /* a jump's height over its take-off, frames 1..sFbJ from the A press */
static float sFbAdv[FB_J + 1];  /* a jump forward's way along the line so far, frames 1..sFbJ */
static int sFbJ;                /* its frames (until he stands again) */
static BOOL sFbMeasured;        /* sFbProf measured in this run (else the guess fbProfGuess put there) */
static BOOL sFbAdvMeasured;     /* sFbAdv likewise */
static int sFbMinS;             /* the plan's lowest step (FB_BACK: a wall behind him, no backing off) */
#define FB_TILT 127.0f          /* the stick: full, so he runs (100 is 54 after PADClamp, under 55: a walk) */
#define FB_LAND 2               /* frames after a jump's landing he is planned to stay where he lands */
#define FB_MARGIN 8.0f          /* the capsules' margin */
#define FB_NOFLOOR (-9000.0f)
static float sFbGy[FB_S]; /* each step's floor (a ray down from 45 over his own; FB_NOFLOOR: none, a pit) */
/* Vivian's Veil (X; party_vivian.c vivian_use): from the press, D frames to her use (vivianGetStatus 1: the bars'
 * hit checks skip him, las_04.c), K to hidden (2: X again rises), then R from that X until he stands with the keys
 * again (3, rising: hittable). He stands still all the while. The sliding bar at 15 can't be jumped (his peak 27
 * over the -10 floor: a hit within 12 above it or 37 under): it is waited out under the Veil. Guessed below,
 * measured on the first. */
static int sFbVeilD = 3, sFbVeilK = 50, sFbVeilR = 50;
static BOOL sFbVeilMeasured;
static const int sFbVeilHold[5] = {1, 20, 40, 60, 90}; /* the plan's choices of frames hidden */

static void fbProfGuess(float v) {
    int f;
    /* (3 frames' crouch, then up ~50 and down, at his run's speed: replaced by the first jumps measured) */
    sFbJ = 30;
    for (f = 0; f <= FB_J; f++) {
        const float u = ((float)f - 16.5f) / 13.5f;
        sFbProf[f] = f <= 3 || f >= sFbJ ? 0.0f : 50.0f * (1.0f - u * u);
        if (sFbProf[f] < 0.0f) {
            sFbProf[f] = 0.0f;
        }
        sFbAdv[f] = f <= 3 ? 0.0f : (float)(f - 3) * v;
    }
}

static void fbAtSet(FbAt* o, float x0, float z0, float x1, float z1, float y, float scale, BOOL live) {
    const float dx = x1 - x0, dz = z1 - z0;
    o->len = sqrtf(dx * dx + dz * dz);
    o->x0 = x0;
    o->z0 = z0;
    o->ux = o->len > 1e-3f ? dx / o->len : 0.0f;
    o->uz = o->len > 1e-3f ? dz / o->len : 0.0f;
    o->y = y;
    o->scale = scale;
    o->live = live && o->len > 1e-3f;
}

/* sFbAt[t]: each bar as it is checked against Mario after his t-th move from now. The frame runs the events
 * (evtmgrMain: the bar's update and its hit check) BEFORE marioMain, so this frame's check meets Mario where he
 * stands now and the check that meets his t-th move is the next frame's t-th: a turning bar at angle + t speed (its
 * balls are placed before the angle steps), a sliding bar after t + 1 of its updates. */
static void fbFuture(FbWork* const* bars, int n, int T) {
    int b, t;
    for (b = 0; b < n; b++) {
        const FbWork* w = bars[b];
        const float last = (float)(w->count - 1);
        if (w->type == 0) {
            const float sp = w->speed * (1.0f + (float)w->hitCount / 10.0f);
            for (t = 1; t <= T; t++) {
                const float a = w->angle + (float)t * sp;
                const float s = sinf(a), c = cosf(a);
                const float r0 = w->radius, r1 = w->scale * (last * w->spacing) + w->radius;
                fbAtSet(&sFbAt[t][b], w->pos.x + r0 * s, w->pos.z - r0 * c, w->pos.x + r1 * s, w->pos.z - r1 * c,
                        w->pos.y, w->scale, !(w->flags & 2));
            }
        } else {
            int state = w->state;
            float scale = w->scale, x = w->pos.x;
            for (t = 0; t <= T; t++) { /* (t 0: this frame's update, met where he stands now: not stored) */
                switch (state) {
                    case 0:
                        scale += 0.05f;
                        if (scale > 1.0f) {
                            scale = 1.0f;
                            state++;
                        }
                        break;
                    case 1:
                        if (fabsf(x - w->endX) < 20.0f * fabsf(w->speed)) {
                            state++;
                        }
                        break;
                    case 2:
                        scale -= 0.05f;
                        if (scale < 0.0f) {
                            x = w->setup->pos.x;
                            state = 0;
                        }
                        break;
                }
                x += w->speed;
                if (t > 0) {
                    fbAtSet(&sFbAt[t][b], x, w->pos.z, x, w->pos.z + last * w->spacing, w->pos.y, 1.0f,
                            state == 1 && !(w->flags & 2));
                }
            }
        }
    }
}

static BOOL fbCapsule(const FbAt* a, float mx, float mz, float boxX, float margin) {
    float rx, rz, dp, ds, r;
    if (!a->live) {
        return FALSE;
    }
    rx = mx - a->x0;
    rz = mz - a->z0;
    dp = a->ux * rx + a->uz * rz;
    ds = -a->uz * rx + a->ux * rz; /* (side = dir x up) */
    r = 10.0f + boxX;
    return dp > -r / 2.0f - margin && dp <= r / 2.0f + a->len + margin &&
           fabsf(ds) <= boxX / 2.0f + 5.0f * a->scale + margin;
}

static BOOL fbNear(const FbAt* a, float marioY, float boxY) {
    const float dy = marioY - a->y;
    return dy > 0.0f ? dy < 0.8f * (15.0f * a->scale) + 3.0f : fabsf(dy) < boxY + 3.0f;
}

/* Is (t, s) hit with Mario at height y? */
static BOOL fbHit(int t, int s, int nb, float y, float boxY) {
    const u16 m = sFbOver[t][s];
    int b;
    if (m == 0) {
        return FALSE;
    }
    for (b = 0; b < nb; b++) {
        if ((m & (1u << b)) && fbNear(&sFbAt[t][b], y, boxY)) {
            return TRUE;
        }
    }
    return FALSE;
}

/* A step's floor: the highest one a ray down from y meets within 300 (FB_NOFLOOR: none, a pit) */
static float fbGround(float x, float y, float z) {
    f32 hx, hy, hz, dist = 300.0f, nx, ny, nz;
    if (hitCheckFilter(NULL, &hx, &hy, &hz, &dist, &nx, &ny, &nz, x, y, z, 0.0f, -1.0f, 0.0f) == NULL) {
        return FB_NOFLOOR;
    }
    return hy;
}

/* firebar_to's plan: Mario at step FB_BACK of the line through him to the goal (a step: v), each frame
 * forward, stopped or back, a jump (sFbJ frames, forward or in place), or (veil: Vivian out) the Veil, hidden for
 * one of sFbVeilHold's lengths; the earliest arrival at goal step g with no hit, else the furthest step still unhit
 * at the horizon, else the longest unhit. Each step on its own floor (sFbGy: off a ledge he is lower; a pit or a
 * rise over 20 is not walked into). The first move's code (1-6 as sFbAct); *arrive: the frame it arrives (-1: not
 * in the horizon); *farS: the step it ends at. */
static int fbPlan(FbWork* const* bars, int nb, float px, float pz, float ux, float uz, float v, int g, float gy,
                  float boxX, float boxY, BOOL veil, int* arrive, int* farS) {
    const int J = sFbJ;
    int t, s, k, bestT = 0, bestS = FB_BACK, goalT = -1, goalS = -1, act = 2;
    if (g > FB_S - 1) {
        g = FB_S - 1;
    }
    for (s = 0; s < FB_S; s++) {
        const float d = (float)(s - FB_BACK) * v;
        sFbGy[s] = s == FB_BACK ? gy : fbGround(px + ux * d, gy + 45.0f, pz + uz * d);
    }
    fbFuture(bars, nb, FB_H + J + 1);
    for (t = 1; t <= FB_H + J + 1; t++) {
        for (s = 0; s < FB_S; s++) {
            const float d = (float)(s - FB_BACK) * v;
            const float mx = px + ux * d, mz = pz + uz * d;
            u16 m = 0;
            int b;
            if (s < FB_BACK - t - 2 || s > FB_BACK + 2 * t + 2) {
                sFbOver[t][s] = 0; /* (out of his reach by then) */
                continue;
            }
            for (b = 0; b < nb; b++) {
                if (fbCapsule(&sFbAt[t][b], mx, mz, boxX, FB_MARGIN)) {
                    m |= (u16)(1u << b);
                }
            }
            sFbOver[t][s] = m;
        }
    }
    memset(sFbAct, 0, sizeof(sFbAct));
    sFbAct[0][FB_BACK] = 2;
    for (t = 0; t < FB_H && goalT < 0; t++) {
        BOOL any = FALSE;
        for (s = 0; s < FB_S; s++) {
            static const int dS[3] = {1, 0, -1};
            const float g0 = sFbGy[s];
            if (sFbAct[t][s] == 0) {
                continue;
            }
            any = TRUE;
            if (s >= g) {
                goalT = t;
                goalS = s;
                break;
            }
            if (t > bestT || (t == bestT && s > bestS)) {
                bestT = t;
                bestS = s;
            }
            for (k = 0; k < 3; k++) {
                const int ns = s + dS[k];
                if (ns < sFbMinS || ns >= FB_S || sFbAct[t + 1][ns] != 0 || sFbGy[ns] <= FB_NOFLOOR ||
                    sFbGy[ns] > g0 + 20.0f || fbHit(t + 1, ns, nb, sFbGy[ns], boxY)) {
                    continue;
                }
                sFbAct[t + 1][ns] = (u8)(k + 1);
                sFbPrevS[t + 1][ns] = (s16)s;
                sFbPrevT[t + 1][ns] = (s16)t;
            }
            for (k = 0; k < 2; k++) {
                const int adv = k == 0 ? 1 : 0;
                const int lt = t + J + FB_LAND, ls = s + adv * (int)(sFbAdv[J] / v + 0.5f);
                int f;
                BOOL ok = J > 0 && lt <= FB_H && ls < FB_S && sFbAct[lt][ls] == 0 && sFbGy[ls] > FB_NOFLOOR &&
                          sFbGy[ls] <= g0 + 20.0f;
                for (f = 1; ok && f <= J + FB_LAND; f++) {
                    const int fs = s + adv * (int)(sFbAdv[f <= J ? f : J] / v + 0.5f);
                    float y;
                    ok = fs < FB_S;
                    if (ok) {
                        /* (in the air his take-off's height and the jump's; over a lower floor no lower than it) */
                        y = f < J ? g0 + sFbProf[f] : sFbGy[ls];
                        if (f < J && sFbGy[fs] > y) {
                            y = sFbGy[fs];
                        }
                        ok = !fbHit(t + f, fs, nb, y, boxY);
                    }
                }
                if (ok) {
                    sFbAct[lt][ls] = (u8)(4 + k);
                    sFbPrevS[lt][ls] = (s16)s;
                    sFbPrevT[lt][ls] = (s16)t;
                }
            }
            for (k = 0; veil && k < 5; k++) {
                /* the Veil: hittable until her use starts (D), then not until his X to rise (K + hold), then
                   hittable again while he rises (R), standing where he is */
                const int up = t + sFbVeilK + sFbVeilHold[k], lt = up + sFbVeilR + FB_LAND;
                int f;
                BOOL ok = lt <= FB_H && sFbAct[lt][s] == 0;
                for (f = t + 1; ok && f < t + sFbVeilD; f++) {
                    ok = !fbHit(f, s, nb, g0, boxY);
                }
                for (f = up + 1; ok && f <= lt; f++) {
                    ok = !fbHit(f, s, nb, g0, boxY);
                }
                if (ok) {
                    sFbAct[lt][s] = 6;
                    sFbPrevS[lt][s] = (s16)s;
                    sFbPrevT[lt][s] = (s16)t;
                }
            }
        }
        if (!any) {
            break;
        }
    }
    if (goalT < 0) {
        for (s = FB_S - 1; s >= 0; s--) {
            if (sFbAct[FB_H][s] != 0) {
                bestT = FB_H;
                bestS = s;
                break;
            }
        }
    }
    *arrive = goalT;
    t = goalT >= 0 ? goalT : bestT;
    s = goalT >= 0 ? goalS : bestS;
    *farS = s - FB_BACK;
    while (t > 0) {
        const int pt = sFbPrevT[t][s], ps = sFbPrevS[t][s];
        act = sFbAct[t][s];
        t = pt;
        s = ps;
    }
    return act;
}

/* The Veil's rise is safe now: none of the bars on him from his X to rise until he stands with the keys */
static BOOL fbRiseSafe(FbWork* const* bars, int nb, float mx, float my, float mz, float boxX, float boxY) {
    const int T = sFbVeilR + FB_LAND + 1;
    int t, b;
    fbFuture(bars, nb, T);
    for (t = 1; t <= T; t++) {
        for (b = 0; b < nb; b++) {
            if (fbCapsule(&sFbAt[t][b], mx, mz, boxX, FB_MARGIN) && fbNear(&sFbAt[t][b], my, boxY)) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

/* walk_to HIT: where hit object HIT is; else, for an exit whose bero table
 * gives its place, there. FALSE: no such hit object. */
/* a hit object's turn in the screen's plane (X, Y), 0..360: its first triangle's first corner about its centre
   (wait_hit HIT r: aji_13's clockwork platforms turn in place, their centre still); -1 none */
static float hitTurn(const char* name) {
    const HitEntry* hit = hitNameToPtr(name);
    Vec c;
    float a;
    if (hit == NULL || hit->vectorCount <= 0 || hit->vectors == NULL) {
        return -1.0f;
    }
    hitObjGetPos(name, &c);
    a = atan2f(hit->vectors[0].v0.y - c.y, hit->vectors[0].v0.x - c.x) * (180.0f / 3.14159265f);
    return a < 0.0f ? a + 360.0f : a;
}

static BOOL walkHitPos(const char* name, Vec* to) {
    s32 i;
    if (hitNameToPtr(name) != NULL) {
        hitObjGetPos(name, to);
        return TRUE;
    }
    for (i = 0; i < (s32)(sizeof(BeroINFOARR) / sizeof(BeroINFOARR[0])); i++) {
        const BeroEntry* b = BeroINFOARR[i];
        if (b != NULL && b->hitName != NULL && strcmp(b->hitName, name) == 0 && b->centerPosition != BERO_POS_AUTO) {
            to->x = (f32)b->centerPosition;
            to->y = (f32)b->centerPositionY;
            to->z = (f32)b->centerPositionZ;
            return TRUE;
        }
    }
    return FALSE;
}

static const char* sweepName(void) {
    return sSweepKind == 1 ? "talk_all" : sSweepKind == 2 ? "mobj_all" : "tattle_all";
}

static void applyScriptSteps(PADStatus* pad) {
    const Step* s;
    if (!portInputActive()) {
        return;
    }
    sFrame++;
    {
        const BOOL in = gp != NULL && gp->inBattle;
        if (in && !sBattleWasIn) {
            sBattleStarts++;
            sBattleStartFrame = sFrame;
        }
        sBattleWasIn = in;
    }
    if (sState == 1 && getenv("TTYD_MAP") == NULL) {
        sState = 2;
    }
    if (sState != 2) {
        return;
    }
    if (sMapMusicArea[0] != '\0') {
        portMapMusicPlace(sMapMusicArea); /* (map_music: the glove on the place, a frame of the map) */
    }
    if (sSweepKind != 0) {
        /* talk_all / mobj_all */
        memset(&pad[0], 0, sizeof(pad[0]));
        pad[0].err = PAD_ERR_NONE;
        /* a talk that changes the map (a ride, a door): stop at once, while the map is still loading,
         * without the key-on below: the map change reset Mario's and the partners' key locks already,
         * and one more key-on left them at -1, locked in the new room */
        if (gp == NULL || strncmp(gp->currentMapName, sSweepMap, sizeof(sSweepMap)) != 0 ||
            seqGetSeq() == SEQ_MAP_CHANGE) {
            printf("[input] %s: the map changed, stopping (%d run)\n", sweepName(),
                   (int)sSweepDone);
            fflush(stdout);
            sSweepKind = 0;
            return;
        }
        if (sSweepEvt >= 0) {
            const BOOL running = evtCheckID(sSweepEvt);
            if (running && ++sSweepFrames <= sSweepMax) {
                int sel = 0, num = 0;
                const char* tag = NULL;
                /* (a choice taking keys: A on what the cursor or the automatic answer is on, never B, which
                   cancels it as its last option: Whacka's "Fight me?" read No when a B landed on the yes/no,
                   postgame_whacka) */
                const int choice = portMsgWaiting(&sel, &num, &tag) == 2;
                if (sSweepFrames % 20 < 2) {
                    pad[0].button = PAD_BUTTON_A;
                } else if (!choice && sSweepFrames % 90 >= 45 && sSweepFrames % 90 < 47) {
                    pad[0].button = PAD_BUTTON_B;
                }
                return;
            }
            if (running) {
                printf("[input] %s %d: still running after %d frames\n", sSweepKind == 2 ? "mobj" : sSweepKind == 3 ? "tattle" : "talk",
                       (int)sSweepIndex, (int)sSweepMax);
                sweepCut(sSweepEvt);
            }
            if (sSweepKind != 2 && sSweepNpc != NULL && (sSweepNpc->flags & NPC_FLAG_USED)) {
                evtStartID(sSweepNpc->regularEvtId);
            }
            marioKeyOn();
            partyKeyOn();
            sweepTattleUse(0);
            sSweepEvt = -1;
            sSweepDone++;
            sSweepIndex++;
            if (sSweepOne >= 0) {
                sSweepIndex = 1 << 30; /* talk NAME: that one only */
            }
            return; /* a frame between items */
        }
        for (;;) {
            EventEntry* e = NULL;
            if (sSweepKind == 3 && sSweepIndex == npcGetWorkPtr()->total) {
                /* last, the map's own Tattle (no NPC: msg_kuri_map, or the block or sign in front) */
                printf("[input] tattle: the map\n");
                marioKeyOff();
                partyKeyOff();
                e = evtEntryType(kurio_msg_evt, 0, 0, 26);
                marioStSystemLevel(1);
                sweepTattleUse(1);
                e->lwData[0] = 0;
                sSweepNpc = NULL;
            } else if (sSweepKind == 1 || sSweepKind == 3) {
                NpcWork* wp = npcGetWorkPtr();
                NpcEntry* npc;
                if (sSweepIndex >= wp->total) {
                    if (sSweepKind == 3 && sSweepIndex == wp->total) {
                        continue; /* (the map's, above) */
                    }
                    break;
                }
                npc = &wp->entries[sSweepIndex];
                /* parked out of reach (scripts put unused NPCs at y -1000):
                 * a player cannot talk to them, and their scripts may need
                 * set-up that only comes with placing them */
                if (!(npc->flags & NPC_FLAG_USED) || npc->talkEvt == NULL || npc->position.y < -500.0f) {
                    sSweepIndex++;
                    continue;
                }
                printf("[input] %s %d: '%s'\n", sSweepKind == 3 ? "tattle" : "talk", (int)sSweepIndex, npc->description);
                evtStopID(npc->regularEvtId);
                marioKeyOff();
                partyKeyOff();
                if (sSweepKind == 3) {
                    /* as her ability does for the NPC in front of Mario (kuribo_use) */
                    e = evtEntryType(kurio_msg_evt, 0, 0, 26);
                    marioStSystemLevel(1);
                    sweepTattleUse(1);
                    e->lwData[0] = (EvtWord)npc;
                } else {
                    e = evtEntry(npc->talkEvt, 0, 0);
                    e->wNpcEventType = 6;
                    e->ownerNPC = npc;
                }
                sSweepNpc = npc;
            } else {
                MapObjectWork* wp = portMobjGetWork();
                MapObjectEntry* mobj;
                if (sSweepIndex >= wp->count) {
                    break;
                }
                mobj = &wp->entries[sSweepIndex];
                if (!(mobj->flags & MOBJ_FLAG_USED) || mobj->event == 0) {
                    sSweepIndex++;
                    continue;
                }
                printf("[input] mobj %d: '%s'\n", (int)sSweepIndex, mobj->name);
                e = mobjRunEvent(mobj, (EvtWord*)mobj->event);
            }
            fflush(stdout);
            if (e == NULL) {
                sSweepIndex++;
                continue;
            }
            sSweepEvt = e->eventId;
            sSweepFrames = 0;
            return;
        }
        printf("[input] %s: %d run\n", sweepName(), (int)sSweepDone);
        fflush(stdout);
        sSweepKind = 0;
    }
    if (sWalkFrames >= 0) {
        /* walk_to: the stick towards the hit object until the map changes,
         * or towards the point until Mario is there */
        const Step* w = &sSteps[sCur];
        const BOOL point = w->stickX != 0;
        MarioWork* m = marioGetPtr();
        Vec to = {0.0f, 0.0f, 0.0f};
        float dx, dz, len, reach = 10.0f;
        if (gp == NULL || strcmp(gp->currentMapName, sWalkMap) != 0) {
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            printf("[input] frame %u: walk_to: reached (map %s) after %d frames\n", (unsigned)sFrame,
                   gp != NULL ? gp->currentMapName : "", (int)sWalkFrames);
            fflush(stdout);
            sWalkFrames = -1;
            return;
        }
        if (seqGetSeq() == SEQ_MAP_CHANGE) {
            sWalkReload = TRUE;
        }
        if (seqGetSeq() != SEQ_GAME) {
            /* a battle on the way (an enemy touched): the pad left to it (and
             * to the battle hooks), the frames not counted; the walk goes on
             * after it */
            sWalkBattle = sWalkBattle || seqGetSeq() == SEQ_BATTLE;
            return;
        }
        if (sWalkReload) {
            /* an exit back into the same map: the walk ends there too */
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            printf("[input] frame %u: walk_to: reached (map %s, reloaded) after %d frames\n", (unsigned)sFrame,
                   gp->currentMapName, (int)sWalkFrames);
            fflush(stdout);
            sWalkFrames = -1;
            return;
        }
        if (w->stickX == 7) {
            /* breathe [MAX]: no stick; B held while an NPC is ahead within the flame's reach at his height (a
             * new press first: kpa_stay/kpa_walk start the breath on B's trigger; held, it goes on); released
             * otherwise. Done when no NPC is within 250 for 30 frames running. */
            NpcWork* nw = npcGetWorkPtr();
            const float face = (m->displayDirection >= 90.0f && m->displayDirection <= 270.0f) ? 1.0f : -1.0f;
            /* small Bowser (level 0, scale 0.3: kpaFireEntry2) burnt a Koopa only ~60 ahead (ch2y, kpa_02); B held
             * from 150 out, the breath's effect ran out before the foe came in, and a held B starts no new one */
            const BOOL smallBowser = kpaGetLevel() == 0;
            const float reach = smallBowser ? 70.0f : 150.0f;
            static s32 sBreathHeld, sBreathRest;
            BOOL inReach = FALSE, nearBy = FALSE;
            s32 i;
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            if (sWalkFrames <= 0) {
                sBreathHeld = 0;
                sBreathRest = 0;
            }
            if (++sWalkFrames > w->waitMax) {
                printf("[input] frame %u: walk_to breathe: not reached in %d frames (Bowser at %.0f %.0f)\n",
                       (unsigned)sFrame, (int)w->waitMax, m->position.x, m->position.y);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            for (i = 0; i < nw->total; i++) {
                const NpcEntry* n = &nw->entries[i];
                float ahead;
                if (!(n->flags & NPC_FLAG_USED) || n->position.y < -500.0f) {
                    continue;
                }
                ahead = (n->position.x - m->position.x) * face;
                if (fabsf(n->position.x - m->position.x) < 250.0f && fabsf(n->position.y - m->position.y) < 250.0f) {
                    nearBy = TRUE;
                }
                if (ahead > 0.0f && ahead < reach && fabsf(n->position.y - m->position.y) < 30.0f) {
                    inReach = TRUE;
                }
                if (sWalkFrames % 30 == 1) {
                    printf("[input] frame %u: breathe: npc %d '%s' at %.0f %.0f, Bowser at %.0f %.0f facing %s%s\n",
                           (unsigned)sFrame, (int)i, n->description, n->position.x, n->position.y, m->position.x,
                           m->position.y, face > 0.0f ? "east" : "west",
                           ahead > 0.0f && ahead < reach && fabsf(n->position.y - m->position.y) < 30.0f
                               ? ": in reach" : "");
                    fflush(stdout);
                }
            }
            sWalkStuck = nearBy ? 0 : sWalkStuck + 1;
            if (sWalkStuck >= 30) {
                printf("[input] frame %u: walk_to breathe: reached (no NPC near) after %d frames\n",
                       (unsigned)sFrame, (int)sWalkFrames);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            if (smallBowser) {
                /* small Bowser: B held 40 frames at most, then let go 10 (the breath's close takes 6 frames: a
                 * fresh press after it starts a new one), and let go as soon as nothing is in reach */
                if (sBreathRest > 0) {
                    sBreathRest--;
                } else if (inReach && seqGetSeq() == SEQ_GAME) {
                    pad[0].button = PAD_BUTTON_B;
                    if (++sBreathHeld >= 40) {
                        sBreathHeld = 0;
                        sBreathRest = 10;
                    }
                } else if (sBreathHeld > 0) {
                    sBreathHeld = 0;
                    sBreathRest = 10;
                }
            } else if (inReach && seqGetSeq() == SEQ_GAME) {
                /* a new press every 90 frames (each breath lasts at least 400 ms after its 14-frame wind-up) */
                if (sWalkFrames % 90 != 0) {
                    pad[0].button = PAD_BUTTON_B;
                }
            }
            return;
        }
        if (w->stickX == 5) {
            /* swim_to X Y [MAX] [fire]: Bowser under water (kpa_03): the stick towards X; a stroke (A, a new
             * press every 6 frames) while he is below Y, so he rides between Y and a stroke's rise (~45) above
             * it. Stuck (a wall): 40 frames of strokes, then 40 without (he sinks), by turns. fire: B at an NPC
             * close ahead (the Bloopers, the falling minions); a "swim_to: at" line every 60 frames. At X the stick is pushed back one frame: a swimmer's speed holds without
             * the stick, the opposite one stops him. */
            static u32 sSwimFiredAt; /* the frame of his last breath (it stops him: not a wall) */
            float tx = 0.0f, ty = 0.0f;
            const BOOL fire = strstr(w->name, "fire") != NULL;
            BOOL stroke;
            (void)sscanf(w->name, "%f %f", &tx, &ty);
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            dx = tx - m->position.x;
            if (fabsf(dx) < 10.0f) {
                walkStick(&pad[0], dx > 0.0f ? -1.0f : 1.0f, 0.0f, 100.0f);
                printf("[input] frame %u: swim_to: reached (%.0f %.0f) after %d frames\n", (unsigned)sFrame,
                       m->position.x, m->position.y, (int)sWalkFrames);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            if (++sWalkFrames > w->waitMax) {
                printf("[input] frame %u: walk_to %s: not reached in %d frames (swim_to: Bowser at %.0f %.0f)\n",
                       (unsigned)sFrame, w->name, (int)w->waitMax, m->position.x, m->position.y);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            if (!(seqGetSeq() == SEQ_GAME && marioChkKey())) {
                return;
            }
            if (fire) {
                /* A foe ahead (a Blooper): over it, not into it. He strokes until he is 50 above it, swims on
                   while he is over it (35 above) and back while he isn't, and once it is under him (25 ahead) he
                   sinks onto it: a sinking Bowser above a foe stomps it (kpaEnemyHitChk 1), any other touch takes
                   his power down (small Bowser: his breath reaches about 20, and the next touch is the end).
                   Online 59e (every run 12-09..12-12): the first swim along the bottom ran into the first Blooper
                   at -1089 61 (small Bowser from there), then the second Blooper got him at about 210 130 as
                   his little breaths went nowhere. */
                static s32 sSwimHeld;  /* frames spent on foes this swim */
                NpcWork* nw = npcGetWorkPtr();
                const NpcEntry* foe = NULL;
                const float dir = dx > 0.0f ? 1.0f : -1.0f;
                float foeAhead = 0.0f;
                s32 i, foeI = -1;
                if (sWalkFrames <= 1) {
                    sSwimHeld = 0;
                }
                for (i = 0; i < nw->total; i++) {
                    const NpcEntry* n = &nw->entries[i];
                    const float ahead = (n->position.x - m->position.x) * dir;
                    /* (z 200: burnt, on its way off the screen: enemy_2d_common_dead_event) */
                    if ((n->flags & NPC_FLAG_USED) && !(n->jumpFlags & NPC_STATUS_DEAD) && n->position.y > -500.0f &&
                        n->position.z < 100.0f && ahead > 10.0f && ahead < 230.0f &&
                        fabsf(n->position.y - m->position.y) < 140.0f && (foe == NULL || ahead < foeAhead)) {
                        foe = n;
                        foeAhead = ahead;
                        foeI = i;
                    }
                }
                if (foe != NULL && sSwimHeld < 900) {
                    const float above = m->position.y - foe->position.y; /* + he is higher */
                    sSwimHeld++;
                    if (sSwimHeld == 1 || sWalkFrames % 20 == 0) {
                        printf("[input] frame %u: swim_to: foe npc %d '%s' (%.0f %.0f), Bowser at %.0f %.0f%s\n",
                               (unsigned)sFrame, (int)foeI, foe->description, foe->position.x, foe->position.y,
                               m->position.x, m->position.y, above > 35.0f ? ", over it" : "");
                        fflush(stdout);
                    }
                    if (above < 50.0f && m->position.y < 270.0f && sWalkFrames % 6 < 2 &&
                        !(above > 0.0f && foeAhead < 25.0f)) {
                        pad[0].button = PAD_BUTTON_A;
                    }
                    if (above > 35.0f || foeAhead > 130.0f) {
                        walkStick(&pad[0], dir, 0.0f, 100.0f);
                    } else {
                        walkStick(&pad[0], -dir, 0.0f, 100.0f);
                    }
                    sWalkPrev = m->position;
                    sWalkStuck = 0;
                    return;
                }
            }
            walkStick(&pad[0], dx > 0.0f ? 1.0f : -1.0f, 0.0f, 100.0f);
            if (sWalkFrames % 20 == 0) {
                /* (stopped by his own breath, not a wall: no stuck turns of strokes and sinking for it. Online
                   59e (fix1210c, both swims): a breath at a Blooper 157 ahead stopped him at 183 144, read as
                   stuck, he sank to 75 by turns, firing at it from below, and the Blooper reached him there) */
                const BOOL breath = sSwimFiredAt != 0 && sFrame - sSwimFiredAt <= 40u;
                sWalkStuck = !breath && fabsf(m->position.x - sWalkPrev.x) < 4.0f ? sWalkStuck + 1 : 0;
                sWalkPrev = m->position;
                if (sWalkStuck == 1) {
                    printf("[input] frame %u: swim_to: stuck at %.0f %.0f\n", (unsigned)sFrame, m->position.x,
                           m->position.y);
                    fflush(stdout);
                }
            }
            stroke = sWalkStuck > 0 ? ((sWalkStuck - 1) / 2) % 2 == 0 : m->position.y < ty;
            if (stroke && m->position.y < 270.0f && sWalkFrames % 6 < 2) {
                /* (never near the surface, 370: an A there jumps him out, and his fall back in starts the swim
                   over from a standstill) */
                pad[0].button = PAD_BUTTON_A;
            }
            if (fire && sWalkFrames % 4 == 0 && (sSwimFiredAt == 0 || sFrame - sSwimFiredAt >= 40u)) {
                /* his breath only at an NPC close ahead (it stops him): a Blooper, a falling minion. Looked for
                   every 4 frames, a breath at most every 40: looked for only every 40th frame, a Blooper coming at
                   him closed the 130 of reach between two looks (both swims, rel1210h: about 145 ahead at one
                   look, 21 at the next, his breath too late and the Blooper on him) */
                NpcWork* nw = npcGetWorkPtr();
                s32 i;
                for (i = 0; i < nw->total; i++) {
                    const NpcEntry* n = &nw->entries[i];
                    const float ahead = (n->position.x - m->position.x) * (dx > 0.0f ? 1.0f : -1.0f);
                    /* (within the flame's reach, about 150: a breath at one 157 ahead only stopped him, 59e) */
                    if ((n->flags & NPC_FLAG_USED) && n->position.y > -500.0f && ahead > -20.0f && ahead < 130.0f &&
                        fabsf(n->position.y - (m->position.y + 37.0f)) < 110.0f) {
                        pad[0].button |= PAD_BUTTON_B;
                        sSwimFiredAt = sFrame;
                        printf("[input] frame %u: swim_to: fire at npc %d '%s' (%.0f %.0f), Bowser at %.0f %.0f\n",
                               (unsigned)sFrame, (int)i, n->description, n->position.x, n->position.y, m->position.x,
                               m->position.y);
                        fflush(stdout);
                        break;
                    }
                }
            }
            if (sWalkFrames % 30 == 0) {
                /* where he is, and the nearest NPC (what a death on the way ran into) */
                NpcWork* nw = npcGetWorkPtr();
                const NpcEntry* nearest = NULL;
                float best = 1e9f;
                s32 i;
                for (i = 0; i < nw->total; i++) {
                    const NpcEntry* n = &nw->entries[i];
                    const float d = fabsf(n->position.x - m->position.x) + fabsf(n->position.y - m->position.y);
                    if ((n->flags & NPC_FLAG_USED) && n->position.y > -500.0f && d < best) {
                        best = d;
                        nearest = n;
                    }
                }
                printf("[input] frame %u: swim_to: at %.0f %.0f; nearest npc %s %.0f %.0f\n", (unsigned)sFrame,
                       m->position.x, m->position.y, nearest != NULL ? nearest->description : "-",
                       nearest != NULL ? nearest->position.x : 0.0f, nearest != NULL ? nearest->position.y : 0.0f);
                fflush(stdout);
            }
            return;
        }
        if (w->stickX == 9) {
            /* firebar_run X Z [MAX]: as a player runs las_04's hall, no long plan: each frame on the ground the
             * bars' next FBR_LOOK frames (fbFuture) against two choices, running on at his dash speed or standing.
             * Running on is taken when no bar meets him within FBR_LOOK; a bar meeting the run in FBR_JUMP0..
             * FBR_JUMP1 frames is jumped (A, the stick held on: his jump is 12+ over its take-off from its 2nd to
             * its 17th frame, and a bar hits only within 12 over it); one meeting it sooner or later stops him if
             * standing is safe that long, else he jumps where he stands as it comes. A bar jumped ten times goes
             * (las_04.c firebar_cb, flag 8: coins). A hit (the spike motion, back to where he last stood) counted
             * with his HP, and the run goes on from there. */
#define FBR_LOOK 24
#define FBR_JUMP0 2
#define FBR_JUMP1 5
#define FBR_VEIL 5 /* Vivian out: the Veil for a bar reaching him standing within this */
            static int hits, lastMot, lastA, airF;
            static const char* lastAct;
            static int veilF, riseF; /* Vivian's Veil: frames since its X, since the X to rise (0: none) */
            FbWork* bars[FB_MAXBARS];
            float tx = 0.0f, tz = 0.0f, dx, dz, dist, ux, uz, v;
            int nb, t, b, hitRun = 0, hitStay = 0;
            BOOL runHigh = FALSE; /* the bar meeting the run is too high to jump (the sliding one at 15) */
            const char* act = "go";
            const BOOL grounded = !(m->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING));
            const PartyEntry* fbParty = partyGetPtr(marioGetPartyId());
            const BOOL vivianOut = fbParty != NULL && (s32)fbParty->currentMemberId == PARTY_MEMBER_VIVIAN;
            (void)sscanf(w->name, "%f %f", &tx, &tz);
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            if (sWalkFrames == 0) {
                veilF = 0;
                riseF = 0;
                hits = 0;
                lastMot = -1;
                lastA = 0;
                airF = 0;
                lastAct = "";
            }
            dx = tx - m->position.x;
            dz = tz - m->position.z;
            dist = sqrtf(dx * dx + dz * dz);
            if (dist < 8.0f && grounded) {
                printf("[input] frame %u: firebar_run: reached (%.0f %.0f) after %d frames, %d hits, HP %d\n",
                       (unsigned)sFrame, m->position.x, m->position.z, (int)sWalkFrames, hits,
                       (int)pouchGetPtr()->currentHP);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            if (++sWalkFrames > w->waitMax) {
                printf("[input] frame %u: walk_to %s: not reached in %d frames (firebar_run: at %.0f %.0f, %d hits, "
                       "HP %d)\n",
                       (unsigned)sFrame, w->name, (int)w->waitMax, m->position.x, m->position.z, hits,
                       (int)pouchGetPtr()->currentHP);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            if ((int)m->currMotionId == MARIO_MOTION_DAMAGE_TOGE && lastMot != MARIO_MOTION_DAMAGE_TOGE) {
                hits++;
                printf("[input] frame %u: firebar_run: hit at %.0f %.0f %.0f (%d), HP %d\n", (unsigned)sFrame,
                       m->position.x, m->position.y, m->position.z, hits, (int)pouchGetPtr()->currentHP);
                fflush(stdout);
                veilF = 0;
                riseF = 0;
            }
            lastMot = (int)m->currMotionId;
            ux = dist > 1e-3f ? dx / dist : 0.0f;
            uz = dist > 1e-3f ? dz / dist : 0.0f;
            if (veilF > 0) {
                /* hidden under the Veil (vivianGetStatus 1: the bars' checks skip him; 2: X again rises): X once no
                   bar is on him for the rise (fbRiseSafe), then on when he stands with the keys */
                const int st = vivianGetStatus();
                const int f = veilF++;
                if (riseF == 0) {
                    if (st == 2) {
                        nb = fbRead(bars, FB_MAXBARS);
                        if (fbRiseSafe(bars, nb, m->position.x, m->position.y, m->position.z, m->wPlayerCollisionBox.x,
                                       m->wPlayerCollisionBox.y) ||
                            f > 900) {
                            pad[0].button = PAD_BUTTON_X;
                            riseF = 1;
                            printf("[input] frame %u: firebar_run: the Veil: rising at %.0f %.0f after %d frames%s\n",
                                   (unsigned)sFrame, m->position.x, m->position.z, f, f > 900 ? " (too long)" : "");
                            fflush(stdout);
                        }
                    } else if (st == 0 && f > 30) {
                        printf("[input] frame %u: firebar_run: the Veil never came (%d frames)\n", (unsigned)sFrame, f);
                        fflush(stdout);
                        veilF = 0;
                    }
                    return;
                }
                if (st == 0 && grounded && seqGetSeq() == SEQ_GAME && marioChkKey()) {
                    printf("[input] frame %u: firebar_run: the Veil: up at %.0f %.0f, %d frames after the X to rise\n",
                           (unsigned)sFrame, m->position.x, m->position.z, riseF);
                    fflush(stdout);
                    veilF = 0;
                    riseF = 0;
                } else {
                    if (++riseF > 300) {
                        veilF = 0;
                        riseF = 0;
                    }
                    return;
                }
            }
            if (!(seqGetSeq() == SEQ_GAME && marioChkKey())) {
                lastA = 0;
                return; /* (the hit's knock-back, a scene) */
            }
            if (!grounded) {
                /* in the air: the stick held on, A let go (the next jump is a fresh press) */
                walkStick(&pad[0], ux, uz, FB_TILT);
                lastA = 0;
                airF++;
                return;
            }
            airF = 0;
            nb = fbRead(bars, FB_MAXBARS);
            fbFuture(bars, nb, FBR_LOOK);
            /* the run: he speeds up to his dash (baseDashSpeed) from where he is going now */
            v = m->baseDashSpeed > 0.5f ? m->baseDashSpeed : 2.25f;
            for (t = 1; t <= FBR_LOOK && (hitRun == 0 || hitStay == 0); t++) {
                const float sp = m->baseSpeed + (v - m->baseSpeed) * (t < 8 ? (float)t / 8.0f : 1.0f);
                const float rx = m->position.x + ux * sp * (float)t, rz = m->position.z + uz * sp * (float)t;
                for (b = 0; b < nb; b++) {
                    const FbAt* at = &sFbAt[t][b];
                    if (!fbNear(at, m->position.y, m->wPlayerCollisionBox.y)) {
                        continue;
                    }
                    if (hitRun == 0 && fbCapsule(at, rx, rz, m->wPlayerCollisionBox.x, 4.0f)) {
                        hitRun = t;
                        runHigh = at->y > m->position.y + 12.0f;
                    }
                    if (hitStay == 0 && fbCapsule(at, m->position.x, m->position.z, m->wPlayerCollisionBox.x, 4.0f)) {
                        hitStay = t;
                    }
                }
            }
            if (vivianOut && hitStay > 0 && hitStay <= FBR_VEIL &&
                (runHigh || hitRun == 0 || hitRun < FBR_JUMP0 || hitRun > FBR_JUMP1)) {
                /* Vivian out and a bar about to reach him where he stands (one he can't jump, or not in time): the
                   Veil (X), up again once none is near */
                pad[0].button = PAD_BUTTON_X;
                veilF = 1;
                act = "veil";
            } else if (hitRun == 0) {
                walkStick(&pad[0], ux, uz, FB_TILT);
            } else if (hitRun >= FBR_JUMP0 && hitRun <= FBR_JUMP1 && !runHigh) {
                walkStick(&pad[0], ux, uz, FB_TILT);
                if (!lastA) {
                    pad[0].button = PAD_BUTTON_A;
                }
                act = "jump";
            } else if (hitStay == 0 || hitStay > FBR_JUMP1) {
                act = "hold"; /* (stopped: the bar crosses ahead of him) */
            } else {
                if (!lastA && hitStay >= FBR_JUMP0) {
                    pad[0].button = PAD_BUTTON_A; /* a hop where he stands as it comes */
                }
                act = "hop";
            }
            lastA = pad[0].button != 0;
            if (sWalkFrames % 30 == 0 || strcmp(act, lastAct) != 0) {
                printf("[input] frame %u: firebar_run: at %.0f %.0f %.0f (speed %.2f), %s; a bar meets the run in %d, "
                       "him standing in %d; %d bars, %d hits, HP %d\n",
                       (unsigned)sFrame, m->position.x, m->position.y, m->position.z, m->baseSpeed, act, hitRun, hitStay,
                       nb, hits, (int)pouchGetPtr()->currentHP);
                fflush(stdout);
            }
            lastAct = act;
            return;
#undef FBR_LOOK
#undef FBR_JUMP0
#undef FBR_JUMP1
#undef FBR_VEIL
        }
        if (w->stickX == 8) {
            /* firebar_to X Z [MAX]: each frame on the ground, a plan (fbPlan) of the line to X, Z against
             * where las_04's fire bars will be, and its first move: forward, stopped, back, or a jump (A, then
             * the stick as the plan has it until he stands again). The first jump is measured (its heights
             * replace the guess). A bar's hit (the spike motion: back to where he last stood safe) is counted,
             * and the walk goes on from where he lands. */
            static int jumpF, jumpAdv, hits, lastMot, fwdRun, lastAct, noBack;
            static int veilF, riseF, veilD, veilK; /* the Veil: frames since its X, since the X to rise */
            static float jumpX0, jumpY0, jumpZ0, jumpUx, jumpUz, v, lastX, lastZ;
            static float sJumpH[FB_J + 1], sJumpD[FB_J + 1];
            static const char* const actName[7] = {"-", "go", "hold", "back", "jump", "hop", "veil"};
            FbWork* bars[FB_MAXBARS];
            float tx = 0.0f, tz = 0.0f, dx, dz, dist, ux, uz, moved;
            int nb, act = 2, arrive = -1, farS = 0;
            const BOOL grounded = !(m->flags & (MARIO_FLAG_IS_JUMPING | MARIO_FLAG_IS_FALLING));
            const PartyEntry* fbParty = partyGetPtr(marioGetPartyId());
            const BOOL vivianOut = fbParty != NULL && (s32)fbParty->currentMemberId == PARTY_MEMBER_VIVIAN;
            (void)sscanf(w->name, "%f %f", &tx, &tz);
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            if (sWalkFrames == 0) {
                veilF = 0;
                riseF = 0;
                jumpF = 0;
                hits = 0;
                lastMot = -1;
                fwdRun = 0;
                v = m->baseDashSpeed > 0.5f ? m->baseDashSpeed : 2.25f;
                lastX = m->position.x;
                lastZ = m->position.z;
                lastAct = 0;
                noBack = 0;
                sFbMinS = 0;
                if (sFbJ == 0) {
                    fbProfGuess(v);
                }
            }
            dx = tx - m->position.x;
            dz = tz - m->position.z;
            dist = sqrtf(dx * dx + dz * dz);
            if (dist < 8.0f && grounded) {
                printf("[input] frame %u: firebar_to: reached (%.0f %.0f) after %d frames, %d hits\n", (unsigned)sFrame,
                       m->position.x, m->position.z, (int)sWalkFrames, hits);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            if (++sWalkFrames > w->waitMax) {
                printf("[input] frame %u: walk_to %s: not reached in %d frames (firebar_to: at %.0f %.0f, %d hits)\n",
                       (unsigned)sFrame, w->name, (int)w->waitMax, m->position.x, m->position.z, hits);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            moved = sqrtf((m->position.x - lastX) * (m->position.x - lastX) +
                          (m->position.z - lastZ) * (m->position.z - lastZ));
            lastX = m->position.x;
            lastZ = m->position.z;
            if ((int)m->currMotionId == MARIO_MOTION_DAMAGE_TOGE && lastMot != MARIO_MOTION_DAMAGE_TOGE) {
                hits++;
                jumpF = 0;
                printf("[input] frame %u: firebar_to: hit at %.0f %.0f %.0f (%d)\n", (unsigned)sFrame, m->position.x,
                       m->position.y, m->position.z, hits);
                fflush(stdout);
                veilF = 0;
                riseF = 0;
            }
            lastMot = (int)m->currMotionId;
            if (veilF > 0) {
                /* the Veil under way: hidden until rising is safe (fbRiseSafe), then X; its D, K and R measured on
                   the first */
                const int st = vivianGetStatus();
                const int f = veilF++;
                if (riseF == 0) {
                    if (st >= 1 && veilD == 0) {
                        veilD = f;
                    }
                    if (st == 2) {
                        if (veilK == 0) {
                            veilK = f;
                        }
                        nb = fbRead(bars, FB_MAXBARS);
                        if (fbRiseSafe(bars, nb, m->position.x, m->position.y, m->position.z, m->wPlayerCollisionBox.x,
                                       m->wPlayerCollisionBox.y) ||
                            f > 900) {
                            pad[0].button = PAD_BUTTON_X;
                            riseF = 1;
                            printf("[input] frame %u: firebar_to: the Veil: rising at %.0f %.0f after %d frames%s\n",
                                   (unsigned)sFrame, m->position.x, m->position.z, f, f > 900 ? " (too long)" : "");
                            fflush(stdout);
                        }
                    } else if (st == 0 && f > 30) {
                        printf("[input] frame %u: firebar_to: the Veil never came (%d frames): planned afresh\n",
                               (unsigned)sFrame, f);
                        fflush(stdout);
                        veilF = 0;
                    }
                    return;
                }
                if (st == 0 && grounded && seqGetSeq() == SEQ_GAME && marioChkKey()) {
                    if (!sFbVeilMeasured && veilD > 0 && veilK > 0) {
                        sFbVeilD = veilD;
                        sFbVeilK = veilK;
                        sFbVeilR = riseF;
                        sFbVeilMeasured = TRUE;
                        printf("[input] frame %u: firebar_to: the Veil measured: in use after %d frames, hidden after %d, "
                               "the keys back %d after the X to rise\n",
                               (unsigned)sFrame, veilD, veilK, riseF);
                        fflush(stdout);
                    }
                    veilF = 0;
                    riseF = 0;
                } else {
                    if (++riseF > 300) {
                        veilF = 0; /* (never stood again: planned afresh) */
                        riseF = 0;
                    }
                    return;
                }
            }
            if (jumpF > 0) {
                /* a jump under way: the first's heights measured (and the first forward one's way), the stick as
                 * planned until he stands */
                const int f = jumpF++;
                if (f <= FB_J) {
                    sJumpH[f] = m->position.y - jumpY0;
                    sJumpD[f] = (m->position.x - jumpX0) * jumpUx + (m->position.z - jumpZ0) * jumpUz;
                }
                if (f <= 2) {
                    pad[0].button = PAD_BUTTON_A;
                }
                if (f > 3 && grounded) {
                    int k, top = 0;
                    const int J = f <= FB_J ? f : FB_J;
                    for (k = 1; k <= J; k++) {
                        if (sJumpH[k] > sJumpH[top]) {
                            top = k;
                        }
                    }
                    if (sJumpH[top] > 15.0f && (!sFbMeasured || (jumpAdv && J == sFbJ))) {
                        const BOOL news = !sFbMeasured || !sFbAdvMeasured || fabsf(sFbAdv[J] - sJumpD[J]) > 3.0f;
                        if (!sFbMeasured) {
                            sFbJ = J;
                            for (k = 1; k <= FB_J; k++) {
                                sFbProf[k] = k < J ? sJumpH[k] : 0.0f;
                            }
                            sFbMeasured = TRUE;
                        }
                        if (jumpAdv && J == sFbJ) {
                            /* (every forward jump: the latest's way, as he runs now) */
                            for (k = 1; k <= FB_J; k++) {
                                sFbAdv[k] = sJumpD[k <= J ? k : J];
                            }
                            sFbAdvMeasured = TRUE;
                        }
                        if (news) {
                            printf("[input] frame %u: firebar_to: a jump%s measured, %d frames, height/way:",
                                   (unsigned)sFrame, jumpAdv ? " forward" : "", J);
                            for (k = 1; k <= J; k++) {
                                printf(" %.0f/%.0f", sJumpH[k], sJumpD[k]);
                            }
                            printf("\n");
                            fflush(stdout);
                        }
                    }
                    jumpF = 0;
                } else {
                    if (jumpAdv && dist > 1.0f) {
                        walkStick(&pad[0], dx / dist, dz / dist, FB_TILT);
                    }
                    if (f > FB_J + 30) {
                        jumpF = 0; /* (never stood again: planned afresh) */
                    }
                    return;
                }
            }
            if (!(seqGetSeq() == SEQ_GAME && marioChkKey()) || !grounded ||
                (int)m->currMotionId == MARIO_MOTION_DAMAGE_TOGE) {
                fwdRun = 0;
                lastAct = 0;
                return;
            }
            nb = fbRead(bars, FB_MAXBARS);
            ux = dist > 1e-3f ? dx / dist : 1.0f;
            uz = dist > 1e-3f ? dz / dist : 0.0f;
            if (fwdRun >= 6 && moved > 0.5f && moved < 4.0f) {
                v = v * 0.8f + moved * 0.2f; /* (his speed on the run, as measured) */
            }
            if (lastAct == 3 && moved < 0.3f) {
                noBack = 60; /* (backing off and not moving: a wall behind him) */
            }
            if (noBack > 0) {
                noBack--;
            }
            /* base13 (85c): 22 "back" plans, and 8 of the first 13 hits came within ~30 frames of one (his turn round
               from a run is not the instant -v the plan assumes): no backing off at all, only go, hold and jumps */
            sFbMinS = FB_BACK;
            (void)noBack;
            act = fbPlan(bars, nb, m->position.x, m->position.z, ux, uz, v, FB_BACK + (int)ceilf(dist / v),
                         m->position.y, m->wPlayerCollisionBox.x, m->wPlayerCollisionBox.y, vivianOut, &arrive, &farS);
            if (!sFbMeasured) {
                /* the first jump: a hop where he stands, once no bar comes near him for a while */
                int t;
                BOOL clear = TRUE;
                for (t = 1; t <= 50 && clear; t++) {
                    clear = sFbOver[t][FB_BACK] == 0;
                }
                if (clear) {
                    act = 5;
                }
            }
            lastAct = act;
            switch (act) {
                case 1:
                    walkStick(&pad[0], ux, uz, FB_TILT);
                    fwdRun++;
                    break;
                case 3:
                    walkStick(&pad[0], -ux, -uz, FB_TILT);
                    fwdRun = 0;
                    break;
                case 4:
                case 5:
                    pad[0].button = PAD_BUTTON_A;
                    jumpAdv = act == 4;
                    if (jumpAdv) {
                        walkStick(&pad[0], ux, uz, FB_TILT);
                    }
                    jumpF = 1;
                    jumpX0 = m->position.x;
                    jumpY0 = m->position.y;
                    jumpZ0 = m->position.z;
                    jumpUx = ux;
                    jumpUz = uz;
                    memset(sJumpH, 0, sizeof(sJumpH));
                    memset(sJumpD, 0, sizeof(sJumpD));
                    fwdRun = 0;
                    break;
                case 6:
                    pad[0].button = PAD_BUTTON_X; /* the Veil (still: the stick let go) */
                    veilF = 1;
                    riseF = 0;
                    veilD = 0;
                    veilK = 0;
                    fwdRun = 0;
                    break;
                default:
                    fwdRun = 0;
                    break;
            }
            if (sWalkFrames % 30 == 1 || act >= 4) {
                printf("[input] frame %u: firebar_to: at %.0f %.0f %.0f (v %.2f), %s; plan %s %d (step %d of %d), "
                       "%d bars, %d hits\n",
                       (unsigned)sFrame, m->position.x, m->position.y, m->position.z, v, actName[act],
                       arrive >= 0 ? "arrives in" : "unhit to step", arrive >= 0 ? arrive : farS, farS,
                       (int)ceilf(dist / v), nb, hits);
                fflush(stdout);
            }
            return;
        }
        if (w->stickX == 6) {
            /* wave_dodge X [MAX]: each frame, the lanes (his own first, then the nearer) tried for a run east
             * at his speed (at least 1.5) that no wave meets in 150 frames; none: the lane whose first hit is
             * latest, the boat held back west while that hit is under 60 frames away. A wave that hits him puts
             * him back at -660 (namiyoke_fail): counted, and the dodge goes on. */
            static const float lanes[4] = {-125.0f, -50.0f, 25.0f, 100.0f};
            static float lastX;
            static int hits;
            WaveDodge waves[15];
            const int n = waveDodgeRead(waves);
            float tx = 0.0f, vx, best = -1.0f, bestZ = m->position.z, sx = 1.0f;
            int k, order[4], bestT = -1;
            (void)sscanf(w->name, "%f", &tx);
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            if (sWalkFrames == 0) {
                lastX = m->position.x;
                hits = 0;
            }
            if (m->position.x >= tx) {
                printf("[input] frame %u: wave_dodge: reached (%.0f %.0f) after %d frames, %d hits\n", (unsigned)sFrame,
                       m->position.x, m->position.z, (int)sWalkFrames, hits);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            if (++sWalkFrames > w->waitMax) {
                printf("[input] frame %u: walk_to %s: not reached in %d frames (wave_dodge: at %.0f %.0f, %d hits)\n",
                       (unsigned)sFrame, w->name, (int)w->waitMax, m->position.x, m->position.z, hits);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            vx = m->position.x - lastX;
            if (vx < -100.0f) {
                hits++;
                printf("[input] frame %u: wave_dodge: hit, back at %.0f %.0f (from %.0f)\n", (unsigned)sFrame,
                       m->position.x, m->position.z, lastX);
                fflush(stdout);
            }
            lastX = m->position.x;
            if (!(seqGetSeq() == SEQ_GAME && marioChkKey())) {
                return;
            }
            /* the lanes nearest him first */
            for (k = 0; k < 4; k++) {
                order[k] = k;
            }
            for (k = 0; k < 4; k++) {
                int j;
                for (j = k + 1; j < 4; j++) {
                    if (fabsf(lanes[order[j]] - m->position.z) < fabsf(lanes[order[k]] - m->position.z)) {
                        const int o = order[k];
                        order[k] = order[j];
                        order[j] = o;
                    }
                }
            }
            for (k = 0; k < 4; k++) {
                const float lz = lanes[order[k]];
                int go, stay;
                if (lz < 0.0f && m->position.x < 50.0f) {
                    continue; /* (west of x 20 the walkway, y 50 over z -160..0, leaves only the far lanes) */
                }
                go = waveDodgeHitTime(waves, n, m->position.x, m->position.z, vx > 1.5f ? vx : 1.5f, lz, 150);
                stay = waveDodgeHitTime(waves, n, m->position.x, m->position.z, 0.0f, lz, 150);
                if (go > 150) {
                    best = 1.0f;
                    bestZ = lz;
                    bestT = go;
                    sx = 1.0f;
                    break;
                }
                if (stay > bestT) {
                    bestT = stay;
                    bestZ = lz;
                    sx = stay < 60 ? -1.0f : 0.0f;
                }
            }
            if (sx < 0.0f && m->position.x < -660.0f) {
                sx = 0.0f; /* (not back out by w_bero_1, -750) */
            }
            {
                const float dz = bestZ - m->position.z;
                const float sz = fabsf(dz) < 4.0f ? 0.0f : (dz > 0.0f ? 1.0f : -1.0f);
                const float sl = sqrtf(sx * sx + sz * sz);
                if (sl > 0.0f) {
                    walkStick(&pad[0], sx / sl, sz / sl, 100.0f);
                }
            }
            if (sWalkFrames % 30 == 0) {
                float nearX[4] = {9999.0f, 9999.0f, 9999.0f, 9999.0f};
                int i;
                for (i = 0; i < n; i++) {
                    for (k = 0; k < 4; k++) {
                        if (fabsf(waves[i].z - lanes[k]) < 5.0f && waves[i].x > m->position.x - 60.0f &&
                            waves[i].x < nearX[k]) {
                            nearX[k] = waves[i].x;
                        }
                    }
                }
                printf("[input] frame %u: wave_dodge: at %.0f %.0f (vx %.2f), lane %.0f %s (first hit %d); %d waves, "
                       "nearest ahead by lane %.0f %.0f %.0f %.0f\n",
                       (unsigned)sFrame, m->position.x, m->position.z, vx, bestZ,
                       best > 0.0f ? "go" : sx < 0.0f ? "back" : "hold", bestT, n, nearX[0], nearX[1], nearX[2],
                       nearX[3]);
                fflush(stdout);
            }
            return;
        }
        if (w->stickX == 2 || w->stickX == 3) {
            /* walk_to npc / fight: where the NPC is now */
            NpcWork* nw = npcGetWorkPtr();
            char* end = NULL;
            const long index = w->stickX == 3 ? sFightNpc : strtol(w->name, &end, 10);
            NpcEntry* npc = w->stickX == 3 || *end == '\0'
                                ? (index >= 0 && index < nw->total ? &nw->entries[index] : NULL)
                                : npcByTestName(w->name);
            if (w->stickX == 3 && sWalkBattle &&
                (npc == NULL || !(npc->flags & NPC_FLAG_USED) || (npc->jumpFlags & 4))) {
                /* fight: the enemy beaten in the battle the touch started (its dead flag, or deleted by its
                   defeat script) */
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
                printf("[input] frame %u: fight %s: beaten after %d frames\n", (unsigned)sFrame, w->name,
                       (int)sWalkFrames);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            if (w->stickX == 2 && sWalkBattle && (npc == NULL || !(npc->flags & NPC_FLAG_USED))) {
                /* walk_to npc: the NPC fought on the way and gone with its defeat (the walk now goes on after a
                   battle, so it no longer ends at the scene after it: fullrun_07_kroop, _08_bristles) */
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
                printf("[input] frame %u: walk_to npc %s: fought on the way, gone after %d frames\n", (unsigned)sFrame,
                       w->name, (int)sWalkFrames);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            if (w->stickX == 3 && sWalkFrames > 0 && (npc == NULL || !(npc->flags & NPC_FLAG_USED))) {
                /* fight: the enemy gone at the touch with no battle (Auto-win weak fights: won at once,
                   gm_auto_win_on, fin35) */
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
                printf("[input] frame %u: fight %s: gone at the touch after %d frames, no battle\n", (unsigned)sFrame,
                       w->name, (int)sWalkFrames);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            if (npc == NULL || !(npc->flags & NPC_FLAG_USED)) {
                printf("[input] FAIL: walk_to npc %s: no such NPC on map '%s'\n", w->name, gp->currentMapName);
                fflush(stdout);
                portTestExit(5);
            }
            if (npc->position.y < -500.0f) {
                /* gone under the floor (a scene parks NPCs at 0 -1000 0): nothing to walk to any more */
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
                printf("[input] frame %u: walk_to npc %s: it went under the floor (y %.0f) after %d frames\n",
                       (unsigned)sFrame, w->name, npc->position.y, (int)sWalkFrames);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            to = npc->position;
            reach = w->stickX == 3 ? -1.0f : 25.0f; /* (fight: into it, until the battle) */
        } else if (w->stickX == 4) {
            /* walk_to item: where the item is now, into it until it is gone */
            ItemWork* iw = portItemGetWork();
            const ItemEntry* it = NULL;
            s32 i;
            for (i = 0; i < iw->count; i++) {
                if ((iw->entries[i].flags & ITEM_FLAG_USED) && strcmp(iw->entries[i].name, w->name) == 0) {
                    it = &iw->entries[i];
                    break;
                }
            }
            if (it == NULL) {
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
                printf("[input] frame %u: walk_to item %s: picked up (gone) after %d frames, Mario at %.0f %.0f\n",
                       (unsigned)sFrame, w->name, (int)sWalkFrames, m->position.x, m->position.z);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            to = it->position;
            reach = -1.0f;
        } else if (!point || sscanf(w->name, "%f %f", &to.x, &to.z) != 2) {
            if (!walkHitPos(w->name, &to)) {
                printf("[input] FAIL: walk_to %s: no such hit object on map '%s'\n", w->name, gp->currentMapName);
                fflush(stdout);
                portTestExit(5);
            }
            /* a hit object may stand in a wall (a door): on it, or up against
             * the wall close to it (stopped there), facing it */
            reach = 8.0f;
        }
        memset(&pad[0], 0, sizeof(pad[0]));
        pad[0].err = PAD_ERR_NONE;
        dx = to.x - m->position.x;
        dz = to.z - m->position.z;
        len = sqrtf(dx * dx + dz * dz);
        if (w->stickX == 2 && len >= reach && len < 80.0f && sWalkStuck > 0) {
            /* walk_to npc blocked close by (a counter between): done, facing it (the
             * stick has pushed towards it), so A talks across */
            printf("[input] frame %u: walk_to npc %s: blocked at %.0f units, facing\n", (unsigned)sFrame, w->name, len);
            fflush(stdout);
            sWalkFrames = -1;
            return;
        }
        /* (a hit is reached when Mario is on it, or stuck within 60 of it: the stuck stop pushes into it for a 20-frame
           window and presses A once, which rows lean on at doors. No stop on the hit's touch alone: one ended
           walks mid-stride, at tik_05's pedestal a_dai and gor_03's back door, and story 120 and 122 never came; the
           tik_00 door walks it was added for had stopped short only while the Scrapbook's card held Mario) */
        if (point && (len < reach || (reach == 8.0f && len < 60.0f && sWalkStuck > 0))) {
            printf("[input] frame %u: walk_to: reached (%.0f %.0f) after %d frames\n", (unsigned)sFrame, m->position.x,
                   m->position.z, (int)sWalkFrames);
            fflush(stdout);
            sWalkFrames = -1;
            return;
        }
        /* (riding Yoshi, marioChkKey is FALSE by design: Yoshi holds the keys and reads the stick himself; base11's
           89c/84a walks on his back all ended here after 30 frames as "a scene took over") */
        if (point && sWalkFrames > 0 && !(seqGetSeq() == SEQ_GAME && marioChkKey()) &&
            !(seqGetSeq() == SEQ_GAME && (u16)m->currMotionId == MARIO_MOTION_YOSHI)) {
            if (w->stickX == 1 && ((u16)m->currMotionId == MARIO_MOTION_GET_ITEM || portPartnerGrabUnderWay())) {
                /* (an item picked up on the way: a fight's drop lying across the route, its text a moment: the
                   walk goes on after it. Taken as a scene, the walk ended there and the next one set off from
                   the wrong place: os1210r 85e's walks over las_09's bridges, into the water. Another player's
                   character's pickup the same (partners grab items, #128; Mario waits keyed off, never in the
                   get's motion): online 59c's guest took gra_03's Boo's Sheet, the walks to 149 75 and 149 40
                   ended at 224 43 and the paper slip went through the wall elsewhere, rel1210f/os1210b) */
                sWalkItem = TRUE;
            }
            if ((sWalkBattle || sWalkItem) && w->stickX != 3 && sWalkScene < 600) {
                /* the field coming back after a battle on the way (online, the shared battle's end holds the keys
                   until every game is back, 90 frames and more): not a scene; the walk goes on (st51 s51-009's
                   walks in gon_10 all ended there and came up short) */
                sWalkScene++;
                return;
            }
            /* a scene took Mario on the way (a trigger crossed): the walk's job is done */
            if (++sWalkScene >= 30 && w->stickX != 3) { /* (fight: the battle's start, then the battle) */
                printf("[input] frame %u: walk_to: a scene took over at %.0f %.0f after %d frames\n", (unsigned)sFrame,
                       m->position.x, m->position.z, (int)sWalkFrames);
                fflush(stdout);
                sWalkFrames = -1;
                return;
            }
            sWalkFrames++;
            return;
        }
        if (++sWalkFrames > w->waitMax) {
            printf("[input] frame %u: walk_to %s: not reached in %d frames (Mario at %.0f %.0f %.0f, it at %.0f %.0f "
                   "%.0f)\n",
                   (unsigned)sFrame, w->name, (int)w->waitMax, m->position.x, m->position.y, m->position.z, to.x, to.y,
                   to.z);
            fflush(stdout);
            sWalkFrames = -1;
            return;
        }
        /* (on Yoshi's back too: marioChkKey is FALSE there and the stick is Yoshi's; base12's 89c/89d walks on him
           pushed nothing for 200 frames) */
        if (seqGetSeq() == SEQ_GAME && (marioChkKey() || (u16)m->currMotionId == MARIO_MOTION_YOSHI)) {
            /* near a point: slower, so Mario stops on it rather than past it */
            const float tilt = point && len < 60.0f ? 40.0f + len : w->trigR ? 127.0f : 100.0f;
            if (sWalkScene > 0 && w->stickX != 3) {
                sWalkBattle = FALSE; /* (the battle's end waited out: a later key-off is a scene again) */
                sWalkItem = FALSE;
            }
            sWalkScene = 0;
            if (len > 1.0f) {
                walkStick(&pad[0], dx / len, dz / len, tilt);
            }
            /* stuck for a moment: jump (for a step up); stuck longer: walk
             * along the wall, one side then the other, a longer way each time */
            if (sWalkFrames % 20 == 0) {
                const float moved = fabsf(m->position.x - sWalkPrev.x) + fabsf(m->position.z - sWalkPrev.z);
                sWalkStuck = moved < 6.0f ? sWalkStuck + 1 : 0;
                sWalkPrev = m->position;
                if (sWalkStuck >= 2 && sWalkDetour <= 0) {
                    sWalkTries++;
                    sWalkDetour = 60 * (1 + sWalkTries / 2);
                    sWalkStuck = 0;
                }
            }
            if (sWalkStuck > 0 && sWalkFrames % 20 < 3 && !npcNear(m, 80.0f)) {
                pad[0].button = PAD_BUTTON_A; /* (not by an NPC: A would talk to it) */
            }
            if (sWalkDetour > 0 && len > 1.0f) {
                const float side = sWalkTries % 2 ? 1.0f : -1.0f;
                sWalkDetour--;
                /* along the wall: the direction turned a right angle */
                walkStick(&pad[0], -dz / len * side, dx / len * side, 100.0f);
            }
        }
        return;
    }
    if (sCheckFrames >= 0 && checkFrame(pad)) {
        return; /* expect control|motion|moved, watch: under way */
    }
    if (sWaitFrames >= 0) {
        /* wait_seq / wait_map: neutral input until the condition holds */
        const Step* w = &sSteps[sCur];
        static s32 sControlFrames;
        BOOL met;
        if (w->frames == -9) {
            /* press_until_control KEYS MAX fresh: the count starts over with this step (by default it carries
               over from the last one, which the recorded segments' timing depends on) */
            if (sWaitFrames == 0 && w->seed == 2) {
                sControlFrames = 0;
            }
            sControlFrames = seqGetSeq() == SEQ_GAME && marioChkKey() && marioChkCtrl() ? sControlFrames + 1 : 0;
            met = sControlFrames >= 60;
        } else if (w->frames == -27) {
            /* wait_hit / wait_npc; "and" gates (wait_hit): checked at the first one's moment only */
            static int sHitWas;
            const char* gate = strstr(w->name, " and ");
            char first[160];
            int now;
            snprintf(first, sizeof(first), "%.*s", gate != NULL ? (int)(gate - w->name) : (int)strlen(w->name),
                     w->name);
            now = hitCondHolds(first);
            met = now && (sWaitFrames == 0 || !sHitWas);
            sHitWas = now;
            for (; met && gate != NULL; gate = strstr(gate + 5, " and ")) {
                const char* end = strstr(gate + 5, " and ");
                snprintf(first, sizeof(first), "%.*s", end != NULL ? (int)(end - gate - 5) : (int)strlen(gate + 5),
                         gate + 5);
                met = hitCondHolds(first);
            }
        } else if (w->frames == -29) {
            met = portStateSyncPeerShows(w->name); /* wait_peer */
            if (w->name[0] == '<') {
                /* ("<hereN": fewer for a while on end, not a lull: a watcher's link through the host
                   counted a moment short ended a guest's and then the host's script while it still watched,
                   grad_spectate_look_de). By the clock, 5 s: a fast paced headless host runs some 250 frames a
                   second, so 60 frames was a quarter second, and a 2 s stall of the other games (AWAY_MS: all
                   "away" at once) ended the host's script and with it the room, grad_spectate_in_keys r62_mpfix6) */
                static s32 sFewerFrame = -1;
                static unsigned long long sFewerSince;
                if (!met || sFewerFrame < 0 || sFewerFrame > sWaitFrames) {
                    sFewerFrame = met ? sWaitFrames : -1;
                    sFewerSince = ssNetMs();
                }
                met = met && ssNetMs() - sFewerSince >= 5000ull;
            }
        } else if (w->frames == -45) {
            /* wait_flag FLAG MAP: the flag set, or MAP the map */
            char flag[80] = "", map[32] = "";
            met = FALSE;
            if (sscanf(w->name, "%79s %31s", flag, map) == 2) {
                char* end;
                long id = strtol(flag, &end, 0);
                if (*end != '\0') {
                    int k;
                    id = -1;
                    for (k = 0; k < portGswfNamesCount; k++) {
                        if (strcmp(portGswfNames[k].name, flag) == 0) {
                            id = portGswfNames[k].value;
                            break;
                        }
                    }
                }
                met = (id >= 0 && swGet((s32)id) != 0) ||
                      (gp != NULL && strcmp(gp->currentMapName, map) == 0);
            }
        } else if (w->frames == -47) {
            /* wait_lswf N V: the area's own flag LSWF N is V (a minigame's window: aji_06's pour) */
            int n = -1, v = 1;
            met = FALSE;
            if (sscanf(w->name, "%d %d", &n, &v) == 2 && gp != NULL && n >= 0 && n < 0x10 * 32) {
                met = (int)((gp->lswf[n / 32] >> (n % 32)) & 1u) == (v != 0);
            }
        } else if (w->frames == -90) {
            /* battle's own wait: the field set up (the room in, no change pending, Mario posed), then his control
               or 120 frames of it so; never a failure: at MAX the battle goes ahead, said so */
            MarioWork* m = marioGetPtr();
            const int field = gp != NULL && seqGetSeq() == SEQ_GAME && !seqCheckSeq() && !gp->inBattle &&
                              m != NULL && m->animName != NULL;
            if (field && !sBattleFieldSince) {
                sBattleFieldSince = sWaitFrames + 1;
            } else if (!field) {
                sBattleFieldSince = 0;
            }
            met = field && (marioChkCtrl() || sWaitFrames + 1 - sBattleFieldSince >= 120);
            if (!met && gp != NULL && gp->inBattle && sBattleStarts > sBattlesTaken &&
                sFrame - sBattleStartFrame <= (u32)sWaitFrames + 150u) {
                /* an enemy reached Mario first (eki_02's Ruff Puffs, bom_03's Frost Piranhas, gra_01's Hyper
                   Goombas under TTYD_FAST): that fight is the step's, not a wait for its end and then none left
                   on the map (exit 6) */
                printf("[input] battle: a fight began by itself %u frames ago (an enemy reached Mario first): "
                       "the step's battle\n", (unsigned)(sFrame - sBattleStartFrame));
                fflush(stdout);
                sBattlesTaken = sBattleStarts;
                sBattleOwn = TRUE;
                met = TRUE;
            }
            if (!met && waitRanOut(w->waitMax)) {
                printf("[input] battle: the field not set up after %d frames: the battle anyway\n", (int)w->waitMax);
                fflush(stdout);
                met = TRUE;
            }
            if (met) {
                sBattleFieldSince = 0;
            }
        } else if (w->frames == -91) {
            /* swap_to N: partner N out; else the quick swap, once a second while Mario has control (a swap's
               own animation takes his control a moment) */
            const PartyEntry* party = partyGetPtr(marioGetPartyId());
            met = party != NULL && (s32)party->currentMemberId == atoi(w->name);
            if (!met && sWaitFrames % 60 == 20 && seqGetSeq() == SEQ_GAME && marioChkKey() && marioChkCtrl()) {
                portQuickSwapPressCoop();
            }
        } else if (w->frames == -46) {
            met = seqGetSeq() != SEQ_BATTLE || waitRanOut(w->waitMax); /* wait_battle (online: a shared one's pace) */
        } else if (w->frames == -42) {
            /* wait_command: that side's battle command menu taking input */
            const int kind = portBattleCommandMenuUp();
            met = kind >= 0 && (strcmp(w->name, "any") == 0 || (strcmp(w->name, "mario") == 0) == (kind == 0));
        } else if (w->frames == -38) {
#ifdef TTYD_BACKEND_AURORA
            met = portTogetherPicked() == atoi(w->name); /* press_until_pick */
#else
            met = TRUE; /* (headless: no party games) */
#endif
        } else if (w->frames == -35) {
            /* where coop [MAX]: everyone settled (as the end of the last frame's input found), or MAX frames
               gone; never a failure here: the line says NOT SETTLED and the run goes on */
            /* (settled for COOP_SETTLED_FRAMES in a row: settled for one frame, a guest just arrived was pulled into
               the host's entry scene the next, and the line printed then said NOT SETTLED,
               online_coop_follow_arrival) */
            met = (sCoopSettledSeen >= COOP_SETTLED_FRAMES && ssNetMs() - sCoopSettledMs >= COOP_SETTLED_MS) ||
                  waitRanOut(w->waitMax);
            if (met) {
                sCoopWherePending = 1;
            }
        } else if (w->frames == -31) {
#ifdef TTYD_BACKEND_AURORA
            met = !portBindingsBusy(); /* wait_bindings */
#else
            met = TRUE; /* (headless: no Bindings page, so nothing is ever asked) */
#endif
        } else if (w->frames == -76) {
            /* wait_punies N [MAX]: that many follow, or MAX frames gone (never a failure: the line says) */
            char line[200];
            const int n = punisFollowing(line, (int)sizeof(line));
            met = n >= atoi(w->name) || waitRanOut(w->waitMax);
            if (met) {
                printf("[input] wait_punies %s: %d follow (%s)\n", w->name, n, line);
            }
        } else if (w->frames == -77) {
            /* dance: over once the map is another (a dance TEC asks for again is danced too) */
            met = (gp != NULL && strcmp(gp->currentMapName, "aji_17") != 0) || (w->seed && sWaitFrames >= w->waitMax);
            if (!met && sWaitFrames < w->waitMax) {
                /* the prompt's button, twice (8 and 24 frames on: the bubble's script may take a few frames
                   before the dance reads the buttons, and a right press after the first changes nothing) */
                const u32 on = sFrame - sDanceCueFrame;
                sWaitFrames++;
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
                if (sDanceCues > 0 && ((on >= 8 && on < 10) || (on >= 24 && on < 26))) {
                    pad[0].button = (u16)sDanceCue;
                }
                return;
            }
        } else if (w->frames == -78) {
            /* glide_to X [MAX]: after Y on a plane panel. Nose-up pulses (the stick against the flight, 30 frames
               in 60, from 60 frames on: the tik_04 glide's) while the plane is short of X; at X, B (out of the
               plane, a drop). Over once he is no plane any more (landed, dropped, in the water), or never was
               one within 240 frames. A line every 10 frames. */
            static float sGlideDir;
            static int sGlideSeen;
            static float sGlideX0, sGlideY0; /* where the plane took off (far's line starts there) */
            MarioWork* m = marioGetPtr();
            const float x = (float)atof(w->name);
            const BOOL plane = m->currMotionId == 24;
            if (sWaitFrames == 0) {
                sGlideDir = x >= m->position.x ? 1.0f : -1.0f;
                sGlideSeen = 0;
            }
            if (plane) {
                sGlideSeen++;
                if (sGlideSeen == 1) {
                    sGlideX0 = m->position.x;
                    sGlideY0 = m->position.y;
                }
            }
            met = sGlideSeen > 0 ? !plane : sWaitFrames >= 240;
            if (met || sWaitFrames % 10 == 0) {
                printf("[input] frame %u: glide_to %s: at %.0f %.0f %.0f, speed %.2f, motion %d%s\n", (unsigned)sFrame,
                       w->name, m->position.x, m->position.y, m->position.z, m->baseSpeed, (int)m->currMotionId,
                       met ? (sGlideSeen > 0 ? " (down)" : " (never a plane)") : "");
                fflush(stdout);
            }
            if (!met && sWaitFrames < w->waitMax) {
                sWaitFrames++;
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
                if (plane && (m->position.x - x) * sGlideDir >= 0.0f) {
                    pad[0].button = PAD_BUTTON_B;
                } else if (plane && w->seed) {
                    /* far: hold the nose up while the plane is under a straight line from where it took off to
                       (X, END) and not slow (below 2 it dives for speed). Round 23's speed-only rule lost height
                       and flew into dokan_2's side (x stuck at -115, y 69) */
                    float endY = sGlideY0 - 150.0f, pathY;
                    sscanf(w->name, "%*f %f", &endY);
                    pathY = sGlideY0 + (m->position.x - sGlideX0) * (endY - sGlideY0) /
                                           (x - sGlideX0 != 0.0f ? x - sGlideX0 : 1.0f);
                    if (sGlideSeen >= 60 && m->position.y < pathY && m->baseSpeed >= 2.0f) {
                        pad[0].stickX = (s8)(-127.0f * sGlideDir);
                    }
                } else if (plane && sGlideSeen >= 60 && (sGlideSeen / 30) % 2 == 0) {
                    pad[0].stickX = (s8)(-127.0f * sGlideDir);
                }
                return;
            }
        } else if (w->frames == -79) {
            /* run_jump X1 [X2 X3 X4]: the stick held along x towards X1 the whole step (no standstill between the
               jumps: from one, Mario picks speed up slowly and a jump falls short); at each X in turn, once he is
               on the ground at or past it, A held 20 frames (a full jump). Over 2 frames after he lands from the
               last one. A line at each take-off and at the end. */
            static float sRunDir;
            static int sRunIdx, sRunA, sRunAir, sRunDone;
            MarioWork* m = marioGetPtr();
            float xs[4] = {0.0f, 0.0f, 0.0f, 0.0f};
            float ls[4] = {0.0f, 0.0f, 0.0f, 0.0f}; /* X>L: the stick let go in the air at L (he comes straight down) */
            BOOL hasL[4] = {FALSE, FALSE, FALSE, FALSE};
            char tok[4][32] = {"", "", "", ""};
            int count = sscanf(w->name, "%31s %31s %31s %31s", tok[0], tok[1], tok[2], tok[3]);
            /* on Yoshi's back (89d's gaps in las_21): his A only takes off from the ground (party_yoshi.c case 13,
               PARTY_FLAG_IS_GROUNDED), his flutter holds the take-off height while A is held (up to 68 frames) at
               up to 1.6 a frame, and he holds the keys (marioChkKey FALSE by design): A from the ground at the
               edge, held 66 frames */
            const BOOL yoshi = seqGetSeq() == SEQ_GAME && (u16)m->currMotionId == MARIO_MOTION_YOSHI;
            const PartyEntry* yp = yoshi ? partyGetPtr(marioGetPartyId()) : NULL;
            const BOOL ground = yoshi ? (yoshiGetStatus() == 1 && yp && (yp->flags & PARTY_FLAG_IS_GROUNDED))
                                      : m->currMotionId <= 2;
            int k;
            if (count < 0) {
                count = 0;
            }
            for (k = 0; k < count; k++) {
                hasL[k] = sscanf(tok[k], "%f>%f", &xs[k], &ls[k]) == 2;
            }
            if (sWaitFrames == 0) {
                sRunDir = xs[0] >= m->position.x ? 1.0f : -1.0f;
                sRunIdx = 0;
                sRunA = 0;
                sRunAir = 0;
                sRunDone = 0;
            }
            if (sRunA > 0 && !ground) {
                sRunAir = 1;
            }
            if (seqGetSeq() == SEQ_BATTLE || (!marioChkKey() && !yoshi)) {
                /* an enemy met on the way (dou_09's Ember hangs over the bridge's gap): its battle's frames are
                   not counted, A now and then as press_until_control's; what it did to the jump shows after */
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
                if (sFrame % 30 < 2) {
                    pad[0].button = PAD_BUTTON_A;
                }
                sRunA = 0;
                return;
            }
            if (sRunIdx >= count && (sRunAir == 0 ? sRunA == 0 : ground)) {
                sRunDone++;
            }
            if (count >= 1 && sRunDone >= 2 && (m->position.x - xs[count - 1]) * sRunDir < 25.0f) {
                /* down, but not past the last X: he fell in and was put back (or a battle cut the jump): again */
                printf("[input] frame %u: run_jump: at %.0f %.0f %.0f, not across: again\n", (unsigned)sFrame,
                       m->position.x, m->position.y, m->position.z);
                fflush(stdout);
                sRunIdx = 0;
                sRunAir = 0;
                sRunDone = 0;
            }
            met = count < 1 || sRunDone >= 2;
            if (met) {
                printf("[input] frame %u: run_jump: down at %.0f %.0f %.0f, motion %d\n", (unsigned)sFrame, m->position.x,
                       m->position.y, m->position.z, (int)m->currMotionId);
                fflush(stdout);
            }
            if (!met && sWaitFrames < w->waitMax) {
                sWaitFrames++;
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
                pad[0].stickX = (s8)(127.0f * sRunDir);
                if (!ground && sRunIdx >= 1 && hasL[sRunIdx - 1] &&
                    (m->position.x - ls[sRunIdx - 1]) * sRunDir >= 0.0f) {
                    pad[0].stickX = 0; /* over the landing asked for: no stick, straight down */
                    if (yoshi) {
                        /* on Yoshi's back A let go too: his flutter ends (party_yoshi.c case 22: A up after 14
                           frames) and he drops there, rather than flying on at 1.6 a frame for all 66 (las_24's
                           timed bridge, 89g) */
                        sRunA = 0;
                    }
                }
                if (sRunA > 0) {
                    pad[0].button = PAD_BUTTON_A;
                    sRunA--;
                } else if (sRunIdx < count && ground &&
                           (m->position.x - xs[sRunIdx]) * sRunDir >= 0.0f) {
                    printf("[input] frame %u: run_jump: jump %d at %.0f %.0f %.0f (asked %.0f), speed %.2f\n",
                           (unsigned)sFrame, sRunIdx + 1, m->position.x, m->position.y, m->position.z, xs[sRunIdx],
                           m->baseSpeed);
                    fflush(stdout);
                    pad[0].button = PAD_BUTTON_A;
                    sRunA = yoshi ? 65 : 19;
                    sRunAir = 0;
                    sRunIdx++;
                }
                return;
            }
        } else if (w->frames == -80) {
            /* jump_to X Z: one jump from where he stands to the point X, Z: the stick at it, A from the 3rd frame
               and held (on Yoshi's back: his flutter), the stick let go once over the point (he comes straight
               down). Over when his height has stood still 6 frames after frame 20, or at MAX (never a failure:
               its line says where he is). A line every 10 frames. */
            static float sJumpY;
            static int sJumpStill;
            MarioWork* m = marioGetPtr();
            float tx = 0.0f, tz = 0.0f;
            const BOOL ok = sscanf(w->name, "%f %f", &tx, &tz) == 2;
            const float dx = tx - m->position.x, dz = tz - m->position.z;
            const float len = sqrtf(dx * dx + dz * dz);
            if (sWaitFrames == 0) {
                sJumpY = m->position.y;
                sJumpStill = 0;
            }
            /* down: no air time and a still height, 3 frames running (a still height alone is not landing: Yoshi's
               flutter holds his height a while, and round 22 let go of it there) */
            sJumpStill = m->airTimer == 0 && fabsf(m->position.y - sJumpY) < 0.01f ? sJumpStill + 1 : 0;
            sJumpY = m->position.y;
            met = !ok || (sWaitFrames > 20 && sJumpStill >= 3) || sWaitFrames >= w->waitMax;
            if (met || sWaitFrames % 10 == 0) {
                printf("[input] frame %u: jump_to %s: at %.0f %.0f %.0f, %.0f away%s\n", (unsigned)sFrame, w->name,
                       m->position.x, m->position.y, m->position.z, len, met ? " (down)" : "");
                fflush(stdout);
            }
            if (!met) {
                sWaitFrames++;
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
                if (len > 5.0f) {
                    walkStick(&pad[0], dx / len, dz / len, 127.0f);
                }
                if (sWaitFrames > 2) {
                    pad[0].button = PAD_BUTTON_A;
                }
                return;
            }
        } else if (w->frames == -94) {
            met = portFlowsHolds(w->name, 0) == 1; /* until COND */
        } else if (w->frames == -26) {
            met = marioGetPtr()->position.y >= (f32)atof(w->name); /* wait_y */
        } else if (w->frames == -30) {
            met = portVfxShownLately(w->name); /* wait_vfx */
        } else if (w->frames == -123) {
            extern int portDuoEnded(void); /* duo_pc.c */
            met = portDuoEnded() >= atoi(w->name); /* wait_duo */
        } else if (w->frames == -93) {
            extern int portBrosAttacksEnded(void); /* bros_attacks_pc.c */
            met = portBrosAttacksEnded() >= atoi(w->name); /* wait_bros */
        } else if (w->frames == -73) {
            met = portCrowdChatTaken() >= (unsigned)atoi(w->name); /* wait_crowd */
        } else if (w->frames == -44 || w->frames == -88) {
            int sel = 0, num = 0;
            const char* tag = NULL;
            met = portMsgWaiting(&sel, &num, &tag) == 2; /* wait_choice */
        } else if (w->frames == -11) {
            met = swByteGet(0) >= atoi(w->name);
        } else if (w->frames == -10) {
            met = sWaitFrames > 0 && !cardIsExec(); /* save: the card is done */
        } else if (w->frames == -75) {
            extern BOOL winCheck(void); /* win_main.c: the Start menu open (press_until_menu) */
            met = winCheck();
        } else if (w->frames == -120) {
            /* press_until_log: the Journal's list taking input, its cursor on entry ID (src/window/win_log.c) */
            extern int portJournalState(int* cursorId, int* state);
            int id = -1, st = -1;
            int want = atoi(w->name);
#ifdef TTYD_BACKEND_AURORA
            /* from 0.6.0 the Journal lists eight books (win_log.c winLogInit: the game's five, Progress 11, Notes 13,
               Photos 5): a book of before that is a part of another now is looked for as the book that holds it.
               The Records (6) and the Recap (10) are in Progress while that book is on (else they keep their own
               entries); the Tracker (7) and the Quests (9) are rows of Notes; the Paper Mario 64 log (8) and the
               card players (12) are on the Tattle Log's page (4), its strip of logs */
            {
                extern int portProgressHubOn(void); /* port/include/port/progress_hub.h */
                if (want == 6 || want == 10) {
                    want = 11; /* (always a book now, whatever the hub's own switch) */
                } else if (want == 7 || want == 9) {
                    want = 13;
                } else if (want == 8 || want == 12) {
                    want = 4;
                }
            }
#endif
            met = portJournalState(&id, &st) && st == 0 && id == want;
            if (met && want != atoi(w->name)) {
                printf("[s3] runner: journal entry %d is in book %d now\n", atoi(w->name), want);
                fflush(stdout);
            }
        } else if (w->frames == -127) {
            /* wait_live: live 10 frames running (a direct boot is live a frame before the room's own fade in begins,
               and that fade can be held closed for seconds while the room's pipelines build) */
            static int sLiveRun;
            char what[96];
            sLiveRun = sWaitFrames == 0 ? 0 : sLiveRun;
            sLiveRun = portScreenLive(what, sizeof(what)) ? sLiveRun + 1 : 0;
            met = sLiveRun >= 10;
        } else if (w->frames == -121) {
            /* wait_page: a page of Paper Cut's up (port/pause_forms.h), or a Journal book of its own */
            extern int portJournalState(int* cursorId, int* state);
            int id = -1, st = -1;
            met = portJournalState(&id, &st) && ((st >= 15 && st <= 19) || (st >= 23 && st <= 25));
#ifdef TTYD_BACKEND_AURORA
            {
                extern const struct PortPausePage* portPausePage(void);
                met = met || portPausePage() != NULL;
            }
#endif
        } else if (w->frames == -124) {
            /* wait_dm: the dungeon master's menu up (port/src/aurora/dungeon_master_aurora.c) */
#ifdef TTYD_BACKEND_AURORA
            extern int portDmMenuUp(void);
            met = portDmMenuUp();
#else
            met = 1;
#endif
        } else if (w->frames == -122) {
            /* wait_tab: tab ID's page open (src/window/win_root.c), a few frames on so it takes keys */
            extern int portPauseTabState(int* cursor, int* open);
            static int sOpenFrames;
            int cursor = -1, open = -1;
            if (sWaitFrames == 0) {
                sOpenFrames = 0;
            }
            if (atoi(w->name) == INPUT_TAB_WARDROBE) {
                /* (the Wardrobe: a page over the Mario tab's or the Party tab's, port/include/port/menu3.h) */
                sOpenFrames = portPauseTabState(&cursor, &open) && portMenu3WardrobeUp() ? sOpenFrames + 1 : 0;
            } else {
                sOpenFrames = portPauseTabState(&cursor, &open) && open == atoi(w->name) ? sOpenFrames + 1 : 0;
            }
            met = sOpenFrames >= 10;
        } else if (w->frames == -92) {
            /* press_until_tab: the Start menu's tabs have the cursor on tab ID (src/window/win_root.c) */
            extern int portPauseTabState(int* cursor, int* open);
            int cursor = -1, open = -1;
            if (atoi(w->name) == INPUT_TAB_WARDROBE) {
                /* wardrobe: the cursor on the Mario tab (0), and the Wardrobe asked for once, the next time that
                   tab's page runs (the row's own A after this step lands in it, as on the Wardrobe's old tab) */
                met = portPauseTabState(&cursor, &open) && cursor == 0;
                if (met) {
                    portMenu3TestWardrobe(NULL);
                }
            } else {
                met = portPauseTabState(&cursor, &open) && cursor == atoi(w->name);
            }
        } else if (w->frames == -96 || w->frames == -97) {
            /* press_until_journal_map: the Journal's map page up; wait_journal_map: drawn, in place, and the
               cursor on AREA's place (put there each frame until the game names it: src/window/win_log.c) */
            extern int portJournalMapState(const char** selected);
            extern int portJournalMapGoto(const char* area);
            const char* sel = NULL;
            const int st = portJournalMapState(&sel);
            if (w->frames == -96) {
                met = st >= 1;
            } else {
                /* (AREA may be a remake place's key: port/remake_names.h) */
                met = st == 2 && (!w->name[0] || (sel != NULL && (strcmp(sel, w->name) == 0 || rtNameEq(w->name, sel))));
                if (!met && st >= 1 && w->name[0]) {
                    portJournalMapGoto(rtNameOf(w->name));
                }
                if (met && w->name[0]) {
                    printf("[input] frame %u: journal map: the cursor on %s\n", (unsigned)sFrame, w->name);
                    fflush(stdout);
                }
            }
        } else {
            met = w->frames == -5 ? (s32)seqGetSeq() == atoi(w->name)
                                  : gp != NULL && strcmp(gp->currentMapName, w->name) == 0;
            if (!met && w->frames == -5 && w->fought && sBattleStarts > sWalkBattleStarts) {
                /* wait_seq N MAX fought: the battle it waits for came already, the walk_to before it ran into the
                   enemy on the way (its detours online: a jump onto the foe, Mario struck first; the
                   battle over, the walk went on and the hammer after it hit nothing) */
                printf("[input] frame %u: wait_seq %s: a battle came during the walk before it: met\n",
                       (unsigned)sFrame, w->name);
                fflush(stdout);
                met = TRUE;
            }
        }
        if (!met && w->frames == -9 && seqGetSeq() == SEQ_BATTLE) {
            /* press_until_control: a battle on the way, its frames not counted (an online shared battle of four
               players ran 2861 frames, past the step's 3000 with its scene after, s51-017); the keys pressed as
               before */
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            if (sFrame % 30 < 2) {
                pad[0].button = w->buttons;
                pad[0].stickX = w->stickX;
                pad[0].stickY = w->stickY;
            }
            return;
        }
        if (!met && portStoryTestHands() && seqGetSeq() == SEQ_BATTLE && w->frames != -42 && w->frames != -46) {
            /* $TTYD_HANDS: a battle on the way is fought, not won at once: its frames not counted (the steps' MAX
               were written for the field; a real boss fight runs many minutes); the pad is the hands' */
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            return;
        }
        if (!met) {
            /* wait_peer's MAX is play time at 60 a second, never less by the wall clock: a fast paced game (300 a
               second, TTYD_SYNC_PACE) ran its 6000 frames out in 20 s while an offscreen Aurora peer was still
               starting, and the headless host and guest gave up on a watcher that came 25 s in (r51 gradd:
               grad_spectate_*, grad_streamer_*, grad_lan_find_* "never linked") */
            /* (every wait online, not wait_peer's alone: wait_map / wait_seq on a guest following the host's room,
               wait_battle and press_until_control through a shared battle, wait_crowd's chat all go at the other
               games' pace) */
            const int wallShort = (w->frames == -29 || w->frames == -127 || portStateSyncOn()) &&
                                  ssNetMs() - sWaitStartMs < (unsigned long long)w->waitMax * 1000ull / 60ull;
            if (++sWaitFrames > w->waitMax && !wallShort) {
                if (w->frames == -94) {
                    char line[384];
                    portFlowsStateLine(line, sizeof(line));
                    printf("[flows] FAIL: until %s not reached in %d frames (%s)\n", w->name, (int)w->waitMax, line);
                }
                printf("[input] FAIL: %s not reached in %d frames (sequence %d, map '%s')\n", w->text,
                       (int)w->waitMax, (int)seqGetSeq(), gp != NULL ? gp->currentMapName : "");
                fflush(stdout);
                portStoryTestDumpScripts("the step ran out"); /* what holds this game (the host's too) */
                portSettingsDumpNow(); /* tests: $TTYD_SETTINGS_DUMP, a failed run's too */
                portTestExit(5);
            }
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            /* press_until_seq: a 2-frame press every 30. press_until_control presses only while Mario has
             * no control: next to an NPC, a press once his control was back started the talk again the
             * moment it ended, so the 60 frames of control never came (gor_01's Bob-omb, gor_02's Frankly) */
            if (sWaitFrames % 30 < 2 && (w->frames != -9 || sControlFrames == 0)) {
                pad[0].button = w->buttons;
                pad[0].stickX = w->stickX;
                pad[0].stickY = w->stickY;
            }
            return;
        }
        printf("[input] frame %u: reached after %d frames\n", (unsigned)sFrame, (int)sWaitFrames);
        fflush(stdout);
        sWaitFrames = -1;
    }
    if (sShotHold[0] != '\0') {
        /* shot NAME: held until its capture is taken (the frame drawn and copied) */
        if (portShotQueued(sShotHold) && ++sShotHoldFrames <= SHOT_HOLD_MAX) {
            if (!sShotHoldDev) {
                memset(&pad[0], 0, sizeof(pad[0]));
                pad[0].err = PAD_ERR_NONE;
            }
            return;
        }
        if (sShotHoldFrames > SHOT_HOLD_MAX) {
            printf("[input] FAIL: shot %s: not taken in %d frames\n", sShotHold, SHOT_HOLD_MAX);
            fflush(stdout);
        }
        sShotHold[0] = '\0';
    }
    if (sLoopUntil != 0 && sFrame >= sLoopUntil) {
        /* (a looping script: $TTYD_EXIT_FRAMES of it run, it ends as at its `end`, the step under way cut) */
        sLeft = 0;
        sLoopEnd = 1;
    }
    while (sLeft <= 0) {
        if (sLoopEnd || (sCur >= 0 && sSteps[sCur].frames == -2)) {
            /* end: wait for a pending capture, then leave (the fingerprint file ends here: the
               capture takes a few frames more or less on Aurora, its readback in real time) */
            static u32 sEndHeld;
            if (getenv("TTYD_ACHIEVEMENT_SHOTS") != NULL && portAchievementToastsPending() > 0 && sEndHeld < 1800) {
                /* (and a toast up or waiting, under $TTYD_ACHIEVEMENT_SHOTS: until it has gone, its marks taken, 30 s
                   at most. A full run's segment ended 18 frames after its toast came up, before its first mark:
                   gm_achv_prologue) */
                sEndHeld++;
                return;
            }
            portTestEnding();
            if (!portShotPending()) {
                printf("[input] end\n");
                fflush(stdout);
                if (getenv("TTYD_SETTINGS_SAVE_AT_END") != NULL) {
                    portSettingsSave(); /* tests: what any save writes then (a run's own values left out) */
                }
                portSettingsDumpNow(); /* tests: $TTYD_SETTINGS_DUMP (tools/port/settings_fuzz.py) */
                portTestExit(0);
            }
            return;
        }
        if (++sCur >= sCount) {
            sState = 3;
            return;
        }
        s = &sSteps[sCur];
        if (s->onMap[0] && (gp == NULL || strcmp(gp->currentMapName, s->onMap) != 0)) {
            printf("[input] frame %u: (not on %s: passed over) %s\n", (unsigned)sFrame, s->onMap, s->text);
            fflush(stdout);
            continue;
        }
        if (s->unless[0] && portFlowsHolds(s->unless, 0) == 1) {
            printf("[input] frame %u: (%s: passed over) %s\n", (unsigned)sFrame, s->unless, s->text);
            fflush(stdout);
            continue;
        }
        printf("[input] frame %u: %s\n", (unsigned)sFrame, s->text);
        fflush(stdout);
        if (s->frames == -43) {
            /* loop: from the top, not twice in one frame (a script of steps with no frames stood the game still) */
            static u32 sLoopFrame = 0xFFFFFFFFu;
            if (sLoopFrame == sFrame) {
                sState = 3;
                return;
            }
            sLoopFrame = sFrame;
            if (sLoopUntil == 0) {
                const char* v = getenv("TTYD_EXIT_FRAMES");
                sLoopUntil = v != NULL && atoi(v) > 0 ? (u32)atoi(v) : 0xFFFFFFFFu;
            }
            sCur = -1;
            continue;
        }
        if (s->frames == -1) {
            /* with the map warp (map_sweep --input), named <map>__<NAME> */
            const char* map = getenv("TTYD_MAP");
            char name[128];
            if (map != NULL && *map) {
                /* the map's name without the entrance ("eki_02,s_bero") */
                snprintf(name, sizeof(name), "%.*s__%s", (int)strcspn(map, ","), map, s->name);
            } else {
                snprintf(name, sizeof(name), "%s", s->name);
            }
            portShotRequest(name);
            if (portShotQueued(name)) {
                /* held until it is taken (below): the next step's press or setting lands after the frame it
                   pictures, never in it */
                snprintf(sShotHold, sizeof(sShotHold), "%s", name);
                sShotHoldFrames = 0;
                sShotHoldDev = sCur > 0 && sSteps[sCur - 1].frames == -40; /* (a dev row: pad 1 the devices') */
                if (!sShotHoldDev) {
                    memset(&pad[0], 0, sizeof(pad[0]));
                    pad[0].err = PAD_ERR_NONE;
                }
                return;
            }
            continue;
        }
        if (s->frames == -81) {
            /* through: at once, the script goes on with those keys carried (throughApply) */
            const Step* from = s->waitMax ? s : sLastHeld >= 0 ? &sSteps[sLastHeld] : NULL;
            if (from == NULL) {
                printf("[input] FAIL: through: no step held anything yet (through KEYS, or through stick X Y)\n");
            } else {
                sThrough.on = 1;
                sThrough.buttons = from->buttons;
                sThrough.stickX = from->stickX;
                sThrough.stickY = from->stickY;
                sThrough.substickX = from->substickX;
                sThrough.substickY = from->substickY;
                sThrough.trigL = from->trigL;
                sThrough.trigR = from->trigR;
                printf("[input] through: buttons 0x%x, stick %d %d held on\n", (unsigned)sThrough.buttons,
                       (int)sThrough.stickX, (int)sThrough.stickY);
            }
            fflush(stdout);
            continue;
        }
        if (s->frames == -86) {
            /* release [stick|buttons] */
            if (s->waitMax != 2) {
                sThrough.stickX = sThrough.stickY = sThrough.substickX = sThrough.substickY = 0;
            }
            if (s->waitMax != 1) {
                sThrough.buttons = 0;
                sThrough.trigL = sThrough.trigR = 0;
            }
            sThrough.on = sThrough.buttons || sThrough.stickX || sThrough.stickY || sThrough.substickX ||
                          sThrough.substickY || sThrough.trigL || sThrough.trigR;
            continue;
        }
        if (s->frames == -82 || s->frames == -83 || s->frames == -84 || s->frames == -85) {
            /* expect control|motion|moved, watch: its first frame now (a check already true goes on at once) */
            sCheckFrames = 0;
            if (checkFrame(pad)) {
                return;
            }
            continue;
        }
        if (s->frames == -32 || s->frames == -33 || s->frames == -34) {
            scriptPadStep(s); /* pad N KEYS / unplug N / plug N: at once, the script goes on */
            continue;
        }
        if (s->frames == -39) {
#ifdef TTYD_BACKEND_AURORA
            if (sKeyLeft > 0) {
                portStoryTestKey(sKeyName, 0); /* (one at a time: the last one let go first) */
            }
            snprintf(sKeyName, sizeof(sKeyName), "%s", s->name);
            sKeyLeft = s->waitMax > 0 ? s->waitMax : 1;
            sKeyFresh = 1;
            printf("[input] key %s down: %s\n", s->name, portStoryTestKey(s->name, 1) ? "sent" : "no such key");
#else
            printf("[input] key %s: no keyboard on headless\n", s->name);
#endif
            fflush(stdout);
            continue;
        }
        if (s->frames == -37) {
#ifdef TTYD_BACKEND_AURORA
            const char* why = NULL;
            const int ok = portTogetherTest(s->name, &why);
            printf("[input] together %s: %s\n", s->name, ok ? "done" : why != NULL ? why : "refused");
#else
            printf("[input] together %s: refused (the Multiplayer page is Aurora's)\n", s->name);
#endif
            fflush(stdout);
            continue;
        }
        if (s->frames == -36) {
            if (s->stickX == 7) {
                printf("[input] online quit: the app closes on purpose\n");
                portStateSyncAppQuit(); /* (as vi_aurora.c's AURORA_EXIT: the room left as by Leave) */
                fflush(stdout);
                fflush(stderr);
                portTestExit(0);
            } else if (s->stickX == 9) {
#ifdef TTYD_BACKEND_AURORA
                extern void portSpectateTestTap(void); /* (port/settings/features/spectate.cpp) */
                portSpectateTestTap();
                printf("[input] online spectate_tap\n");
#else
                printf("[input] online spectate_tap: no strip here (headless)\n");
#endif
                fflush(stdout);
            } else if (s->stickX == 10) {
                printf("[input] online enemy_to_seat\n");
                fflush(stdout);
                portStateSyncTestEnemyToSeat();
            } else if (s->stickX == 8) {
                printf("[input] online stall %s\n", s->name);
                fflush(stdout);
                portStateSyncTestStall(atoi(s->name));
            } else if (s->stickX == 4) {
                portStateSyncMarkLastPause();
            } else if (s->stickX == 5 || s->stickX == 6) {
                portStateSyncTestPause(s->stickX == 5);
            } else if (s->stickX == 2 || s->stickX == 3) {
                const char* why = NULL;
                const int ok = portStateSyncHandoff(atoi(s->name), s->stickX == 3, &why);
                printf("[input] online handoff %s%s: %s\n", s->name, s->stickX == 3 ? " leave" : "",
                       ok ? "asked" : why != NULL ? why : "no");
            } else if (s->stickX) {
                char text[64];
                const char* port = getenv("TTYD_SYNC_PORT");
                /* (an address with no port: the session's, as $TTYD_SYNC_MENU_JOIN_AT's) */
                if (strcmp(s->name, "port") == 0 && port != NULL) {
                    snprintf(text, sizeof(text), "[::1]:%s", port);
                } else {
                    snprintf(text, sizeof(text), "%s", s->name);
                }
                printf("[input] online join %s: %s\n", text, portStateSyncJoin(text) ? "on" : portStateSyncNote());
            } else {
                /* (online leave end: the page's End the room for everyone, nobody takes it on; a plain online
                 * leave of the host in a relay room playing together passes the room on, the succession Lab) */
                const BOOL end = strcmp(s->name, "end") == 0;
                printf("[input] online leave%s\n", end ? " end" : "");
                if (end) {
                    portStateSyncLeaveEnd();
                } else {
                    portStateSyncLeave();
                }
            }
            fflush(stdout);
            continue;
        }
        if (s->frames == -3) {
            /* battle [N]; N may also come from $TTYD_BATTLE_SETUP (map_sweep --battles) */
            const char* n = s->name[0] ? s->name : getenv("TTYD_BATTLE_SETUP");
            if (sBattleOwn) {
                sBattleOwn = FALSE; /* (the fight an enemy began: the -90 wait took it) */
                continue;
            }
            sBattlesTaken = sBattleStarts + 1; /* (this one, as it begins) */
            startBattle(n != NULL && *n ? atoi(n) : -1, strstr(s->name, " foe") != NULL);
            continue;
        }
        if (s->frames == -41) {
            /* setting KEY VALUE: at once, the script goes on */
            char key[64];
            int value = 0, *at = NULL;
            if (sscanf(s->name, "%63s %d", key, &value) == 2) {
                at = portSettingsFind(key);
            }
            if (at != NULL) {
                *at = value;
                printf("[input] setting %s = %d\n", key, value);
            } else if (sscanf(s->name, "%63s %d", key, &value) == 2 && portSettingsSetKey(key, strchr(s->name, ' ') + 1)) {
                /* a fixed field (msaa, language...) or one not declared yet: set by its key as a preset does, then
                   applied as after the settings page's change */
                portSettingsApply();
                printf("[input] setting %s = %d (by key)\n", key, value);
            } else {
                printf("[input] setting %s: no such declared setting\n", s->name);
            }
            fflush(stdout);
            continue;
        }
        if (s->frames == -40) {
            /* dev ...: its frames with controller 1 the devices' (below) */
            sLeft = portFlowsStep(s->name);
            if (sLeft <= 0) {
                continue;
            }
            break;
        }
        if (s->frames == -10) {
            printf("[input] save: slot %d, map '%s', story %d\n", (int)gp->saveSlot, gp->currentMapName,
                   (int)swByteGet(0));
            fflush(stdout);
            /* a Save Block's kind of save (evt_memcard_save's LW(0) 0): loaded,
             * it resumes here. The new file's first save left 23 ("start the
             * prologue"), and a save before the first Save Block loaded as a
             * new game */
            swByteSet(GSW_SAVE_RESUME_KIND, 0);
            if (sPuniSave != NULL && portRelCurrentName() != NULL && strcmp(portRelCurrentName(), "mri") == 0) {
                /* the Great Tree: the Punies' places first, as its Save Blocks do (followers come back with
                   Mario, strays where they are); without it a load brought back 12 of 94 */
                sPuniSave();
                printf("[input] save: the Punies' places written (as a Save Block does)\n");
                fflush(stdout);
            }
            cardWrite(gp->saveSlot);
        }
        if (s->frames == -5 || s->frames == -6 || s->frames == -9 || s->frames == -75 || s->frames == -10 || s->frames == -11 || s->frames == -26 ||
            s->frames == -27 || s->frames == -29 || s->frames == -30 || s->frames == -31 || s->frames == -35 ||
            s->frames == -38 || s->frames == -42 || s->frames == -44 || s->frames == -88 || s->frames == -45 ||
            s->frames == -46 || s->frames == -47 || s->frames == -73 || s->frames == -76 || s->frames == -77 ||
            s->frames == -78 || s->frames == -79 || s->frames == -80 || s->frames == -90 || s->frames == -91 || s->frames == -92 ||
            s->frames == -93 || s->frames == -94 || s->frames == -96 || s->frames == -97 || s->frames == -120 || s->frames == -121 ||
            s->frames == -122 || s->frames == -123 || s->frames == -124 || s->frames == -127) {
            if (s->frames == -77) {
                sDanceCues = 0; /* (this dance's prompts only) */
            }
            if (s->frames == -94 && portFlowsHolds(s->name, 1) < 0) {
                /* (a check flows_pc.c doesn't know: said, never a silent pass) */
                printf("[flows] FAIL: until %s: no such check\n", s->name);
                fflush(stdout);
                continue;
            }
            sWaitFrames = 0;
            sWaitStartMs = ssNetMs();
            sCoopSettledSeen = 0;
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            return;
        }
        if (s->frames == -23) {
            snprintf(sWalkMap, sizeof(sWalkMap), "%s", gp != NULL ? gp->currentMapName : "");
            sWalkFrames = 0;
            sWalkStuck = 0;
            sWalkDetour = 0;
            sWalkTries = 0;
            sWalkScene = 0;
            sWalkReload = FALSE;
            sWalkBattle = FALSE;
            sWalkItem = FALSE;
            sWalkBattleStarts = sBattleStarts;
            sWalkPrev = marioGetPtr()->position;
            if (s->stickX == 3) {
                sFightNpc = nearestEnemy();
                if (sFightNpc < 0 && s->seed != 0) {
                    printf("[input] fight: no enemy NPC left on this map (any: passed on)\n");
                    fflush(stdout);
                    sWalkFrames = -1;
                    continue;
                }
                if (sFightNpc < 0) {
                    printf("[input] fight: no enemy NPC on this map\n");
                    fflush(stdout);
                    portTestExit(6);
                }
            }
            memset(&pad[0], 0, sizeof(pad[0]));
            pad[0].err = PAD_ERR_NONE;
            return;
        }
        if (s->frames == -8) {
            Vec pos;
            if (sscanf(s->name, "%f %f %f", &pos.x, &pos.y, &pos.z) != 3) {
                hitObjGetPos(s->name, &pos);
            }
            marioGetPtr()->position = pos;
            continue;
        }
        if (s->frames == -7) {
            pauseFor(atoi(s->name));
            continue;
        }
        if (s->frames == -98) {
            if (strcmp(s->name, "-") == 0) {
                sMapMusicArea[0] = '\0';
                portMapMusicLeave();
            } else {
                snprintf(sMapMusicArea, sizeof(sMapMusicArea), "%s", s->name);
            }
            continue;
        }
        if (s->frames == -4) {
            pouchSetHP((s16)atoi(s->name)); /* e.g. 1, so the next hit ends in a Game Over */
            portStoryTestHoldHp();          /* (TTYD_GOD's refill leaves it so until a battle is over) */
            continue;
        }
        if (s->frames == -13) {
            const s32 v = s->waitMax;
            if (strncmp(s->name, "npcpin:", 7) == 0) {
                char who[64] = "";
                float px = 0, py = 0, pz = 0;
                NpcWork* nw = npcGetWorkPtr();
                NpcEntry* hit = NULL;
                s32 i;
                if (sscanf(s->name + 7, "%63s %f %f %f", who, &px, &py, &pz) == 4) {
                    const int index = who[0] >= '0' && who[0] <= '9' ? atoi(who) : -1;
                    for (i = 0; hit == NULL && i < nw->total; i++) {
                        NpcEntry* n = &nw->entries[i];
                        if ((n->flags & NPC_FLAG_USED) && (index >= 0 ? i == index : strcmp(n->description, who) == 0)) {
                            hit = n;
                        }
                    }
                    if (hit == NULL && index < 0) {
                        hit = npcByTestName(who);
                    }
                }
                if (hit != NULL) {
                    if (hit->regularEvtId != 0) {
                        evtDeleteID(hit->regularEvtId);
                        hit->regularEvtId = 0;
                    }
                    hit->position.x = px;
                    hit->position.y = py;
                    hit->position.z = pz;
                    printf("[input] frame %u: npc_pin %s at %.0f %.0f %.0f (its wander stopped)\n", (unsigned)sFrame, who,
                           px, py, pz);
                } else {
                    printf("[input] frame %u: npc_pin %s: no such NPC\n", (unsigned)sFrame, who);
                }
            } else if (strncmp(s->name, "ui:", 3) == 0) {
                portUiClickQueue(s->name + 3);
            } else if (strncmp(s->name, "fade:", 5) == 0) {
                char what[16] = "", arg[16] = "";
                int ms = 0, r = 0, g = 0, b = 0;
                sscanf(s->name + 5, "%15s %15s %d,%d,%d", what, arg, &r, &g, &b);
                ms = atoi(arg);
                if (strcmp(what, "reset") == 0) {
                    int i;
                    for (i = 0; i < 5; i++) {
                        fadeReset(i);
                    }
                    printf("[input] fade reset\n");
                } else if (strcmp(what, "tec") == 0 || strcmp(what, "soft") == 0 || strcmp(what, "white") == 0) {
                    const int on = strcmp(arg, "on") == 0;
                    if (what[0] == 't') {
                        on ? fadeTecOn() : fadeTecOff();
                    } else if (what[0] == 's') {
                        on ? fadeSoftFocusOn() : fadeSoftFocusOff();
                    } else {
                        on ? fadeWhiteOutOn() : fadeWhiteOutOff();
                    }
                    printf("[input] fade %s %s\n", what, on ? "on" : "off");
                } else {
                    GXColor c;
                    c.r = (u8)r;
                    c.g = (u8)g;
                    c.b = (u8)b;
                    c.a = 255;
                    fadeEntry(atoi(what), ms, c);
                    printf("[input] fade %d %d ms\n", atoi(what), ms);
                }
                fflush(stdout);
            } else if (strncmp(s->name, "fx:", 3) == 0) {
                char what[16] = "";
                int type = 0, n = 1, dur = 120;
                Vec at = {0.0f, 0.0f, 0.0f};
                void* e = NULL;
                sscanf(s->name + 3, "%15s %d %d %d", what, &type, &n, &dur);
                if (marioGetPtr() != NULL) {
                    at = marioGetPtr()->position;
                    at.y += 50.0f;
                }
                if (strcmp(what, "minigame") == 0) {
                    e = effMiniGameEntry(type, 0.0f, 0.0f, 0.0f);
                } else if (strcmp(what, "break") == 0) {
                    e = effBreakEntry(type, dur, 0.0f, 80.0f, 0.0f);
                } else if (strcmp(what, "levelup") == 0) {
                    e = effLevelupEntry(type, 0.0f, 50.0f, 100.0f, dur);
                } else if (strcmp(what, "pointget") == 0) {
                    e = effPointGetEntry(type, 0.0f, 90.0f, 0.0f, n, dur);
                } else if (strcmp(what, "stageclear") == 0) {
                    e = effStageClearEntry(type, at.x, at.y, at.z);
                } else if (strcmp(what, "rankup") == 0) {
                    e = effRankupEntry(type, at.x, at.y, at.z);
                } else if (strcmp(what, "updown") == 0) {
                    e = effUpdownEntry(type, at.x, at.y, at.z + 20.0f, n, dur);
                } else if (strcmp(what, "nice") == 0) {
                    e = effNiceEntry(type, at.x - 60.0f, at.y, at.z);
                }
                printf("[input] fx %s %d: %s\n", what, type, e != NULL ? "spawned" : "no such effect");
                fflush(stdout);
            } else if (strncmp(s->name, "msg:", 4) == 0) {
                inputMsgStep(s->name + 4);
            } else if (strncmp(s->name, "sfx:", 4) == 0) {
                char* at = strchr(s->name + 4, '@');
                if (at != NULL && marioGetPtr() != NULL) {
                    Vec pos = marioGetPtr()->position;
                    float d[3] = {0.0f, 0.0f, 0.0f};
                    *at = '\0';
                    sscanf(at + 1, "%f,%f,%f", &d[0], &d[1], &d[2]);
                    pos.x += d[0];
                    pos.y += d[1];
                    pos.z += d[2];
                    printf("[input] sfx %s at %.0f %.0f %.0f: %d\n", s->name + 4, pos.x, pos.y, pos.z,
                           (int)psndSFXOn_3D(s->name + 4, &pos));
                } else {
                    printf("[input] sfx %s: %d\n", s->name + 4, (int)psndSFXOn(s->name + 4));
                }
                fflush(stdout);
            } else if (strcmp(s->name, "loadout_store") == 0) {
                printf("[input] loadout_store %d: %d badges\n", v, portLoadoutStore(v - 1));
                fflush(stdout);
            } else if (strcmp(s->name, "give") == 0) {
                pouchGetItem((ItemType)v);
            } else if (strcmp(s->name, "keep") == 0) {
                printf("[input] keep 0x%x: %d\n", (unsigned)v, (int)pouchAddKeepItem((s16)v));
                fflush(stdout);
            } else if (strcmp(s->name, "drop") == 0) {
                /* drop ITEM: the item lies at Mario's feet and is picked up as one on the field is (an upgrade's
                 * important item ceremony and all: #32's repro); drop ITEM GSWF: kept by that saved flag, as a
                 * place's own item is (the open world's "10 Coins" by its place) */
                MarioWork* mario = marioGetPtr();
                if (mario != NULL) {
                    itemEntry(mario->position.x, mario->position.y, mario->position.z, NULL, v, ITEM_ENTRY_STAY,
                              s->seed != 0 ? GSWF((s32)s->seed) : -1, NULL);
                    if (s->seed != 0) {
                        printf("[input] drop 0x%x at Mario, flag %u\n", (unsigned)v, (unsigned)s->seed);
                    } else {
                        printf("[input] drop 0x%x at Mario\n", (unsigned)v);
                    }
                    fflush(stdout);
                }
            } else if (strcmp(s->name, "drop_ahead") == 0) {
                /* drop_ahead ITEM: the same, 40 units to Mario's right, where he doesn't pick it up at once (tests
                 * that shoot a dropped item: dropped at his feet, it was his before the still) */
                MarioWork* mario = marioGetPtr();
                if (mario != NULL) {
                    itemEntry(mario->position.x + 40.0f, mario->position.y, mario->position.z, NULL, v, ITEM_ENTRY_STAY,
                              -1, NULL);
                    printf("[input] drop_ahead 0x%x by Mario\n", (unsigned)v);
                    fflush(stdout);
                }
            } else if (strcmp(s->name, "drop_by_p2") == 0) {
                /* drop_by_p2 ITEM: the same, 40 units to the right of player 2's character (Brothers mode's Luigi,
                 * else the one player 2 walks), for that character to walk into (partners grab items, #128) */
                PartyEntry* p2 = portBrothersOn() ? portBrothersFieldLuigi() : portCoopHelperEntry(0);
                if (p2 != NULL) {
                    itemEntry(p2->position.x + 40.0f, p2->position.y, p2->position.z, NULL, v, ITEM_ENTRY_STAY, -1,
                              NULL);
                    printf("[input] drop_by_p2 0x%x at %.0f %.0f %.0f\n", (unsigned)v, p2->position.x + 40.0f,
                           p2->position.y, p2->position.z);
                } else {
                    printf("[input] drop_by_p2 0x%x: player 2 has no character\n", (unsigned)v);
                }
                fflush(stdout);
            } else if (strcmp(s->name, "join") == 0) {
                portSpmPixlJustJoined(v); /* (as the story's evt_pouch_party_join: itself through its primer) */
                partyJoin((PartyId)v);
            } else if (strcmp(s->name, "leave") == 0) {
                partyLeft((PartyId)v); /* (as the story's evt_pouch_party_left: Doopliss takes them in jin_04) */
            } else if (strcmp(s->name, "party") == 0) {
                if (v > 0 && v < MAIN_PARTY_MEMBER_MAX) {
                    partyJoin((PartyId)v); /* (a follower, 8 and up, joins nothing: the pouch has the seven) */
                }
                marioPartyKill();
                marioPartyEntry((PartyId)v);
            } else if (strcmp(s->name, "mail") == 0) {
                pouchReceiveMail(v); /* (as the post arrives: received, unread) */
            } else if (strcmp(s->name, "story") == 0) {
                swByteSet(0, v);
            } else if (strcmp(s->name, "story_played") == 0) {
                swByteSet(0, v); /* (as evtmgr_cmd.c's evtSetValue counts a script's write of GSW 0) */
                gPortStoryScriptValue = v;
                gPortStoryScriptWrites++;
            } else if (strcmp(s->name, "flag") == 0) {
                swSet(v);
            } else if (strcmp(s->name, "audience") == 0) {
                pouchSetAudienceNum((f32)v);
            } else if (strcmp(s->name, "audience_throw") == 0) {
                const int who = gp != NULL && gp->inBattle ? portAudienceThrowTest() : -1;
                printf("[input] audience_throw: %s %d\n", who >= 0 ? "member" : "nobody can (no battle, or no one fit):",
                       who);
                fflush(stdout);
            } else if (strcmp(s->name, "foe_hp") == 0) {
                printf("[input] foe_hp: %d enemies at %d HP\n", gp != NULL && gp->inBattle ? portFoeHpTest(v) : 0, v);
                fflush(stdout);
            } else if (strcmp(s->name, "partner_confuse") == 0) {
                printf("[input] partner_confuse %d: %s%c", v,
                       gp != NULL && gp->inBattle && portPartnerConfuseTest(v) ? "the partner is confused" : "not set (no battle, no partner)", 10);
                fflush(stdout);
            } else if (strcmp(s->name, "extra_sleep") == 0 || strcmp(s->name, "extra_confuse") == 0 ||
                       strcmp(s->name, "extra_hp") == 0) {
                const int set = gp != NULL && gp->inBattle &&
                                (strcmp(s->name, "extra_sleep") == 0     ? portExtraSleepTest(v)
                                 : strcmp(s->name, "extra_confuse") == 0 ? portExtraConfuseTest(v)
                                                                          : portExtraHpTest(v));
                printf("[input] %s %d: %s%c", s->name, v, set ? "set on player 3's (or 4's) own fighter"
                                                              : "not set (no battle, no extra standing)", 10);
                fflush(stdout);
            } else if (strcmp(s->name, "foe_status") == 0) {
                printf("[input] foe_status 0x%x %d: %d enemies%c", v, (int)s->seed,
                       gp != NULL && gp->inBattle ? portFoeStatusTest(v, (int)s->seed) : 0, 10);
                fflush(stdout);
            } else if (strcmp(s->name, "mario_status") == 0) {
                printf("[input] mario_status 0x%x %d: %s%c", v, (int)s->seed,
                       gp != NULL && gp->inBattle && portMarioStatusTest(v, (int)s->seed) ? "set on Mario"
                                                                                          : "not set (no battle, or Mario down)",
                       10);
                fflush(stdout);
            } else if (strcmp(s->name, "partner_sleep") == 0) {
                printf("[input] partner_sleep %d: %s%c", v,
                       gp != NULL && gp->inBattle && portPartnerSleepTest(v) ? "the partner is asleep" : "not set (no battle, no partner)", 10);
                fflush(stdout);
            } else if (strcmp(s->name, "lottery_day") == 0) {
                /* lottery_day RANK: the save as on the day a lottery number wins prize RANK (0 the jackpot .. 3
                 * the fourth): number 1234 bought five and a half days ago, that prize's secret day the fifth,
                 * the board last read yesterday. The game's own evt_lottery (the board, Lucky) then draws
                 * today's number to match, as it does when the console's clock reaches that day. */
                if (gp != NULL && v >= 0 && v <= 3) {
                    lottery_info* lot = &gp->lotteryInfo;
                    const OSTime now = OSGetTime();
                    const OSTime day = (OSTime)OS_TIMER_CLOCK * 86400;
                    lot->flags = LOTTERY_FLAG_DRAWN | LOTTERY_FLAG_TICKET;
                    lot->number = 1234;
                    lot->todayNum = 5678;
                    lot->buyTime = now - day * 5 - day / 2;
                    lot->lastTime = now - day;
                    lot->days[0] = 300;
                    lot->days[1] = 100;
                    lot->days[2] = 30;
                    lot->days[3] = 9;
                    lot->days[v] = 5;
                    lot->times[0] = 0;
                    lot->times[1] = 0;
                    if (pouchCheckItem(ITEM_LOTTERY_PICK) == 0) {
                        pouchGetItem(ITEM_LOTTERY_PICK);
                    }
                    printf("[input] lottery_day %d: number 1234 held, its prize %d day is today\n", v, v);
                } else {
                    printf("[input] lottery_day %d: not set (no game, or a rank outside 0..3)\n", v);
                }
                fflush(stdout);
            } else if (strcmp(s->name, "yoshi_color") == 0) {
                /* (tests: the pouch's three bits as they are, 7 too: a garbled progress's) */
                pouchSetPartyColor(PARTNER_YOSHI, v);
                printf("[input] yoshi_color %d: read back %d\n", v, (int)pouchGetPartyColor(PARTNER_YOSHI));
                fflush(stdout);
            } else if (strcmp(s->name, "coins") == 0) {
                pouchSetCoin(v);
            } else if (strcmp(s->name, "sp") == 0) {
                pouchSetAP((s16)v);
            } else if (strcmp(s->name, "fp") == 0) {
                pouchSetFP((s16)v);
            } else if (strcmp(s->name, "maxsp") == 0) {
                pouchGetPtr()->maximumSP = (s16)v;
            } else if (strcmp(s->name, "maxhp") == 0) {
                pouchSetMaxHP((s16)v);
                pouchSetHP((s16)v);
            } else if (strcmp(s->name, "gsw") == 0) {
                swByteSet(v, (s32)s->seed);
            } else if (strcmp(s->name, "lsw") == 0) {
                _swByteSet(v, (u8)s->seed); /* (lsw N V: the area's own word N, LSW(N)) */
            } else if (strcmp(s->name, "bgm_off") == 0) {
                /* (bgm_off: the field's music faded out, both channels: a game that never had a scene's music) */
                psndBGMOff(PSND_FADE_OUT | PSND_CH(0));
                psndBGMOff(PSND_FADE_OUT | PSND_CH(1));
            } else if (strcmp(s->name, "maxfp") == 0) {
                pouchGetPtr()->baseMaxFP = (s16)v; /* (as a level-up raises it) */
                pouchSetMaxFP((s16)v);
                pouchSetFP((s16)v);
            } else if (strcmp(s->name, "level") == 0) {
                pouchGetPtr()->level = (s16)v;
            } else if (strcmp(s->name, "starpoints") == 0) {
                pouchGetPtr()->starPoints = (s16)v; /* (99: the next battle's Star Points bring a level-up) */
            } else if (strcmp(s->name, "bros_hp") == 0 || strcmp(s->name, "bros_fp") == 0) {
                /* bros_hp N / bros_fp N: Brothers mode's Luigi's HP or FP between battles */
                int hp, fp;
                portBrothersGetStats(&hp, &fp);
                portBrothersSetStats(s->name[5] == 'h' ? v : hp, s->name[5] == 'f' ? v : fp);
            } else if (strcmp(s->name, "maxbp") == 0) {
                /* maxbp N: N BP, all of it free (worn badges' costs taken off) */
                PouchData* pouch = pouchGetPtr();
                pouch->availableBP = (s16)(pouch->availableBP + v - pouch->maximumBP);
                pouch->maximumBP = (s16)v;
            } else if (strcmp(s->name, "star_rank") == 0 && v >= 0 && v <= 3) {
                pouchGetPtr()->rank = (s16)v; /* (shared online with Mario's stats: the higher one) */
            } else if (strcmp(s->name, "rank") == 0 && v >= 0 && v <= 2) {
                /* rank N: every partner at that rank (0 Normal, 1 Super, 2 Ultra), HP to the rank's, as Merlon */
                s32 i;
                for (i = 1; i < 8; i++) {
                    PouchPartyData* pd = &pouchGetPtr()->partyData[i];
                    pd->HPLevel = pd->attackLevel = pd->techLevel = (s16)v;
                }
                pouchRevisePartyParam();
                for (i = 1; i < 8; i++) {
                    pouchGetPtr()->partyData[i].currentHP = pouchGetPtr()->partyData[i].maximumHP;
                }
            } else if (strcmp(s->name, "stars") == 0) {
                pouchGetPtr()->starPowersObtained = (u16)v;
            } else if (strcmp(s->name, "swap") == 0) {
                portQuickSwapPressCoop(); /* (as the second player's: on whether or not the Enhancements quick-swap is) */
            } else if (strncmp(s->name, "companion_", 10) == 0) {
                const char* what = s->name + 10;
                float x = 0.0f, y = 0.0f;
                if (strncmp(what, "tap ", 4) == 0 && sscanf(what + 4, "%f %f", &x, &y) == 2) {
                    portCompanionMenuTap(x, y); /* the second screen's Start menu (companion_menu.h) */
                } else if ((strncmp(what, "down ", 5) == 0 || strncmp(what, "move ", 5) == 0 || strncmp(what, "up ", 3) == 0) &&
                           sscanf(what + (what[0] == 'u' ? 3 : 5), "%f %f", &x, &y) == 2) {
                    /* a finger on it (touch mode, the Lab second_screen_controls): as the presenters, only in it
                       (else a click, companion tap) */
                    if (!portCompanionTouchMode()) {
                        printf("[input] companion %.*s: not in touch mode (the Lab second_screen_controls off)\n",
                               (int)strcspn(what, " "), what);
                        fflush(stdout);
                    } else {
                        portCompanionMenuTouch(what[0] == 'd'   ? PORT_COMPANION_TOUCH_DOWN
                                               : what[0] == 'm' ? PORT_COMPANION_TOUCH_MOVE
                                                                : PORT_COMPANION_TOUCH_UP,
                                               x, y);
                    }
                } else if (strncmp(what, "shot ", 5) == 0) {
                    char name[48];
                    if (sscanf(what + 5, "%47s", name) == 1) {
                        portCompanionMenuShot(name);
                    }
                } else if (strncmp(what, "button ", 7) == 0) {
                    static const char* const kNames[] = {"", "a", "b", "up", "down", "left", "right", "l", "r", "x", "y", "z"};
                    int k;
                    for (k = 1; k < (int)(sizeof(kNames) / sizeof(kNames[0])); k++) {
                        if (strncmp(what + 7, kNames[k], strlen(kNames[k])) == 0 && (what[7 + strlen(kNames[k])] == ' ' || what[7 + strlen(kNames[k])] == 0)) {
                            portCompanionMenuButton(k);
                        }
                    }
                } else if (strncmp(what, "ask ", 4) == 0) {
                    /* companion ask N: the second screen's PORT_COMPANION_ASK_N (2: the Ragged Diary read, as
                       Important Items starts it) */
                    portCompanionTap(PORT_COMPANION_TAP_ASK, v, 0);
                } else {
                    portCompanionTap(what[0] == 'i' ? PORT_COMPANION_TAP_ITEM : PORT_COMPANION_TAP_PARTNER, v, (int)s->seed);
                }
            } else if (strcmp(s->name, "travel") == 0) {
                portFastTravelRequest(v);
            } else if (strcmp(s->name, "special") == 0) {
                /* special N: a trip to Special place N as its row on the Journal's map asks (-1: back) */
                if (v < 0) {
                    portSpecialLeave();
                } else {
                    portSpecialRequest(v);
                }
            }
            continue;
        }
        if (s->frames == -16 || s->frames == -17) {
            sSweepKind = s->frames == -16 ? (strcmp(s->name, "*tattle") == 0 ? 3 : 1) : 2;
            sSweepIndex = 0;
            sSweepOne = -1;
            if (s->name[0] && sSweepKind == 1) {
                /* talk NAME|INDEX */
                NpcWork* nw = npcGetWorkPtr();
                char* end;
                const long index = strtol(s->name, &end, 10);
                NpcEntry* npc = *end == '\0' ? (index >= 0 && index < nw->total ? &nw->entries[index] : NULL)
                                             : npcByTestName(s->name);
                if (npc == NULL || !(npc->flags & NPC_FLAG_USED) || npc->talkEvt == NULL) {
                    printf("[input] FAIL: talk %s: no such NPC with a talk on map '%s'\n", s->name,
                           gp != NULL ? gp->currentMapName : "");
                    fflush(stdout);
                    portTestExit(5);
                }
                sSweepOne = (s32)(npc - nw->entries);
                sSweepIndex = sSweepOne;
            }
            sSweepEvt = -1;
            sSweepDone = 0;
            sSweepMax = s->waitMax;
            sSweepNpc = NULL;
            snprintf(sSweepMap, sizeof(sSweepMap), "%s", gp != NULL ? gp->currentMapName : "");
            return; /* runs from the next frame */
        }
        if (s->frames == -18) {
            float nx = 0.5f, ny = 0.5f;
            sscanf(s->name, "%f %f", &nx, &ny);
            portMenuTap(nx, ny); /* as the touch overlay does with a list up */
            continue;
        }
        if (s->frames == -19) {
            float nx = 0.5f, ny = 0.5f;
            sscanf(s->name, "%f %f", &nx, &ny);
            portMenuHover(nx, ny); /* as the mouse moving there */
            continue;
        }
        if (s->frames == -71) {
            float nx = 0.5f, ny = 0.5f;
            sscanf(s->name, "%f %f", &nx, &ny);
            portMenuDrag(nx, ny); /* as the mouse moving there held, or a finger */
            continue;
        }
        if (s->frames == -20) {
            portMenuBack(); /* as a right click */
            continue;
        }
        if (s->frames == -72) {
            portMenuRightClick(); /* as a right click anywhere: in the field, the Start menu */
            continue;
        }
        if (s->frames == -22) {
            portRewindTest(s->waitMax); /* held from now; the next steps go on meanwhile (wait, shot) */
            continue;
        }
        if (s->frames == -21) {
            portMenuWheel(atoi(s->name)); /* as the wheel's notches, up > 0 */
            /* and over the settings page's list: the game's menus' wheel never reached the page (its rows
               never scrolled in any aspect, r64_fonts2) */
            portUiWheelQueue(atoi(s->name));
            continue;
        }
        if (s->frames == -74) {
            float dx = 0.0f, dy = 0.0f;
            sscanf(s->name, "%f %f", &dx, &dy);
            portViewMouse(dx, dy);
            printf("[input] mouse_look %.0f %.0f: %s\n", dx, dy,
                   portViewMouseLook() ? "the camera takes it" : "the camera doesn't take the mouse now");
            fflush(stdout);
            continue;
        }
        if (s->frames == -15 && strncmp(s->name, "hit:", 4) == 0) {
            /* mobj_hit NAME: map object NAME hit, as Mario's head from below or his hammer would (its kind's
               own main function's: a Heart Block's heal) */
            MapObjectEntry* mobj = mobjNameToPtrNoAssert(s->name + 4);
            if (mobj == NULL) {
                printf("[input] mobj_hit: no map object '%s'\n", s->name + 4);
            } else {
                mobj->flags |= MOBJ_FLAG_HIT;
                printf("[input] mobj_hit: %s\n", s->name + 4);
            }
            fflush(stdout);
            continue;
        }
        if (s->frames == -125) {
            mapPlayAnimationLv(s->name, s->waitMax, 0);
            printf("[input] map_anim: %s mode %d\n", s->name, s->waitMax);
            fflush(stdout);
            continue;
        }
        if (s->frames == -126) {
            MapObject* part = mapGetMapObj(s->name);
            if (part == NULL) {
                printf("[input] FAIL: map_part: no map part '%s'\n", s->name);
            } else {
                if (part->joints != NULL) {
                    /* (where it stands, for a row's walk_to: its box's middle in the world) */
                    Vec mid = {(part->joints->bboxMin.x + part->joints->bboxMax.x) * 0.5f,
                               (part->joints->bboxMin.y + part->joints->bboxMax.y) * 0.5f,
                               (part->joints->bboxMin.z + part->joints->bboxMax.z) * 0.5f};
                    PSMTXMultVec(part->modelWorldMtx, &mid, &mid);
                    printf("[input] map_part: %s at %.0f %.0f %.0f\n", s->name, mid.x, mid.y, mid.z);
                }
                if (s->waitMax == 2) {
                    /* the group's world box: every drawing joint under it (depth first; the group's own siblings
                     * are not walked) */
                    MapObject* stack[256];
                    int top = 0, any = 0, c;
                    Vec lo = {0, 0, 0}, hi = {0, 0, 0};
                    stack[top++] = part;
                    while (top > 0) {
                        MapObject* o = stack[--top];
                        if (o != part && o->next != NULL && top < 255) {
                            stack[top++] = o->next;
                        }
                        if (o->child != NULL && top < 255) {
                            stack[top++] = o->child;
                        }
                        if (o->joints == NULL || o->joints->partCount <= 0) {
                            continue;
                        }
                        for (c = 0; c < 8; c++) {
                            Vec p = {(c & 1) ? o->joints->bboxMax.x : o->joints->bboxMin.x,
                                     (c & 2) ? o->joints->bboxMax.y : o->joints->bboxMin.y,
                                     (c & 4) ? o->joints->bboxMax.z : o->joints->bboxMin.z};
                            PSMTXMultVec(o->modelWorldMtx, &p, &p);
                            if (!any) {
                                lo = hi = p;
                                any = 1;
                            }
                            lo.x = p.x < lo.x ? p.x : lo.x;
                            lo.y = p.y < lo.y ? p.y : lo.y;
                            lo.z = p.z < lo.z ? p.z : lo.z;
                            hi.x = p.x > hi.x ? p.x : hi.x;
                            hi.y = p.y > hi.y ? p.y : hi.y;
                            hi.z = p.z > hi.z ? p.z : hi.z;
                        }
                    }
                    if (any) {
                        /* (beside it, not in front: Mario would cover a poster) */
                        const f32 side = (hi.x - lo.x) * 0.5f + 30.0f;
                        Vec at = {(lo.x + hi.x) * 0.5f + (side < 120.0f ? side : 120.0f), lo.y + 10.0f,
                                  (lo.z + hi.z) * 0.5f};
                        marioGetPtr()->position = at;
                        printf("[input] map_part: %s box %.0f %.0f %.0f .. %.0f %.0f %.0f; Mario to %.0f %.0f %.0f\n",
                               s->name, lo.x, lo.y, lo.z, hi.x, hi.y, hi.z, at.x, at.y, at.z);
                    } else {
                        printf("[input] map_part: %s has no drawing parts\n", s->name);
                    }
                    fflush(stdout);
                    continue;
                }
                if (s->waitMax) {
                    mapGrpFlagOn(s->name, MAPOBJ_FLAG_HIDE);
                } else {
                    mapGrpFlagOff(s->name, MAPOBJ_FLAG_HIDE);
                }
                printf("[input] map_part: %s %s\n", s->name, s->waitMax ? "hidden" : "shown");
            }
            fflush(stdout);
            continue;
        }
        if (s->frames == -15) {
            MapObjectEntry* mobj = mobjNameToPtrNoAssert(s->name);
            if (mobj == NULL || mobj->event == 0) {
                printf("[input] mobj_event: no map object '%s' with an event\n", s->name);
            } else {
                mobjRunEvent(mobj, (EvtWord*)mobj->event);
            }
            fflush(stdout);
            continue;
        }
        if (s->frames == -14) {
            EventEntry* e = evtEntry(input_select_evt, 0, 0);
            e->lwData[0] = s->waitMax < 0 ? (EvtWord)sSelectList : (EvtWord)s->waitMax;
            continue;
        }
        if (s->frames == -24) {
            portSaveStateRequest(s->waitMax, s->stickX);
            continue;
        }
        if (s->frames == -87) { /* resume_continue */
            portResumeContinueTest();
            continue;
        }
        if (s->frames == -28) {
            char what[16] = "", b1[32] = "", b2[32] = "", b3[16] = "";
            int ok = 0;
            sscanf(s->name, "%15s %31s %31s %15s", what, b1, b2, b3);
            if (strcmp(what, "wear") == 0) {
                ok = portPracticeGiveBadgeWorn((int)strtol(b1, NULL, 0));
                /* (Mario's max HP and FP with it on: a code mod's HP Plus, code_knobs.h) */
                printf("[input] practice wear %s: max HP %d, max FP %d\n", b1, (int)pouchGetPtr()->maximumHP,
                       (int)pouchGetPtr()->maximumFP);
            } else if (strcmp(what, "partner") == 0) {
                const int p = atoi(b1);
                const int field = strcmp(b2, "hp") == 0      ? PORT_PARTY_HP
                                  : strcmp(b2, "maxhp") == 0 ? PORT_PARTY_MAX_HP
                                                             : PORT_PARTY_RANK;
                portPracticeSetParty(p, field, atoi(b3));
                ok = portPracticeParty(p, field) >= 0;
                printf("[input] practice partner %d %s: now %d\n", p, b2, portPracticeParty(p, field));
            } else if (strcmp(what, "member") == 0) {
                /* practice member M hp|rank V, join, wear, show: the Party section's PM64 and SPM tabs' calls
                   (member ids port/members.h); show reads the members' own records and the pouch's place (wear:
                   M put on its place, its HP and rank as the game's pouch holds them) */
                const int m = atoi(b1);
                const int engine = portMemberEngine(m);
                int hp = 0, maxHp = 0;
                if (strcmp(b2, "join") == 0) {
                    ok = portPracticeMemberJoin(m);
                } else if (strcmp(b2, "wear") == 0) {
                    portMemberWear(m);
                    ok = engine >= 1 && portMemberWorn(engine) == m;
                } else if (strcmp(b2, "show") == 0) {
                    ok = 1;
                } else {
                    const int field = strcmp(b2, "hp") == 0 ? PORT_PARTY_HP : PORT_PARTY_RANK;
                    portPracticeSetMember(m, field, atoi(b3));
                    ok = portPracticeMember(m, field) >= 0;
                }
                portMemberHp(m, &hp, &maxHp);
                printf("[input] practice member %d %s: joined %d, HP %d/%d, rank %d, worn %d", m, b2,
                       portMemberJoined(m), hp, maxHp, portMemberRank(m), engine >= 1 ? portMemberWorn(engine) == m : 0);
                if (engine >= 1 && engine <= 7 && pouchGetPtr() != NULL) {
                    const PouchPartyData* d = &pouchGetPtr()->partyData[engine];
                    printf("; place %d pouch HP %d/%d, rank %d", engine, d->currentHP, d->maximumHP, d->attackLevel);
                }
                printf("\n");
            } else if (strcmp(what, "partytab") == 0) {
                portPracticePartyTabAsk(strcmp(b1, "pm64") == 0 ? 1 : strcmp(b1, "spm") == 0 ? 2 : strcmp(b1, "luigi") == 0 ? 3 : 0);
                ok = 1;
            } else if (strcmp(what, "stat") == 0) {
                /* practice stat NAME VALUE: the Practice tab's Stats (practice_tools.h) */
                const int which = portPracticeStatByName(b1);
                if (which >= 0) {
                    portPracticeSetStat(which, atoi(b2));
                    ok = portPracticeCanEdit();
                    printf("[input] practice stat %s: now %d\n", b1, portPracticeStat(which));
                }
            } else if (strcmp(what, "show") == 0) {
                portPracticeShow();
                ok = 1;
            } else if (strcmp(what, "items") == 0) {
                portPracticeItemsCheck(); /* the Items and Badges lists' entries, as the page lists them */
                ok = 1;
            } else if (strcmp(what, "warp") == 0) {
                ok = portRoomWarpRequest(b1, b2[0] ? b2 : NULL);
            } else if (strcmp(what, "timer") == 0) {
                /* practice timer start|split|reset: Practice > Timer's Run buttons (practice.h); the timer's
                 * state after it in the log */
                ok = 1;
                if (strcmp(b1, "start") == 0) {
                    portTimerStart();
                } else if (strcmp(b1, "split") == 0) {
                    ok = portTimerState() == PORT_TIMER_RUNNING; /* (the page's Split: greyed otherwise) */
                    portTimerSplit();
                } else if (strcmp(b1, "reset") == 0) {
                    ok = portTimerState() != PORT_TIMER_IDLE; /* (Reset: greyed when idle) */
                    portTimerReset();
                } else {
                    ok = 0;
                }
                printf("[input] practice timer: state %d, split %d of %d\n", portTimerState(), portSplitNext(),
                       portSplitCount());
            }
#ifdef TTYD_BACKEND_AURORA
            else {
                /* the post-game page's buttons (postgame_extra.h): practice exhibition N | champion |
                 * nighttail | mover */
                const char* why = "";
                if (strcmp(what, "exhibition") == 0) {
                    ok = portExhibitionStart(atoi(b1), &why);
                } else if (strcmp(what, "champion") == 0) {
                    ok = portChampionStart(&why);
                } else if (strcmp(what, "nighttail") == 0) {
                    ok = portNighttailStart(&why);
                } else if (strcmp(what, "gallery") == 0) {
                    ok = portGalleryOpen(atoi(b1));
                    why = "not open";
                    if (ok) {
                        portGalleryOpenPage(atoi(b1));
                    }
                } else if (strcmp(what, "mover") == 0) {
                    ok = portPitMoverGo(&why);
                } else if (strcmp(what, "jump") == 0) {
                    /* practice jump POINT: the Practice tab's Jump to chapter (practice_jump.h; 0 the Prologue's
                     * end, 1-8 the chapters, 9 before the Shadow Queen, 10 postgame), asked in the game's
                     * window first as its button asks: the script answers it (A on Yes) */
                    ok = portPracticeJumpAsk(atoi(b1), &why);
                } else if (strcmp(what, "warpmap") == 0) {
                    /* practice warpmap: Warp to a room's Map, Open the warp map (warp_map.h): asked for, the
                     * Start menu opens on it once it can in the field */
                    why = portWarpMapRefusal() != NULL ? portWarpMapRefusal() : "";
                    ok = portWarpMapRefusal() == NULL;
                    if (ok) {
                        portWarpMapRequest();
                    }
                } else if (strcmp(what, "state") == 0) {
                    /* practice state save|load FOLDER NAME: the Practice tab's Practice states (practice_states.h),
                     * as its Save here and Load make them (the result: "[pstate] ..." lines) */
                    ok = strcmp(b1, "save") == 0 ? portPracticeStateSave(b2, b3, &why)
                                                 : portPracticeStateLoad(b2, b3, &why);
                } else if (strcmp(what, "noclip") == 0) {
                    /* practice noclip on|off: the developer tools' Noclip (dev_view.h) */
                    ok = portNoclipSet(strcmp(b1, "on") == 0);
                    why = portDevViewRefusal(1) != NULL ? portDevViewRefusal(1) : "";
                } else if (strcmp(what, "replay") == 0) {
                    /* practice replay list|pick N|play|race|stop|record here|title|delete [yes|no]: Practice >
                     * Replays' list and buttons (replay.h; "[replay] page ..." lines); play, race, stop and record
                     * start the game again */
                    ok = portReplayPageTest(b1, b2, &why);
                } else if (strcmp(what, "mods") == 0 || strcmp(what, "mod") == 0) {
                    /* practice mods | practice mod on|off|up|down ID: the Mods page's tick box and Move up/down
                     * (mods.h; "[mods] page ..." lines, mods.txt written); practice mod drop|pick|recognise PATH |
                     * settle | read DISCPATH | remove ID: installs (portModInstallTest) */
                    /* (the rest after b1 whole: a path or id longer than b2's 31 characters) */
                    char arg[160] = "";
                    const char* rest = strstr(s->name, b1);
                    size_t n;
                    snprintf(arg, sizeof(arg), "%s", rest != NULL && b1[0] ? rest + strlen(b1) : "");
                    n = 0;
                    while (arg[n] == 0x20 || arg[n] == 0x09) {
                        n++;
                    }
                    memmove(arg, arg + n, strlen(arg + n) + 1);
                    for (n = strlen(arg); n > 0 && (unsigned char)arg[n - 1] <= 0x20; n--) {
                        arg[n - 1] = 0; /* (the line's end, and the spaces before it) */
                    }
                    if (what[3] == 's') {
                        ok = portModManagerTest("list", "", &why);
                    } else if (strcmp(b1, "drop") == 0 || strcmp(b1, "pick") == 0 || strcmp(b1, "settle") == 0 ||
                               strcmp(b1, "read") == 0 || strcmp(b1, "remove") == 0 ||
                               strcmp(b1, "recognise") == 0) {
                        ok = portModInstallTest(b1, arg, &why);
                    } else {
                        ok = portModManagerTest(b1, arg, &why);
                    }
                } else if (strcmp(what, "trick") == 0 || strcmp(what, "tricks") == 0) {
                    /* practice tricks (the list) | practice trick N (Warp) | practice trick save NAME (Keep this
                     * spot) | practice trick reload (Read tricks.txt again): Practice > Trick practice (playmodes.h) */
                    if (what[5] == 's' || strcmp(b1, "reload") == 0) {
                        int i;
                        if (b1[0] == 'r') {
                            portTricksReload();
                        }
                        printf("[tricks] page: %d set-ups\n", portTrickCount());
                        for (i = 0; i < portTrickCount(); i++) {
                            printf("[tricks] page %d: %s%s\n", i, portTrickBuiltin(i) ? "" : "* ", portTrickName(i));
                        }
                        ok = 1;
                    } else if (strcmp(b1, "save") == 0) {
                        ok = portTrickSaveHere(b2, &why);
                    } else {
                        ok = portTrickWarp(atoi(b1), &why);
                    }
                }
                if (!ok) {
                    printf("[input] practice %s: %s\n", what, portPracticeRefusalEnglish(why));
                }
            }
#endif
            printf("[input] practice %s: %s\n", s->name, ok ? "done" : "refused");
            fflush(stdout);
            continue;
        }
        if (s->frames == -25) {
            /* where: the game's state now, for writing scripts */
            static const char* const kPartners[] = {"none",   "Goombella", "Koops",  "Bobbery",
                                                    "Yoshi",  "Flurrie",   "Vivian", "Ms. Mowz"};
            const MarioWork* m = marioGetPtr();
            const PartyEntry* party = partyGetPtr(marioGetPartyId());
            const s32 partner = party != NULL ? (s32)party->currentMemberId : 0;
            printf("[input] where: map '%s', Mario at %.0f %.0f %.0f, story %d, sequence %d, control %d, coins %d, "
                   "HP %d, partner %d (%s), motion %d, pose %s\n",
                   gp != NULL ? gp->currentMapName : "", m->position.x, m->position.y, m->position.z,
                   (int)swByteGet(0), (int)seqGetSeq(), (int)(marioChkKey() && marioChkCtrl()),
                   (int)pouchGetPtr()->coins, (int)pouchGetPtr()->currentHP, (int)partner,
                   partner >= 0 && partner < 8 ? kPartners[partner] : "other", (int)m->currMotionId,
                   m->animName != NULL ? m->animName : "-");
            /* the field's stop flags (mariost.c marioStSystemLevel): 0 when the field runs freely; left set,
               nothing in the field answers (no pause, doors or partner swap: #91) */
            printf("[input] where system level: 0x%x\n", (unsigned)marioStGetSystemLevel());
            /* the room's own states of Mario's a save can't carry (cardmgr.c's portCardSnapshotHeld):
               background 1 is the back strip walked in 2D (BERO_TYPE_FLAG_BG) */
            printf("[input] where mario: background %d, tube %d, flags 0x%x\n", (m->flags & MARIO_FLAG_BG_MODE) ? 1 : 0,
                   (m->flags & MARIO_FLAG_TUBE_MODE) ? 1 : 0, (unsigned)m->flags);
            /* the pose set drawn (marioAnimeId: 0 the front set, 1 the back-facing one, 2 the event set): a pose the
               set drawn has not is no pose (he stands) */
            printf("[input] where pose set: %d, display flags 0x%x\n", (int)marioAnimeId(), (unsigned)m->dispFlags);
            /* the menu layer (port/include/port/menu_buttons.h): on while a menu, or a message reading its
               buttons, is up; a lesson's message stopped for its script leaves it off */
            printf("[input] where menu layer: %d, pictures %d, keeps 0x%x\n", portMenuLayerOn(0),
                   portMenuLayerPictures(0), portMenuLayerKeep(0));
            if (party != NULL && partner > 0) {
                /* where the partner is and what it is doing (its motion, partyChgMot: Koops's shell out ...) */
                printf("[input] where partner: at %.0f %.0f %.0f, motion %d, use motion %d\n", party->position.x,
                       party->position.y, party->position.z, (int)party->motionId, (int)party->useMotionId);
            }
            {
                /* Brothers mode's Luigi (brothers.h) */
                const struct PartyEntry* luigi = portBrothersFieldLuigi();
                if (luigi != NULL) {
                    printf("[input] where Luigi: at %.0f %.0f %.0f, facing %.0f\n", luigi->position.x,
                           luigi->position.y, luigi->position.z, luigi->moveDir);
                }
            }
            /* his speed, air time and screen position (marioChkInScreen: off it, a fall loses its speed) */
            printf("[input] where move: speed %.2f (walk %.2f, dash %.2f), dir %.0f, air %d, vy %.2f, screen %d %d\n",
                   m->baseSpeed, m->baseWalkSpeed, m->baseDashSpeed, m->directionView, (int)m->airTimer,
                   m->jumpVelocityY, (int)m->screenX, (int)m->screenY);
            if (m->characterId == 2) {
                /* Bowser's stages: the HUD's score, coins and time left (kpa.rel keeps the time in GSW 1222),
                   with the game clock, to check the timer's rate against game time */
                printf("[input] where Bowser: score %u, coins %d, time %d, lives %d, game ms %lld\n",
                       (unsigned)pouchGetKpaScore(), (int)pouchGetKpaCoin(), (int)swByteGet(1222),
                       (int)swByteGet(1221), (long long)OSTicksToMilliseconds(gp->renderTime));
            }
            if (m->hitobjWall != NULL || m->hitobjStandOn != NULL) {
                /* what he stands on and the last wall he walked into (a route that stalls: which one) */
                printf("[input] where hits: on '%s', wall '%s'\n",
                       m->hitobjStandOn != NULL && m->hitobjStandOn->joint != NULL ? m->hitobjStandOn->joint->name : "-",
                       m->hitobjWall != NULL && m->hitobjWall->joint != NULL ? m->hitobjWall->joint->name : "-");
            }
            if (m->flags & MARIO_FLAG_PAPER_MODE) {
                /* Paper Mode: the wall he pushes on (a slit's: attr 0x2000) and mot_slit's state */
                HitEntry* push = m->hitobjPush;
                printf("[input] where paper: pushing '%s' (attr 0x%x), slit state 0x%x, facing %.0f, stick %.0f\n",
                       push != NULL && push->joint != NULL ? push->joint->name : "-",
                       push != NULL ? (unsigned)hitGetAttr(push) : 0u, (unsigned)m->slitState,
                       m->directionView, m->controlStickAngle);
            }
            if (s->stickX == 4 || s->stickX == 5) {
                /* where flag|gsw NAME|N ...: saved flags (GSWF) or bytes (GSW) */
                char names[sizeof(s->name)];
                char* tok;
                snprintf(names, sizeof(names), "%s", s->name);
                for (tok = strtok(names, " "); tok != NULL; tok = strtok(NULL, " ")) {
                    const PortNamedValue* table = s->stickX == 4 ? portGswfNames : portGswNames;
                    const int count = s->stickX == 4 ? portGswfNamesCount : portGswNamesCount;
                    char* end;
                    long id = strtol(tok, &end, 0);
                    const char* name = *end == '\0' ? NULL : tok;
                    int k;
                    for (k = 0; k < count; k++) {
                        if (name != NULL ? strcmp(table[k].name, name) == 0 : table[k].value == id) {
                            id = table[k].value;
                            name = table[k].name;
                            break;
                        }
                    }
                    if (name != NULL && k == count) {
                        printf("[input] where %s: no such name '%s'\n", s->stickX == 4 ? "flag" : "gsw", tok);
                        continue;
                    }
                    printf("[input] where %s %s (%ld) = %d\n", s->stickX == 4 ? "flag" : "gsw", name != NULL ? name : "-",
                           id, s->stickX == 4 ? (int)swGet((s32)id) : (int)swByteGet((s32)id));
                }
            } else if (s->stickX == 6) {
                int step = 0;
                float below = 3000.0f;
                sscanf(s->name, "%d %f", &step, &below);
                whereFloor(step, below);
            } else if (s->stickX == 2) {
                char only[64] = "";
                if (sscanf(s->name, "%63s", only) != 1) {
                    only[0] = '\0';
                }
                whereHits(only);
            } else if (s->stickX == 3) {
                whereMobjs();
            } else if (s->stickX == 7) {
                whereItems();
            } else if (s->stickX == 8) {
                whereWords();
            } else if (s->stickX == 9) {
                /* where have N ...: the pouch's count of each item, and its name's tag in the item table */
                char ids[sizeof(s->name)];
                char* tok;
                snprintf(ids, sizeof(ids), "%s", s->name);
                for (tok = strtok(ids, " "); tok != NULL; tok = strtok(NULL, " ")) {
                    const long id = strtol(tok, NULL, 0);
                    const char* tag = id > 0 && id < ITEM_TYPE_MAX ? itemDataTable[id].name : NULL;
                    printf("[input] where have %ld = %d (%s)\n", id, id > 0 ? (int)pouchCheckItem((u32)id) : 0,
                           tag != NULL ? tag : "-");
                }
            } else if (s->stickX == 12) {
                /* where punies [X Z [R [BAND]]]: only while mri.rel is linked (its report lives in it) */
                const char* rel = portRelCurrentName();
                float x = -50.0f, z = 60.0f, r = 50.0f, band = 20.0f;
                char line[200];
                if (strncmp(s->name, "list", 4) == 0) {
                    r = -1.0f; /* where punies list: each stray / trapped / trap-marked one on its own line */
                } else {
                    sscanf(s->name, "%f %f %f %f", &x, &z, &r, &band);
                }
                if (sPuniReport == NULL || rel == NULL || strcmp(rel, "mri") != 0) {
                    printf("[input] where punies: not in the Great Tree (REL '%s')\n", rel != NULL ? rel : "-");
                } else {
                    const int follow = sPuniReport(line, (int)sizeof(line), x, z, r, m->position.y, band);
                    printf("[input] where punies: %s; %d follow\n", line, follow);
                }
                fflush(stdout);
            } else if (s->stickX == 11) {
                /* where screen: the field on screen, or what hides it (port/screen_live.h: a black screen a run
                   can tell), with the Start menu and Mario's own draw */
                extern BOOL winCheck(void); /* win_main.c (its header beside windows.h: not here) */
                char what[96];
                portScreenLive(what, sizeof(what));
                printf("[input] where screen: %s (Start menu %s, Mario %s)\n", what, winCheck() ? "open" : "closed",
                       (m->dispFlags & MARIO_DISP_FLAG_HIDDEN) ? "hidden" : "shown");
            } else if (s->stickX == 13) {
                /* where sfx: the sound effects playing (a loop left on: the Spin Dash's after a pause) */
                char names[512];
                const int n = portSfxPlaying(names, (int)sizeof(names));
                printf("[input] where sfx: %d playing%s%s\n", n, n > 0 ? ": " : "", names);
            } else if (s->stickX == 15) {
                /* where bgm: the BGM channels heard (one room's music laid over the next's after a trip, 12-11) */
                char names[160];
                const int n = portMusicBgmHeard(names, (int)sizeof(names));
                printf("[input] where bgm: %d heard%s%s\n", n, n > 0 ? ": " : "", names);
            } else if (s->stickX == 14) {
                /* where effects: the effects alive (effdrv's entries in use) by type (one left on: a Pixl's
                   spark ring that repeats till deleted, 11-21) */
                const EffectWork* ew = portEffWork();
                char names[512];
                size_t at = 0;
                int i, n = 0;
                names[0] = '\0';
                for (i = 0; ew != NULL && i < ew->count; i++) {
                    const EffectEntry* e = &ew->entries[i];
                    if (e->flags & EFFECT_FLAG_IN_USE) {
                        n++;
                        if (at + 24 < sizeof(names)) {
                            at += (size_t)snprintf(names + at, sizeof(names) - at, "%s%s", at ? " " : "",
                                                   e->type != NULL ? e->type : "?");
                        }
                    }
                }
                printf("[input] where effects: %d alive%s%s\n", n, n > 0 ? ": " : "", names);
            } else if (s->stickX == 10) {
                /* where windows: the game's windows (windowdrv.c's slots) still in use */
                int i, open = 0;
                for (i = 0; i < PORT_WINDOW_SLOTS; i++) {
                    open += (windowGetPointer(i)->flags & WINDOW_FLAG_USED) != 0;
                }
                printf("[input] where windows: %d open\n", open);
                for (i = 0; i < PORT_WINDOW_SLOTS; i++) {
                    const WindowEntry* w = windowGetPointer(i);
                    if (w->flags & WINDOW_FLAG_USED) {
                        printf("[input] where window %d: type %d, state %d, alpha %d\n", i, (int)w->type,
                               (int)w->state[0] << 8 | w->state[1], (int)w->alpha);
                    }
                }
            } else if (s->stickX) {
                /* where npcs: each NPC of the map (its name as the game has it,
                 * Shift-JIS: full_run.py turns the log into UTF-8) */
                NpcWork* nw = npcGetWorkPtr();
                s32 i;
                for (i = 0; i < nw->total; i++) {
                    const NpcEntry* npc = &nw->entries[i];
                    if (npc->flags & NPC_FLAG_USED) {
                        /* (its talk reach, npcdrv.c's talk check: width; and its flags) */
                        printf("[input] where npc %d: '%s' at %.0f %.0f %.0f, width %.0f height %.0f, flags 0x%x\n",
                               (int)i, npc->description, npc->position.x, npc->position.y, npc->position.z,
                               npc->width, npc->height, (unsigned)npc->flags);
                    }
                }
            }
            fflush(stdout);
            continue;
        }
        if (s->frames == -2) {
            return;
        }
        sLeft = s->frames;
        if (s->seed != 0) {
            randomStart(s->seed);
        }
    }
    s = &sSteps[sCur];
    if (s->frames == -40) {
        /* a dev step: controller 1 is what the devices give (a controller, the keyboard, the touch controls) */
        sLeft = portFlowsStepDone() ? 0 : sLeft - 1;
        return;
    }
    if (s->seed != 0) {
        randomInput(&pad[0]);
        sLeft--;
        return;
    }
    pad[0].err = PAD_ERR_NONE;
    pad[0].button = s->buttons;
    pad[0].stickX = s->stickX;
    pad[0].stickY = s->stickY;
    pad[0].substickX = s->substickX;
    pad[0].substickY = s->substickY;
    pad[0].triggerLeft = s->trigL;
    pad[0].triggerRight = s->trigR;
    pad[0].analogA = (s->buttons & PAD_BUTTON_A) ? 255 : 0;
    pad[0].analogB = (s->buttons & PAD_BUTTON_B) ? 255 : 0;
    if (s->buttons || s->stickX || s->stickY || s->substickX || s->substickY || s->trigL || s->trigR) {
        sLastHeld = sCur; /* (a bare `through` carries these) */
    }
    sLeft--;
}

#ifdef TTYD_BACKEND_AURORA
static int sDeviceKeys;          /* KEYS@cue with kbd: the bound keys held now (devicePress, below) */
unsigned portMenuMouseTeamHeld(void); /* menu_mouse.cpp: the pad buttons a team attack's mouse buttons hold */
#endif
#ifdef PORT_TOUCH_OVERLAY
static int sDeviceTouch; /* KEYS@cue with touch: the touch controls' A or B held now (devicePress, below) */
int portTouchTestStickX(void); /* touch_overlay.cpp: the touch stick's x now (-127 .. 127) */
#endif

static void applyScript(PADStatus* pad) {
    applyScriptSteps(pad);
    throughApply(pad);
#ifdef TTYD_BACKEND_AURORA
    if (sKeyLeft > 0 || sDeviceKeys > 0) {
        /* key NAME, and a team attack's press by the keyboard (KEYS with kbd): a game key (Space, E, D...) is the
           game's too, over the step (the steps write controller 1 whole: a bound key's A or B was wiped, and the
           keyboard rows of team attacks scored every beat 0) */
        portBindingsApplyTestKeys(&pad[0]);
    }
    if (sState == 2) {
        pad[0].button |= (u16)portMenuMouseTeamHeld(); /* (the mouse's held A or B, wiped the same way) */
    }
#endif
#ifdef PORT_TOUCH_OVERLAY
    if (sDeviceTouch > 0) {
        /* (the touch controls' held A or B: their virtual status, wiped by the step the same way) */
        pad[0].button |= (u16)(portMenuVirtualHeld(portInputHomePort()) & (PAD_BUTTON_A | PAD_BUTTON_B));
        if (portTouchTestStickX() != 0) {
            pad[0].stickX = (s8)portTouchTestStickX(); /* (its stick too: "left+touch") */
        }
    }
#endif
}

/* $TTYD_P2_PRESS=KEYS@F[+N][,...] (tests of the second player,
 * second_player_pc.c): KEYS (a b x y z l r start, dup ddown the D-pad, and left right up down for the
 * main stick, joined with '+': about half way once clamped, all the way with "full", as "right+full", N% of the way with "tiltN") held on controller 2 for N frames
 * (default 2) from frame F of the script (counted from its first step, as its
 * waits are: past a $TTYD_MAP warp). $TTYD_P3_PRESS and $TTYD_P4_PRESS:
 * the same on controllers 3 and 4, which are there (plugged in) for the
 * whole script, so their companions come (docs/PLAYERS.md). A seat swap takes a scripted controller
 * to its new port (portInputSwapPorts): its presses land there; its log line keeps its own number.
 * KEYS@ac, @acstart, @zone in place of @F: timed to that player's action command, not a frame (below).
 * "mash" among the KEYS: pressed every other frame while held (a mash command's presses: "a+mash@acstart+90").
 * "mashN" (N 1-9): N frames down, N up (a human pace: mash3 is 10 a second; the timing rows, pm64ac_*).
 * "shown": the button a buttons-shown command wants next (Tidal Wave's row: "shown+mash4@acstart+300").
 * "left" with "kbd" or "touch" and no button: the stick's left by that device (the bound key, the touch stick).
 * $TTYD_P1_PRESS: the same on controller 1, this computer's own player's (online tests: a guest's own action
 * commands and guards, timed on its own screen; a shared battle's cues are this game's player's on port 0). */
static const char* const kPressEnv[PAD_MAX_CONTROLLERS] = {"TTYD_P1_PRESS", "TTYD_P2_PRESS", "TTYD_P3_PRESS",
                                                           "TTYD_P4_PRESS"};
static int sPressAt[PAD_MAX_CONTROLLERS] = {0, 1, 2, 3}; /* the port each scripted controller is in now */

/* a scripted controller ($TTYD_P2_PRESS...) is in that port now: its number (1-3), 0 none */
static int pressIn(int port) {
    int src;
    for (src = 1; src < PAD_MAX_CONTROLLERS; src++) {
        if (sPressAt[src] == port && (getenv(kPressEnv[src]) != NULL || sScriptPad[src].plugged)) {
            return src;
        }
    }
    return 0;
}

/* --- KEYS@TRIGGER: a press timed to an action command instead of a frame (tests, media captures) ---
 *
 *   KEYS@ac[~D][^R][+N]   at the ideal moment of the next timed press that controller's player makes (a duo
 *                         move's mark, a stomp's window, a guard's), D frames later (~-2: two early), held N;
 *                         ^R: never sooner than R frames after its cue showed (a person's reaction: the team
 *                         attacks' fair pace rows, ta2h_*)
 *   KEYS@acb[~D][+N]      the same, on a timed press that wants B (one player's duo move: the partner's half)
 *   KEYS@acbstart[~D][+N] the same, on a mash that wants B (one player's duo move: the partner's half)
 *   KEYS@acstart[~D][+N]  D frames after a gauge, stick or mash command of that player's starts
 *   KEYS@pm64[~D][+N]     D frames after a PM64 enemy's drawn body first touches Mario or his partner (D 0: read the
 *                         frame after the touch is drawn, a player's press on seeing it; the guards' rows)
 *   KEYS@zone[~D][+N]     as that command's gauge or marker reaches where it succeeds
 *   KEYS@A..B             held from trigger A until trigger B (Koops's Shell Toss: r@acstart..zone)
 *
 * Every occurrence fires again (each duo move, each turn's command). The commands report their state each
 * battle frame (portPressCue: duo_pc.c, ac_cue_pc.c), only while one of these waits for it. */
#define PRESS_ENTRIES 16
#define PRESS_UNTIL_MAX 600
/* the timed kinds: "@ac", and "@acb" for the B button's own (one player's duo: the partner's half) */
#define CUE_TIMED(k) ((k) == PORT_PRESS_CUE_AC || (k) == PORT_PRESS_CUE_AC_B)
static int sPadReads;
static int sCueAt[PAD_MAX_CONTROLLERS][PORT_PRESS_CUE_KINDS];    /* the read it was reported after, +1 (0 never) */
static int sCueIdeal[PAD_MAX_CONTROLLERS][PORT_PRESS_CUE_KINDS]; /* toIdeal as reported */
static int sCueSerial[PAD_MAX_CONTROLLERS][PORT_PRESS_CUE_KINDS];
static int sCueBegan[PAD_MAX_CONTROLLERS][PORT_PRESS_CUE_KINDS]; /* the read its occurrence began after */
static int sFired[PAD_MAX_CONTROLLERS][PRESS_ENTRIES];           /* the occurrence an entry fired on (serial) */
static int sHeld[PAD_MAX_CONTROLLERS][PRESS_ENTRIES];            /* frames left (-1: until its second trigger) */
static int sHeldFrom[PAD_MAX_CONTROLLERS][PRESS_ENTRIES];        /* the read it fired on */

int portPressCueWanted(void) {
    static int sWanted = -1;
    if (sWanted < 0) {
        int src;
        sWanted = 0;
        for (src = 0; src < PAD_MAX_CONTROLLERS; src++) {
            const char* v = getenv(kPressEnv[src]);
            if (v != NULL && (strstr(v, "@ac") != NULL || strstr(v, "@zone") != NULL || strstr(v, "@pm64") != NULL)) {
                sWanted = 1;
            }
        }
    }
    return sWanted;
}

void portPressCue(int port, int kind, int toIdeal) {
    int same;
    if (port < 0 || port >= PAD_MAX_CONTROLLERS || kind < 0 || kind >= PORT_PRESS_CUE_KINDS) {
        return;
    }
    /* reported after the last read already (another unit's, the same frame), or after the one before: the same
       occurrence, unless a timed press's count went back up (the next one) */
    same = sCueAt[port][kind] == sPadReads + 1 || sCueAt[port][kind] == sPadReads;
    if (!same || (CUE_TIMED(kind) && toIdeal > sCueIdeal[port][kind] + 1)) {
        sCueSerial[port][kind]++;
        sCueBegan[port][kind] = sPadReads;
    } else if (sCueAt[port][kind] == sPadReads + 1 && toIdeal > sCueIdeal[port][kind]) {
        return; /* (two in one frame: the nearer press counts) */
    }
    sCueAt[port][kind] = sPadReads + 1;
    sCueIdeal[port][kind] = toIdeal;
}

/* the trigger's name at s: its kind, *n moved past it; -1 none */
static int pressTrigger(const char* s, int* n) {
    if (strncmp(s, "acbstart", 8) == 0) {
        *n += 8;
        return PORT_PRESS_CUE_START_B;
    }
    if (strncmp(s, "acstart", 7) == 0) {
        *n += 7;
        return PORT_PRESS_CUE_START;
    }
    if (strncmp(s, "acb", 3) == 0) {
        *n += 3;
        return PORT_PRESS_CUE_AC_B;
    }
    if (strncmp(s, "ac", 2) == 0) {
        *n += 2;
        return PORT_PRESS_CUE_AC;
    }
    if (strncmp(s, "zone", 4) == 0) {
        *n += 4;
        return PORT_PRESS_CUE_ZONE;
    }
    if (strncmp(s, "pm64", 4) == 0) {
        *n += 4;
        return PORT_PRESS_CUE_CONTACT;
    }
    return -1;
}

/* this read (after its increment): the cue reported after the last one */
static int cueLive(int to, int kind) {
    return sCueAt[to][kind] == sPadReads;
}

/* An entry with a trigger, for the scripted controller src in port to: its keys held this read */
static int pressOnCue(int src, int to, int entry, int trig, int until, int off, int react, unsigned len,
                      const char* keys) {
    int* held = &sHeld[src][entry];
    if (*held > 0) {
        --*held;
        return 1;
    }
    if (*held < 0) {
        /* until the second trigger, the command's end (its first one gone) or the cap */
        if ((cueLive(to, until) && sCueBegan[to][until] >= sHeldFrom[src][entry]) ||
            (!CUE_TIMED(trig) && !cueLive(to, trig)) || sPadReads - sHeldFrom[src][entry] > PRESS_UNTIL_MAX) {
            printf("[input] frame %u: controller %d lets go of %s\n", (unsigned)sFrame, src + 1, keys);
            fflush(stdout);
            *held = 0;
            return 0;
        }
        return 1;
    }
    if (!cueLive(to, trig) || sFired[src][entry] == sCueSerial[to][trig]) {
        return 0;
    }
    if (CUE_TIMED(trig) ? sCueIdeal[to][trig] - 1 > -off : sPadReads - 1 - sCueBegan[to][trig] < off) {
        return 0; /* not yet */
    }
    if (CUE_TIMED(trig) && react > 0 && (int)(sPadReads - 1 - sCueBegan[to][trig]) < react) {
        return 0; /* (^R: the cue not seen long enough yet) */
    }
    sFired[src][entry] = sCueSerial[to][trig];
    sHeldFrom[src][entry] = sPadReads;
    *held = until >= 0 ? -1 : (int)len - 1;
    printf("[input] frame %u: controller %d %s on its %s (frames to the ideal press %d)%s\n", (unsigned)sFrame,
           src + 1, keys, CUE_TIMED(trig) ? "action command" : (trig == PORT_PRESS_CUE_START || trig == PORT_PRESS_CUE_START_B) ? "command's start" : trig == PORT_PRESS_CUE_CONTACT ? "PM64 contact" : "command's zone",
           CUE_TIMED(trig) ? sCueIdeal[to][trig] - 1 : 0, until >= 0 ? ", held" : "");
    if (CUE_TIMED(trig) && react > 0) {
        printf("[input] frame %u: controller %d pressed %d frames after its cue showed\n", (unsigned)sFrame, src + 1,
               (int)(sPadReads - 1 - sCueBegan[to][trig]));
        fflush(stdout);
    }
    fflush(stdout);
    return 1;
}

/* KEYS@cue with kbd, touch or mouse (above): the press made by that device, down or up */
#ifdef TTYD_BACKEND_AURORA
int portTeamTestDevice(int device, unsigned buttons, int down); /* menu_mouse.cpp: the keyboard and the mouse */
#endif
#ifdef PORT_TOUCH_OVERLAY
int portTouchTestControl(const char* name, int down); /* touch_overlay.cpp */
#endif
static int sDeviceDown[PAD_MAX_CONTROLLERS][PRESS_ENTRIES];

/* (a device's stick left, when the KEYS name no button: "left+kbd", the key on the stick's left; "left+touch", the
   touch stick pushed left. The PM64 push-left meters' input parity rows: Bow's Smack) */
#define DEVICE_STICK_LEFT 0x10000u
static void devicePress(int device, unsigned bits, int down) {
    const char* how = "no such device in this build";
#ifdef PORT_TOUCH_OVERLAY
    if (device == 2) {
        /* (the control names are lower case: "B" and "A" matched none, every touch row scored nothing) */
        const int sent = portTouchTestControl((bits & DEVICE_STICK_LEFT) ? "stick-left" : (bits & PAD_BUTTON_B) ? "b" : "a", down);
        how = sent ? "the touch control" : "no touch control";
        if (sent) {
            sDeviceTouch += down ? 1 : sDeviceTouch > 0 ? -1 : 0; /* (applyScript lays its A or B over the step) */
        }
    }
#endif
#ifdef TTYD_BACKEND_AURORA
    if (device == 1 || device == 3) {
        const int sent = portTeamTestDevice(device, bits, down);
        how = sent ? (device == 1 ? "the bound key" : "a click") : "not taken";
        if (device == 1 && sent) {
            sDeviceKeys += down ? 1 : sDeviceKeys > 0 ? -1 : 0; /* (applyScript lays the held keys over the step) */
        }
    }
#endif
    printf("[input] %s %s %s: %s\n", device == 1 ? "keyboard" : device == 2 ? "touch" : "mouse",
           (bits & DEVICE_STICK_LEFT) ? "stick left" : (bits & PAD_BUTTON_B) ? "B" : "A", down ? "down" : "up", how);
    fflush(stdout);
}

static void applyPress(PADStatus* pad, int port) {
    static const char* sList[PAD_MAX_CONTROLLERS];
    static int sRead[PAD_MAX_CONTROLLERS];
    static u32 sClocks[PAD_MAX_CONTROLLERS];
    const int to = sPressAt[port];
    const char* p;
    u32 sClock;
    int entry;
    if (port == 1) {
        sPadReads++; /* (once a read: the cues reported since are this read's) */
    }
    if (!sRead[port]) {
        sRead[port] = 1;
        sList[port] = getenv(kPressEnv[port]);
    }
    if (sState == 2 && sScriptPad[port].plugged && !sScriptPad[port].pulled) {
        /* the script's own presses on this controller (pad N KEYS) */
        if (pad[to].err != PAD_ERR_NONE) {
            memset(&pad[to], 0, sizeof(pad[to])); /* a controller there, nothing pressed */
        }
        if (sScriptPad[port].left > 0) {
            sScriptPad[port].left--;
            pad[to].button |= sScriptPad[port].buttons;
            pad[to].stickX = sScriptPad[port].stickX;
            pad[to].stickY = sScriptPad[port].stickY;
            pad[to].substickX = sScriptPad[port].substickX;
            pad[to].substickY = sScriptPad[port].substickY;
            pad[to].triggerLeft = sScriptPad[port].trigL;
            pad[to].triggerRight = sScriptPad[port].trigR;
        }
    }
    if (sList[port] == NULL || sState != 2) {
        return;
    }
    sClock = ++sClocks[port];
    if ((port >= 2 || to >= 2) && pad[to].err != PAD_ERR_NONE) {
        memset(&pad[to], 0, sizeof(pad[to])); /* a controller there, nothing pressed */
    }
    for (p = sList[port], entry = 0; p != NULL && *p != '\0'; entry++) {
        char keys[64], key[16];
        unsigned at = 0, len = 2;
        u16 bits = 0;
        int sx = 0, sy = 0, n = 0, trig = -1, until = -1, off = 0, react = 0, full = 0, mash = 0, device = 0, shown = 0;
        const char* k;
        if (sscanf(p, "%63[^@]@%n", keys, &n) != 1 || n == 0) {
            break;
        }
        if (p[n] >= '0' && p[n] <= '9') {
            char* end;
            at = (unsigned)strtoul(p + n, &end, 10);
            n = (int)(end - p);
        } else if ((trig = pressTrigger(p + n, &n)) < 0) {
            break;
        } else {
            if (p[n] == '~') {
                char* end;
                off = (int)strtol(p + n + 1, &end, 10);
                n = (int)(end - p);
            }
            if (p[n] == '^') {
                char* end;
                react = (int)strtol(p + n + 1, &end, 10);
                n = (int)(end - p);
            }
            if (p[n] == '.' && p[n + 1] == '.') {
                int m = n + 2;
                if ((until = pressTrigger(p + m, &m)) < 0) {
                    break;
                }
                n = m;
            }
        }
        if (p[n] == '+') {
            len = (unsigned)atoi(p + n + 1);
        }
        for (k = keys; *k != '\0';) {
            int kn = 0;
            if (sscanf(k, "%15[^+]%n", key, &kn) != 1) {
                break;
            }
            bits |= !strcmp(key, "a") ? PAD_BUTTON_A : !strcmp(key, "b") ? PAD_BUTTON_B : !strcmp(key, "x") ? PAD_BUTTON_X
                    : !strcmp(key, "y") ? PAD_BUTTON_Y : !strcmp(key, "z") ? PAD_TRIGGER_Z : !strcmp(key, "l") ? PAD_TRIGGER_L
                    : !strcmp(key, "r") ? PAD_TRIGGER_R : !strcmp(key, "dup") ? PAD_BUTTON_UP
                    : !strcmp(key, "ddown") ? PAD_BUTTON_DOWN : !strcmp(key, "start") ? PAD_BUTTON_START : 0;
            sx += !strcmp(key, "right") ? 70 : !strcmp(key, "left") ? -70 : 0;
            sy += !strcmp(key, "up") ? 70 : !strcmp(key, "down") ? -70 : 0;
            mash = !strcmp(key, "mash") ? 1 : !strncmp(key, "mash", 4) && key[4] >= 0x31 && key[4] <= 0x39 ? atoi(key + 4) : mash; /* (mashN: N frames down, N up) */
            device = !strcmp(key, "kbd") ? 1 : !strcmp(key, "touch") ? 2 : !strcmp(key, "mouse") ? 3 : device;
            shown = shown || !strcmp(key, "shown"); /* (the button a buttons-shown command wants next) */
            if (!strcmp(key, "full")) {
                full = 100;
            } else if (!strncmp(key, "tilt", 4)) {
                full = atoi(key + 4);
            }
            k += kn;
            k += *k == '+';
        }
        if (full > 0) {
            /* "full": the stick pushed all the way (127, as a controller's full tilt reads; 70 is about half once
               PADClamp takes its dead zone off); "tiltN": N% of that, a stick whose full tilt reads short (a
               handheld's built-in one) */
            const int v = 127 * (full > 100 ? 100 : full) / 100;
            sx = sx > 0 ? v : sx < 0 ? -v : 0;
            sy = sy > 0 ? v : sy < 0 ? -v : 0;
        }
        if (trig >= 0 && device != 0) {
            /* KEYS with kbd, touch or mouse: the same cue's press made by that device instead of the pad (the
               keyboard's key bound to the button, the touch controls' button, a mouse click), down as the cue
               fires and up as it ends, through the device's own path (team attacks' input parity tests) */
            const int on = entry < PRESS_ENTRIES && pressOnCue(port, to, entry, trig, until, off, react, len, keys) &&
                           !(mash == 1 ? (sPadReads & 1) : mash > 1 && !((sPadReads / (unsigned)mash) & 1));
            if (entry < PRESS_ENTRIES && on != sDeviceDown[port][entry]) {
                sDeviceDown[port][entry] = on;
                devicePress(device, bits != 0 ? bits : sx < 0 ? DEVICE_STICK_LEFT : 0u, on);
            }
        } else if (trig >= 0 && until == PORT_PRESS_CUE_ZONE && (sx != 0 || sy != 0) && entry < PRESS_ENTRIES) {
            /* a held stick to the zone (TTYD_HANDS' left+full@acstart..zone): a command that wants buttons
               instead has those (portPressCueButtons: Bobbery's Bomb holds A, Yoshi's Gulp R, Kiss Thief taps A
               at its zone), the stick left alone; they check for their buttons and nothing else, so the held
               stick failed every one of them (the Glitz Pit's Iron Clefts, whom only Gulp hurts: 45_majors) */
            const int was = sHeld[port][entry] < 0;
            const int on = pressOnCue(port, to, entry, trig, until, off, react, len, keys);
            unsigned hold = 0, tap = 0;
            int aimX = 0, aimY = 0;
            if (portPressCueStick(&aimX, &aimY)) {
                /* (a command steered to a point (Body Slam's cursor): the stick that takes it there, every frame
                   it runs, its zone or not: the cursor drifts off again) */
                if (!was && on) {
                    printf("[input] frame %u: controller %d aims the command's cursor (in place of %s)\n", (unsigned)sFrame,
                           port + 1, keys);
                    fflush(stdout);
                }
                pad[to].err = PAD_ERR_NONE;
                pad[to].stickX = (s8)aimX;
                pad[to].stickY = (s8)aimY;
            } else if ((hold = portPressCueMash()) != 0) {
                /* (a command filled by presses (Gale Force's A), as long as it runs: held, let go one pad read in 24.
                   Its lift grows over the first 20 frames of a hold and is gone by 80, so a press every other read
                   kept the gauge low and no Bristle was blown away) */
                if (!was && on) {
                    printf("[input] frame %u: controller %d mashes 0x%x, the command's own (in place of %s)\n",
                           (unsigned)sFrame, port + 1, hold, keys);
                    fflush(stdout);
                }
                pad[to].err = PAD_ERR_NONE;
                pad[to].button |= (sPadReads % 24u) == 0 ? 0 : (u16)hold;
                hold = 0;
            } else if ((on || was) && portPressCueButtons(&hold, &tap)) {
                const unsigned want = on ? hold : (tap != 0 && cueLive(to, until) ? tap : 0);
                if (want != 0) {
                    pad[to].err = PAD_ERR_NONE;
                    pad[to].button |= (u16)want;
                    if (!on || !was) {
                        printf("[input] frame %u: controller %d %s 0x%x, the command's own (in place of %s)\n",
                               (unsigned)sFrame, port + 1, on ? "holds" : "taps", want, keys);
                        fflush(stdout);
                    }
                }
            } else if (on) {
                pad[to].err = PAD_ERR_NONE;
                pad[to].button |= mash && !((sPadReads / (unsigned)mash) & 1) ? 0 : bits;
                pad[to].stickX = mash && !((sPadReads / (unsigned)mash) & 1) ? 0 : (s8)sx; /* (mash: the stick let go between too) */
                pad[to].stickY = mash && !((sPadReads / (unsigned)mash) & 1) ? 0 : (s8)sy;
            }
        } else if (trig >= 0) {
            if (shown && entry < PRESS_ENTRIES) {
                /* ("shown+mash4@acstart+300": Tidal Wave's buttons, 8 frames apart): the button wanted, taken while
                   let go, so a press held on never turns into the next button's */
                static u16 sShown[PAD_MAX_CONTROLLERS][PRESS_ENTRIES];
                if (!mash || !((sPadReads / (unsigned)mash) & 1)) {
                    sShown[port][entry] = (u16)portPressCueShown();
                }
                bits = sShown[port][entry];
            }
            if (entry < PRESS_ENTRIES && pressOnCue(port, to, entry, trig, until, off, react, len, keys)) {
                pad[to].err = PAD_ERR_NONE;
                pad[to].button |= mash && !((sPadReads / (unsigned)mash) & 1) ? 0 : bits; /* (mash: every other frame) */
                /* (a mashed stick, "left+full+mash": tilted and let go every other frame, the PM64 push-left
                   meters' and Shell Slam's input; it was held through, and nothing filled) */
                pad[to].stickX = mash && !((sPadReads / (unsigned)mash) & 1) ? 0 : (s8)sx;
                pad[to].stickY = mash && !((sPadReads / (unsigned)mash) & 1) ? 0 : (s8)sy;
            }
        } else if (sClock >= at && sClock < at + len) {
            pad[to].err = PAD_ERR_NONE;
            pad[to].button |= mash && !(sClock & 1) ? 0 : bits;
            pad[to].stickX = (s8)sx;
            pad[to].stickY = (s8)sy;
            if (sClock == at) {
                printf("[input] frame %u: controller %d %s for %u\n", (unsigned)sFrame, port + 1, keys, len);
                fflush(stdout);
            }
        }
        p = strchr(p, ',');
        p = p != NULL ? p + 1 : NULL;
    }
}

/* $TTYD_PAD_UNPLUG=C@F[+N][,...] (tests of a controller disconnecting, second_player_pc.c): controller C
 * (1-4) pulled out from frame F of the script (counted as $TTYD_P2_PRESS's) for N frames, none: for good
 * (controller 1: until the hold's Start, $TTYD_PAD_LOST_START). Its port reads no controller. */
static u32 sUnplugClock;
static int sReplugged[PAD_MAX_CONTROLLERS];

int portInputUnplugged(int port) {
    static const char* sList;
    static int sRead;
    const char* p;
    if (!sRead) {
        sRead = 1;
        sList = getenv("TTYD_PAD_UNPLUG");
    }
    if (port >= 1 && port < PAD_MAX_CONTROLLERS && sScriptPad[port].pulled) {
        return 1; /* the script's "unplug N" */
    }
    if (sList == NULL || port < 0 || port >= PAD_MAX_CONTROLLERS || sReplugged[port]) {
        return 0;
    }
    for (p = sList; p != NULL && *p != '\0';) {
        unsigned c = 0, at = 0, len = 0;
        int n = 0;
        if (sscanf(p, "%u@%u%n", &c, &at, &n) != 2) {
            break;
        }
        if (p[n] == '+') {
            len = (unsigned)atoi(p + n + 1);
        }
        if ((int)c == port + 1 && sUnplugClock >= at && (len == 0 || sUnplugClock < at + len)) {
            return 1;
        }
        p = strchr(p, ',');
        p = p != NULL ? p + 1 : NULL;
    }
    return 0;
}

/* the hold's Start came (second_player_pc.c): that controller is back for good */
void portInputReplug(int port) {
    if (port >= 0 && port < PAD_MAX_CONTROLLERS) {
        sReplugged[port] = 1;
    }
}

/* --- what is in each controller port (port/include/port/platform.h): a seat swap moves all of it --- */

static int sHome; /* the port with this computer's keyboard and touch controls (0 until a swap) */
static unsigned sSwaps;

int portInputHomePort(void) {
    return sHome;
}

unsigned portInputFrameNow(void) {
    return sFrame;
}

unsigned portInputSwaps(void) {
    return sSwaps;
}

int portInputVirtualAt(int port) {
    if (port < 0 || port >= PAD_MAX_CONTROLLERS) {
        return 0;
    }
#ifdef TTYD_BACKEND_AURORA
    if (port == sHome) {
        return 1; /* (the keyboard, the touch screen) */
    }
#endif
    return pressIn(port) != 0;
}

int portInputHasAny(int port) {
    if (port < 0 || port >= PAD_MAX_CONTROLLERS) {
        return 0;
    }
#ifdef TTYD_BACKEND_AURORA
    if (PADGetIndexForPort((u32)port) >= 0) {
        return 1;
    }
#endif
    return portInputVirtualAt(port);
}

#ifdef TTYD_BACKEND_AURORA
/* the keyboard's state in a port: on, its keys and its stick's keys */
typedef struct {
    int on;
    PADKeyButtonBinding keys[PAD_BUTTON_COUNT];
    PADKeyAxisBinding axes[PAD_AXIS_COUNT];
} KeyState;

static void keysGet(u32 port, KeyState* k) {
    u32 n = 0;
    const PADKeyButtonBinding* keys = PADGetKeyButtonBindings(port, &n);
    const PADKeyAxisBinding* axes;
    memset(k, 0, sizeof(*k));
    k->on = keys != NULL;
    if (keys != NULL) {
        memcpy(k->keys, keys, sizeof(k->keys[0]) * (n < PAD_BUTTON_COUNT ? n : PAD_BUTTON_COUNT));
    }
    n = 0;
    axes = PADGetKeyAxisBindings(port, &n);
    if (axes != NULL) {
        memcpy(k->axes, axes, sizeof(k->axes[0]) * (n < PAD_AXIS_COUNT ? n : PAD_AXIS_COUNT));
    }
}

static void keysSet(u32 port, KeyState* k) {
    if (!k->on) {
        PADClearKeyBindings(port);
        return;
    }
    PADSetKeyboardActive(port, TRUE);
    PADSetKeyButtonBindings(port, k->keys);
    PADSetKeyAxisBindings(port, k->axes);
}

/* the keyboard from port a to port b (whatever was on b to a) */
static void keysSwap(int a, int b) {
    KeyState ka, kb;
    keysGet((u32)a, &ka);
    keysGet((u32)b, &kb);
    if (!ka.on && !kb.on) {
        return;
    }
    keysSet((u32)a, &kb);
    keysSet((u32)b, &ka);
}
#endif

/* everything in ports a and b trades places; homeToo 0: the keyboard and touch controls only from a to b */
static void swapPorts(int a, int b, int homeToo) {
    int src;
    if (a < 0 || b < 0 || a >= PAD_MAX_CONTROLLERS || b >= PAD_MAX_CONTROLLERS || a == b) {
        return;
    }
#ifdef TTYD_BACKEND_AURORA
    {
        /* the controllers (their device index) */
        const s32 ia = PADGetIndexForPort((u32)a);
        const s32 ib = PADGetIndexForPort((u32)b);
        PADClearPort((u32)a);
        PADClearPort((u32)b);
        if (ia >= 0) {
            PADSetPortForIndex((u32)ia, (u32)b);
        }
        if (ib >= 0) {
            PADSetPortForIndex((u32)ib, (u32)a);
        }
    }
    /* the keyboard and the touch controls: this computer's own, where its player sits */
    if (sHome == a || (homeToo && sHome == b)) {
        const int to = sHome == a ? b : a;
        keysSwap(sHome, to);
#ifdef PORT_TOUCH_OVERLAY
        portTouchSetPort(to);
#endif
        sHome = to;
    }
    PADSerializeMappings();
#endif
    for (src = 1; src < PAD_MAX_CONTROLLERS; src++) {
        /* the scripted test controllers */
        if (sPressAt[src] == a) {
            sPressAt[src] = b;
        } else if (sPressAt[src] == b) {
            sPressAt[src] = a;
        }
    }
    sSwaps++;
}

void portInputSwapPorts(int a, int b) {
    swapPorts(a, b, 1);
}

void portInputTakePort(int from, int to) {
    swapPorts(from, to, 0);
}

/* a controller's hold (second_player_pc.c's: player 1's controller gone): the scripted controllers' presses,
   as each frame's (portInputApply's are the game's frames, held then) */
void portInputApplyPresses(PADStatus* pad) {
    applyPress(pad, 1);
    applyPress(pad, 2);
    applyPress(pad, 3);
}

static void applyUnplug(PADStatus* pad) {
    int port;
    if (sState == 2) {
        sUnplugClock++;
        for (port = 1; port < PAD_MAX_CONTROLLERS; port++) {
            if (sScriptPad[port].pulled > 0 && --sScriptPad[port].pulled == 0) {
                printf("[input] frame %u: controller %d plugged back in\n", (unsigned)sFrame, port + 1);
                fflush(stdout);
            }
        }
    }
    for (port = 0; port < PAD_MAX_CONTROLLERS; port++) {
        if (portInputUnplugged(port)) {
            memset(&pad[port], 0, sizeof(pad[port]));
            pad[port].err = PAD_ERR_NO_CONTROLLER;
        }
    }
}

/* $TTYD_AC_CUE_PRESS=1 (tests of the Action Command cue): A pressed for two
 * frames each time the cue comes on (port/src/common/ac_cue_pc.c) */
void portInputApply(PADStatus* pad) {
    static int sPrevCue, sHold;
    static int sCuePress = -1;
    static int sHapticsPress;
    static int sShadow = -1;
    applyScript(pad);
    if (sState == 2 && portStoryTestHands() && seqGetSeq() == SEQ_BATTLE) {
        /* $TTYD_HANDS: a battle is the hands' (story_test_aurora.c) and the timed presses' ($TTYD_P1_PRESS, below):
           the script's own presses meanwhile (press_until_control's A every 30 frames) would pick in the menus and
           spoil a jump's timing (a press before the window fails it) */
        const s8 err = pad[0].err;
        memset(&pad[0], 0, sizeof(pad[0]));
        pad[0].err = err;
    }
    portFlowsFrame(); /* (a dev step's press let go, its "until", the motion watch: flows_pc.c) */
    if (sShadow < 0) {
        sShadow = getenv("TTYD_INPUT_SHADOW") != NULL;
    }
    if (sShadow) {
        /* $TTYD_INPUT_SHADOW (online tests): the script's steps run, its controller stays still. Online
         * co-op's other games run the host's script this way: its game-changing steps (save, give,
         * story, battle, ...) and the waits they hang on happen in every game of the session at the
         * same frame, as the game's own would, and only the host's presses are played */
        const s8 err = pad[0].err;
        memset(&pad[0], 0, sizeof(pad[0]));
        pad[0].err = err;
    }
    applyPress(pad, 1);
    applyPress(pad, 2);
    applyPress(pad, 3);
    applyPress(pad, 0); /* ($TTYD_P1_PRESS: after controller 2's, which counts the read its cues are of) */
    applyUnplug(pad); /* (after: a pulled controller presses nothing) */
    portMenuApplyPad(pad); /* the mouse's B and wheel in menus */
#ifdef TTYD_BACKEND_AURORA
    if (portBindingsAskedFromSecondScreen()) { /* a key or button being chosen there: not the game's */
        int port;
        for (port = 0; port < PAD_CHANMAX; port++) {
            pad[port].button = 0;
            pad[port].stickX = pad[port].stickY = pad[port].substickX = pad[port].substickY = 0;
            pad[port].triggerLeft = pad[port].triggerRight = 0;
        }
    }
#endif
    portCompanionApplyPad(pad); /* a tap on the second screen (companion_pc.c) */
#ifdef TTYD_BACKEND_AURORA
    if (sKeyFresh) {
        sKeyFresh = 0; /* (down this frame: the game reads it before any frame is counted) */
    } else if (sKeyLeft > 0 && --sKeyLeft == 0) {
        portStoryTestKey(sKeyName, 0); /* key NAME FRAMES: let go */
    }
#endif
    if (sCoopWherePending) {
        /* where coop: once this frame's controllers are all read (PADRead's fresh ones say "no controller" for
           a test's scripted ports until their presses are applied above) */
        sCoopWherePending = 0;
        portCoopWhere(1);
    } else if (sWaitFrames >= 0 && sCur >= 0 && sCur < sCount && sSteps[sCur].frames == -35) {
        sCoopSettledSeen = portCoopWhere(0) ? sCoopSettledSeen + 1 : 0; /* (where coop MAX waiting: settled yet?) */
        if (sCoopSettledSeen <= 1) {
            sCoopSettledMs = ssNetMs();
        }
    }
    if (sCuePress < 0) {
        const char* h = getenv("TTYD_HAPTICS_PRESS");
        sCuePress = getenv("TTYD_AC_CUE_PRESS") != NULL;
        sHapticsPress = h == NULL ? -1000 : strcmp(h, "last") == 0 ? 1000 : atoi(h);
    }
    if (sHapticsPress > -1000) {
        /* $TTYD_HAPTICS_PRESS=K (tests of controller haptics, ac_cue_pc.c):
         * A pressed for one frame, K frames into the window the haptic cue
         * announces (0 its first frame, "last" its last; -1 the frame before
         * it). The last update counted toJudge frames from its frame to the
         * judgement; this frame's press is judged in toJudge - 1. */
        static int sPressed, sPrevToJudge = -1;
        const int toJudge = gPortAcCueToJudge;
        const int k = sHapticsPress == 1000 ? gPortAcCueWindow - 1 : sHapticsPress;
        if (toJudge < 0 || toJudge > sPrevToJudge) {
            sPressed = 0; /* none, or the next judgement */
        }
        sPrevToJudge = toJudge;
        if (toJudge >= 0 && !sPressed && toJudge - 1 == gPortAcCueWindow - 1 - k) {
            printf("[haptics] frame %u: pressing A, %d frames into the %d-frame window (judged in %d)\n",
                   (unsigned)sFrame, k, gPortAcCueWindow, toJudge - 1);
            fflush(stdout);
            sPressed = 1;
            pad[0].err = PAD_ERR_NONE;
            pad[0].button |= PAD_BUTTON_A;
            /* (analogA left as it is: after the second screen's tap it carries the marks, 0xC0 and up,
               and 255 would read as one: player_menu_pc.c markBusy, ping_pc.c) */
        }
    }
    if (!sCuePress) {
        return;
    }
    /* as a player following the cue: at its ideal moment */
    if (gPortAcCueState != 0 && gPortAcCueLead <= 0 && sPrevCue == 0) {
        printf("[accue] frame %u: cue %d at its mark, pressing A\n", (unsigned)sFrame, gPortAcCueState);
        fflush(stdout);
        sHold = 2;
    }
    sPrevCue = gPortAcCueState != 0 && gPortAcCueLead <= 0;
    if (sHold > 0) {
        sHold--;
        pad[0].err = PAD_ERR_NONE;
        pad[0].button |= PAD_BUTTON_A; /* (analogA left alone: see the haptics press above) */
    }
}
