/* Goombella's field Tattle for Paper Cut's own NPCs (port/include/port/qol.h's
 * portTattleTag). The game's Tattle of an NPC is the message whose tag is the
 * NPC's name; Paper Cut's NPCs had none, so a Tattle of one (the badge
 * folder's Toad in Rogueport's plaza, with the "!" prompt inviting it) was the
 * game's red "No messages". Here each has its own, under its name; any other
 * without one gets "pc_tattle_npc", Goombella not placing them.
 * Set in the menu language (English online and in replays) with the
 * post-game's texts (postgame_extra_aurora.c), laid out as the game's speech. */
#include "port/postgame_extra.h"
#include "port/qol.h"

#include <stdio.h>

static const PortPgText kTattles[] = {
    {"pc_tattle_npc",
     "Hmm... I don't know anything about this one, Mario.<p>Not even my notes from the University of Goom have "
     "everybody in them!<k>",
     1},
    /* a room with no Tattle of its own (party_kuribo.c's KURI_MAP) */
    {"pc_tattle_map",
     "Hmm... I can't tell you much about this place, Mario.<p>Let's look around and see what we find!<k>", 1},
    /* the badge folder (battlex_aurora.c): a Toad in Rogueport's plaza */
    {"pc_merchant",
     "That's a Toad who folds badges. Each one he sells is two or three badges folded into one.<p>You get all of "
     "their effects for one badge's BP. I have no idea how that works, but it's, like, totally genius.<k>",
     1},
    /* Rowf (pm64_badges_aurora.c) */
    {"pc_pm64_rowf",
     "That's Rowf. He runs the badge shop in Toad Town, back where your first adventure was.<p>He came all the "
     "way here with his badges. Now that's dedication!<k>",
     1},
    /* Paper Mario 64's story bosses (pm64_story_aurora.c), each while beating it frees its partner: by fight */
    {"pc_pm64_free0", "That's Jr. Troopa, from your first adventure.<p>Beat him to free Goombario.<k>", 1},
    {"pc_pm64_free1", "Those are the Koopa Bros., from your first adventure.<p>Beat them to free Kooper.<k>", 1},
    {"pc_pm64_free2", "That's Tutankoopa, from your first adventure.<p>Beat him to free Parakarry.<k>", 1},
    {"pc_pm64_free3", "That's Tubba Blubba, from your first adventure.<p>Beat him to free Bow.<k>", 1},
    {"pc_pm64_free4", "That's General Guy, from your first adventure.<p>Beat him to free Watt.<k>", 1},
    {"pc_pm64_free5", "That's Lava Piranha, from your first adventure.<p>Beat it to free Sushie.<k>", 1},
    {"pc_pm64_free6", "That's Huff N. Puff, from your first adventure.<p>Beat him to free Lakilester.<k>", 1},
    {"pc_pm64_free10", "The Koopa Bros. are back for more!<p>Beat them to free Bombette.<k>", 1},
    /* after the story (postgame_more_aurora.c, pit_whacka_aurora.c) */
    {"pg_quiz_boo",
     "That's a Boo who's been haunting this steeple's library for ages.<p>He says he's read every single book "
     "here. I bet his quiz is tough!<k>",
     1},
    {"pg_news_editor",
     "That's the editor of Rogueport's newsletter. He knows every bit of gossip in town.<p>And now he's after a "
     "new story... I wonder whose?<k>",
     1},
    {"pg_news_reader",
     "That's a Toad who reads the Rogueport newsletter.<p>Out here, it's the only way to hear what's going on in "
     "the big city.<k>",
     1},
    {"pg_token_seller",
     "That's one of Don Pianta's guys. He sells Pianta tokens for coins.<p>Three coins a token... I wouldn't "
     "call that a bargain, Mario.<k>",
     1},
    {"pg_whacka",
     "It's Whacka! He must have dug all the way down here.<p>He looks way tougher than he did on Keelhaul Key. "
     "Be careful, Mario!<k>",
     1},
    /* the remake's merchants (remake_maps_pc.c) */
    {"rm_charlieton",
     "That's Charlieton, the salesman. He sets up shop anywhere he can find customers.<p>His prices are, like, "
     "way too high, but he has stuff you won't find anywhere else.<k>",
     1},
    {"rm_toad",
     "That's a Toad who sells supplies all the way back here.<p>Smart! Anyone who makes it this far probably "
     "needs a Mushroom or two.<k>",
     1},
    /* TTYD's partners at home after the story (partners_home_aurora.c) */
    {"pc_home_1",
     "Hey, that's me! Well, the me who stayed home at the University of Goom, anyway.<p>Professor Frankly "
     "has me busy sorting notes, so don't worry about me, Mario!<k>",
     1},
    {"pc_home_2",
     "That's Koops! He used to be super shy, but after everything we went through together, he's a real hero.<p>He's "
     "back home in Petalburg, though I bet he's itching for another adventure!<k>",
     1},
    {"pc_home_3",
     "That's Admiral Bobbery, the toughest old sailor in Rogueport.<p>He loves watching the ships down at the "
     "harbor, just waiting for the next voyage.<k>",
     1},
    {"pc_home_4",
     "That's our little Yoshi! He hatched right in Glitzville and already thinks he's the champion of the "
     "world.<p>Careful, Mario! If you let him talk, he'll claim he did all the fighting!<k>",
     1},
    {"pc_home_5",
     "That's Madame Flurrie, the great star of the stage!<p>She's taking a breather out here in the woods to "
     "rehearse her next big role.<k>",
     1},
    {"pc_home_6",
     "That's Vivian! She's sweet, brave, and a total powerhouse with fire magic.<p>It's so nice seeing her happy "
     "and at peace here in Twilight Town.<k>",
     1},
    {"pc_home_7",
     "That's Ms. Mowz, the elusive badge-hunting thief!<p>She says she's just browsing this side of town, so maybe "
     "keep an eye on your pockets, Mario.<k>",
     1},
    /* Paper Mario 64's partners waiting about the rooms (pm64_npcs_aurora.c), when PM64's own words of them aren't
       there to be had */
    {"pc_np_home1",
     "That's Goombario, a little Goomba from Mario's first adventure.<p>He knows a thing or two about everybody. "
     "Think he'd like to compare notes?<k>",
     1},
    {"pc_np_home2",
     "That's Kooper, a brave Koopa from Mario's first adventure.<p>He's resting up out here, but he looks ready to "
     "head out again!<k>",
     1},
    {"pc_np_home3",
     "That's Bombette, a Bob-omb with a fuse as short as her temper.<p>She helped Mario blast his way through his "
     "first adventure!<k>",
     1},
    {"pc_np_home4",
     "That's Parakarry, a Paratroopa who carries the mail.<p>I bet he'd fly Mario anywhere, as long as the "
     "delivery is on time!<k>",
     1},
    {"pc_np_home5",
     "That's Watt, a Spark with a big glow.<p>She lights up a dark room better than any "
     "lantern!<k>",
     1},
    {"pc_np_home6",
     "That's Sushie, a Cheep Cheep who loves to swim.<p>She says the water's fine, but I'll stay on dry land, "
     "thanks!<k>",
     1},
    {"pc_np_home7",
     "That's Lakilester, a Lakitu who zips around on his cloud.<p>He looks tough, but he's got a soft side, I can "
     "tell!<k>",
     1},
    {"pc_np_home8",
     "That's Bow, a ghostly Boo from Mario's first adventure.<p>She's graceful, a little sneaky, and very good at "
     "disappearing!<k>",
     1},
    /* Paper Mario 64 bosses in Star Haven / after freeing their partner */
    {"pc_pm64_boss0",
     "That's Jr. Troopa! He chased you all over the Mushroom Kingdom back in your first adventure.<p>Talk to him if "
     "you want a rematch!<k>",
     1},
    {"pc_pm64_boss1",
     "Those are the Koopa Bros., those flashy ninja Koopas from your first adventure.<p>They're always itching for a "
     "rematch!<k>",
     1},
    {"pc_pm64_boss2",
     "That's Tutankoopa, the self-proclaimed ruler of Dry Dry Ruins.<p>Wonder if he still has his Chain Chomp around?<k>",
     1},
    {"pc_pm64_boss3",
     "That's Tubba Blubba, the huge Boo-eating monster from Gusty Gulch.<p>Good thing his heart isn't hidden away this "
     "time!<k>",
     1},
    {"pc_pm64_boss4",
     "That's General Guy, commander of the Shy Guy army from Shy Guy's Toy Box.<p>Watch out if he hops back in that "
     "tank!<k>",
     1},
    {"pc_pm64_boss5",
     "That's Lava Piranha, the fiery terror from Mt. Lavalava.<p>Even as a memory, it still looks pretty hot!<k>",
     1},
    {"pc_pm64_boss6",
     "That's Huff N. Puff, the giant cloud ruler from Flower Fields.<p>Careful of all those Tuff Puffs if you take "
     "him on!<k>",
     1},
    {"pc_pm64_boss7",
     "That's Crystal King, the icy ruler of the Crystal Palace.<p>He looks chilly enough to freeze Rogueport solid!<k>",
     1},
    {"pc_pm64_boss8",
     "That's Kammy Koopa, Bowser's right-hand Magikoopa.<p>She's sneaky, stubborn, and always cooking up trouble.<k>",
     1},
    {"pc_pm64_boss9",
     "Whoa, it's Bowser, the King of the Koopas himself!<p>Careful, Mario! Even as a memory, he hits like a truck.<k>",
     1},
    {"pc_pm64_boss10",
     "The Koopa Bros. are back for another round!<p>They never give up on trying to look cool, do they?<k>",
     1},
    /* Paper Mario 64's dojo in Star Haven (pm64_dojo_aurora.c): under each one's NPC name */
    {"pc_pm64_dj_chan",
     "That's Chan, one of The Master's students from the dojo in Toad Town.<p>He's a Buzzy Beetle, so his shell is "
     "super tough. Jump on him to flip him over!<k>",
     1},
    {"pc_pm64_dj_lee",
     "That's Lee, The Master's other student.<p>He can copy anyone in your party, moves and all! Once his disguise "
     "wears off, watch out for his tackle.<k>",
     1},
    {"pc_pm64_dj_master",
     "That's The Master! He runs the dojo in Toad Town, and he's, like, a total legend.<p>Beat him in all three "
     "rounds and his Diploma is yours. Talk to him for a rematch any time!<k>",
     1},
    /* Super Paper Mario bosses in Star Haven (spm_bosses_aurora.c) */
    {"pc_spmb_0",
     "Whoa, look at the size of that guy! That's O'Chunks, one of Count Bleck's heavy hitters.<p>Talk to him if you "
     "want to test your Guard against his throws!<k>",
     1},
    {"pc_spmb_1",
     "That's Mimi, one of Count Bleck's minions.<p>She looks sweet, but don't let that fool you--things get creepy "
     "fast when she snaps!<k>",
     1},
    {"pc_spmb_2",
     "That's Dimentio, Count Bleck's mysterious jester.<p>With all that magic and those clones, he's always up to "
     "something.<k>",
     1},
    {"pc_spmb_3",
     "Whoa, a giant robot dragon! That's Fracktail, the guardian of Lineland.<p>Talk about heavy metal!<k>",
     1},
    {"pc_spmb_4",
     "That's Francis, the tech-obsessed chameleon from Fort Francis.<p>He's probably already rating this whole "
     "plaza in his head.<k>",
     1},
    {"pc_spmb_5",
     "Wait a second... is that Luigi?! No, that's Mr. L, the Green Thunder!<p>He looks awfully familiar, though...<k>",
     1},
    {"pc_spmb_6",
     "Brrr! That's Bonechill, the icy ruler of the Underwhere.<p>Don't let his freezing breath catch you off guard!<k>",
     1},
    {"pc_spmb_7",
     "That's Count Bleck himself, master of the Chaos Heart.<p>Even here in Star Haven, you can feel how serious he "
     "is.<k>",
     1},
    /* Sticker Star bosses in Star Haven (ss_bosses_aurora.c) */
    {"pc_ssb_0",
     "That's Megasparkle Goomba! A whole stack of Goombas folded into one shiny, giant foe.<p>Looks like paper "
     "craft taken to the extreme!<k>",
     1},
    {"pc_ssb_1",
     "That's Tower Power Pokey, stacked way up high with a crown on top!<p>Watch out for those spikes if you challenge "
     "it.<k>",
     1},
    {"pc_ssb_2",
     "Whoa, it's Gooper Blooper! Watch out for his ink and those big tentacles.<p>He's got rhythm, though, I'll give "
     "him that!<k>",
     1},
    {"pc_ssb_3",
     "That's Petey Piranha! He's huge, hungry, and definitely not in a good mood.<p>Keep your distance unless you're "
     "ready to fight!<k>",
     1},
    {"pc_ssb_4",
     "That's Mizzter Blizzard! A giant snowman who loves a flashy entrance.<p>Better bundle up before taking him on!<k>",
     1},
    {"pc_ssb_5",
     "That's Kamek, Bowser's loyal Magikoopa!<p>If he starts waving that wand, expect all kinds of weird tricks.<k>",
     1},
    {"pc_ssb_6",
     "That's Bowser Jr., flying around in his Junior Clown Car!<p>He's a total brat, but he packs a surprising "
     "punch.<k>",
     1},
    {"pc_ssb_7",
     "That's Bowser, glowing with Royal Sticker power!<p>He looks way tougher than usual, so come prepared, Mario!<k>",
     1},
    /* Sticker Star Thing collector Toad in Star Haven (ss_things_aurora.c) */
    {"pc_ssth_toad",
     "That's a Toad who collects Things--odd objects from another world!<p>They're pricey, but each one unleashes "
     "a huge attack in battle.<k>",
     1},
    /* Paper Cut's other people the room and the world stand (a tattle under each one's NPC name): the Glitz Pit
       career's Grubba and Jolene (glitz_career_aurora.c), Prince Mush, the two ushers, the projectionist, the
       wanted posters' Toad, the off-duty X-Naut and the Trouble board's client */
    {"pc_gc_grubba",
     "That's Grubba, the Glitz Pit's promoter. He books every match in the place and takes a nice cut of each.<p>I "
     "don't trust him one bit, Mario, but he sure knows how to put on a show!<k>",
     1},
    {"pc_gc_jolene",
     "That's Jolene, the Glitz Pit's receptionist. She books your matches and hands out the fight money.<p>She's, "
     "like, super organized. I bet she knows exactly where you rank!<k>",
     1},
    {"pc_mu_prince",
     "That's Prince Mush, Jolene's brother and the Glitz Pit's champion before Rawk Hawk.<p>He's back in training "
     "and itching for a rematch. Be ready, Mario!<k>",
     1},
    {"pb_usher",
     "That's a Pianta who runs the Box Office from the Pianta Parlor's door.<p>He sells the tickets and keeps track "
     "of this week's bill. Pretty handy!<k>",
     1},
    {"pc_sc_usher",
     "That's the usher of the trophy room. He shows visitors in to the screening room next door.<p>Shh! No talking "
     "during the show, Mario!<k>",
     1},
    {"pc_sc_proj",
     "That's the projectionist. He picks what plays on the screening room's big screen.<p>Sit back, relax, and "
     "enjoy the show!<k>",
     1},
    {"pc_wp_toad",
     "That's a Toad who watches over the wanted posters on the plaza.<p>Once a chapter is done, he'll point out the "
     "next poster, and he pays up when you collect the bounty!<k>",
     1},
    {"pc_cj_xnaut",
     "That's an X-Naut, but he's off duty for once.<p>Still, they're X-Nauts, Mario. I wouldn't turn my back on "
     "him!<k>",
     1},
    {"pc_ptr_client",
     "That's someone who needs a hand with a Trouble.<p>Help them out and the reward is yours. That's what the "
     "Trouble Center is for!<k>",
     1},
    /* the rest of the people Paper Cut stands in rooms, who still had her "I don't know anything about this one"
       (playtest 4): Rawk Hawk in the locker room (postgame_more_aurora.c), the modes' hosts (world_entrances_aurora.c:
       the stagehand, the Pit's attendant, the stage manager, the Glitz Pit's clerk), the field trials' coach, the
       photo jobs' reporter, the Excess Express mysteries' detective and witnesses, the screening room's audience */
    {"pg_rawk_hawk",
     "That's Rawk Hawk, the Glitz Pit's champ until you took his belt.<p>He says he's training to win it back. "
     "With that ego, I bet he trains in front of a mirror!<k>",
     1},
    {"pc_we_stage",
     "That's a stagehand. He's building new sets for the plaza's stage.<p>He'll let you build a room of your own, "
     "or play one somebody else made. Talk about a hands-on job!<k>",
     1},
    {"pc_we_pit",
     "That's the Pit's attendant. He keeps watch over the pipe down to the Pit of 100 Trials.<p>Ask him about going "
     "even deeper. Like, way deeper. Gulp...<k>",
     1},
    {"pc_we_door",
     "That's the stage manager. He runs the show here by the Thousand-Year Door.<p>He can send us back into any "
     "chapter we've played. Encore, Mario! Encore!<k>",
     1},
    {"pc_we_clerk",
     "That's the Glitz Pit's clerk. He books fights for anyone who walks in.<p>A career, the endless ring, boss "
     "rushes... He's got a match for every mood!<k>",
     1},
    {"pc_trial_coach",
     "That's the field trials coach. He times partners' field skills all over the world.<p>Bronze, silver and gold "
     "medals... Just watch, Mario. I'm going for gold!<k>",
     1},
    {"pc_sj_reporter",
     "That's a reporter. Reporters pay good coins for the right photo.<p>Get a great shot and it makes the front "
     "page, with your name on it. Say cheese, Mario!<k>",
     1},
    {"pc_rsh_det",
     "That's a detective who rides the Excess Express. A blue Toad with a nose for clues!<p>There's a new mystery "
     "every ride. Help him crack it, Mario. Elementary!<k>",
     1},
    {"pc_rsh_wit1",
     "That's a Toad who saw something on this train. He's one of the detective's witnesses.<p>Ask him what he knows, "
     "then report back. Every clue counts!<k>",
     1},
    {"pc_rsh_wit2",
     "That's a Toadette who saw something on this train. She's one of the detective's witnesses.<p>Ask her what she "
     "knows. I bet she notices everything!<k>",
     1},
    {"pc_sc_aud1",
     "That's a little Toad who came to see the picture.<p>We'd better whisper, Mario. Nobody likes a chatterbox at "
     "the movies!<k>",
     1},
    {"pc_sc_aud2",
     "That's a sailor on shore leave, here to catch a picture.<p>After all that sea, I guess a movie's a nice "
     "change!<k>",
     1},
    {"pc_sc_aud3",
     "That's a Toad who came for the picture. He's got the best seat in the house.<p>Shh! If we keep talking, "
     "they'll kick us out!<k>",
     1},
    /* the people a map edit stands in a room (map_edits_pc.c's "me<n>_<slot>"): the room's builder's, not hers */
    {"pc_tattle_me",
     "Hmm... This one isn't in my notes. Somebody must have put them here when they remade this room!<p>Whoever "
     "built this place sure has ideas, Mario.<k>",
     1},
};

/* a map edit's person (map_edits_pc.c names each "me<n>_<slot>"): "pc_tattle_me"; the rest on down the hooks */
static const char* (*sTattleNext)(const char* name);

static const char* tattleTag(const char* name) {
    int gen, slot, end = 0;
    if (sscanf(name, "me%d_%d%n", &gen, &slot, &end) == 2 && name[end] == '\0') {
        return "pc_tattle_me";
    }
    return sTattleNext != NULL ? sTattleNext(name) : NULL;
}

void portNpcTattlesRegister(void) {
    portPgAddTexts(kTattles, (int)(sizeof(kTattles) / sizeof(kTattles[0])));
    sTattleNext = gPortTattleTagHook;
    gPortTattleTagHook = tattleTag;
}
