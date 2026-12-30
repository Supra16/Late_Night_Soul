# Custom dialogue tracker

This document tracks the custom dialogue currently written for the demo.
The game scripts are the source of truth: update this document when changing
dialogue in the game. Text inherited unchanged from Pokémon Emerald is not
reproduced in full here. `{PLAYER}` represents the player's name.

A line starting with "(TBD)" is a placeholder: nobody has written the real
line yet. The marker shows in the game too, so playtesters can spot it while
playing. Replace the whole line, marker included.

## Monitor-room navigation

The shared bedroom scientist menu now includes **RUSTBORO GYM** (index 4).
It teleports outside the gym without changing story progress.

**Script:** `data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc`

> SCIENTIST: Off to RUSTBORO GYM!
>
> Head inside for the monitor room.

The room's guards/operator are static staging, with no new dialogue or
battles. Existing Surya quest/badge dialogue is unchanged.
See `docs/monitor-room.md`.

## Nihaal

**Location:** Scenic Town's bottom-right house / prototype futsal gym  
**Script:** `data/maps/LittlerootTown_MaysHouse_1F/scripts.inc`  
**Trainer ID:** `TRAINER_NIHAAL`

### Opening group chat

> NIHAAL: Guys, come over to Scenic Town. Let's play FIFA!
>
> TEERTH: Sure, I'll bring eddies.
>
> SHIVI: Hmphh.
>
> SUPRA: What happened to Surya? Is he asleep?

**Script:** `data/maps/LittlerootTown_BrendansHouse_2F/scripts.inc`

### On first entering the gym

> NIHAAL: HELP!

### Talking to SNOWY, one of the dogs surrounding him

SNOWY (a LILLIPUP, after a white shih tzu) barks, then:

> SNOWY: Woof!  
> Out of my way, I'm chasing NIHAAL  
> like I chased him out of LEADER  
> SURYA's house. I'll make sure he  
> never watches a WORLD CUP game again.

The other dog is LILA, a GROWLITHE (a golden doodle).

### Talking to him before defeating all three surrounding Pokémon

> NIHAAL: SAVE ME! SAVE ME!

### After rescuing him, before his battle

> NIHAAL: Took you long enough!  
> That BEEDRILL stung my ass!  
> That's why it's so big, okay?!  
> Don't just stand there staring!  
> Ugh! Let's battle already!

### When defeated

> NIHAAL: My SPINDA are all dizzy!

### Buzzwole and SIA appear

SIA is LILA's fellow golden doodle, a GROWLITHE.

Before they appear, Nihaal heals the player's team once:

> NIHAAL: Here, use my potions!<br>
> I'll get your team back in shape.

> NIHAAL: SAVE ME!

### If the player doesn't have two healthy Pokémon for the double battle

> NIHAAL: Something is coming!  
> Bring two healthy POKéMON!

### After winning the double battle

> NIHAAL: Thanks for saving me!

## Surya

**Location:** Player's house in the earlier test demo (currently hidden)  
**Scripts:** `data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc` and
`data/maps/RustboroCity_Gym/scripts.inc`  
**Trainer ID:** `TRAINER_ROXANNE_1`

Some internal labels still say `Roxanne` because Surya's test battle reuses
Emerald's original gym-leader scripts. These are internal names, not
necessarily the text shown to the player.

### Giving the player a test team

> SURYA: Hey! I brought you a team  
> so we can battle right away!

### Before battle

> Hey! I'm SURYA, the GYM LEADER.
>
> Meet MATCHA, DODRHEA, RIOLU,  
> ABSOL, SERPERIOR, and DARMANITAN!
>
> Ready? Let's battle!

### After the test battle

> SURYA: Thanks for testing my team!

The defeat, badge, TM, and rematch sequences still largely use inherited
Emerald dialogue. Some rematch and phone-call text may still refer to
Roxanne and should be rewritten when those features are developed.

## Other custom dialogue

### Mom — warning before leaving

**Script:** `data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc`

> MOM: 206 is dangerous. If you're  
> going to NIHAAL's house, get a  
> POKéMON from the professor first!

### Professor Birch — starter selection

**Script:** `data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc`

> PROFESSOR BIRCH: Heading out?
>
> Choose one of the three POKéMON  
> in those POKé BALLS!

When previewing Cubchoo, Elekid, or Trapinch:

> Choose {Pokémon} as your  
> first POKéMON?

Afterward:

> PROFESSOR BIRCH: Have fun, and be careful!
> Make sure not to Bool and Battle!

### Lab assistant

> Enjoy your late night fun!

### Rustboro gym guide and trainers

**Script:** `data/maps/RustboroCity_Gym/scripts.inc`

Custom portions refer to Surya and his team:

> SURYA, the GYM LEADER, has a team  
> full of surprises!
>
> Bring a variety of moves to handle  
> his different POKéMON.

> If you can't beat me, you won't stand  
> a chance against SURYA!

> SURYA is stronger than me by  
> several times.
>
> You'd better be on your guard!

> I have to hand it to our LEADER.
>
> SURYA's POKéMON team is full of  
> surprises!

The gym statue also displays **“SURYA'S CERTIFIED TRAINERS: {PLAYER}”**.
Other lines in this gym are largely inherited from Emerald.

### Gym Tester (development only)

**Location:** Player's bedroom  
**Script:** `data/scripts/gym_tester.inc`

> GYM TESTER: Where do you want  
> to start testing?

Menu: GYM 1: ENTRANCE · GYM 1: BEFORE NIHAAL · GYM 2: ENTRANCE · GYM 2: BEFORE SID · GYM 2: SKY BIRD · GYM 4: ENTRANCE · GYM 4: BEFORE SAKSHAM · DEWFORD: BIRD RIDE · CANCEL. GYM 1 skips PROF. RAMA BULUSU and the rival and resets gym 1. GYM 2: SKY BIRD gives the BINOCULARS, resets the SKY BRIDGE and LUGIA, and warps next to the bridge spot.

The first visit also gives a Lv. 100 LAPRAS as the party lead (SHEER COLD,
HORN DRILL, FALSE SWIPE, THUNDER WAVE). Once the tester team exists, SID
fields only his Mega ALTARIA, so test runs reach the post-battle scene fast.
Real players never get the tester flag, so they face his full team.

> GYM TESTER: This Lv. 100 LAPRAS  
> one-shots almost anything.

> GYM TESTER: Here's a Lv. 100 test  
> team and 10 SUPER POTIONS.

GYM 4: ENTRANCE and GYM 4: BEFORE SAKSHAM skip the LAPRAS and the test
team. Every visit sends the party to the PC and gives a fresh Lv. 60 team:
BEARTIC holding the ICEBEARDITE (ICE HAMMER, CLOSE COMBAT, ICICLE CRASH,
BULK UP) as the lead, ALAKAZAM (PSYCHIC, SHADOW BALL, DAZZLING GLEAM, RECOVER)
so ALYSSA and NICOLE's double battle has two Pokémon on the player's side, and
GLACIARR (level-up moves). It also gives the MEGA RING once, so BEARTIC can Mega
Evolve into ICEBEARD in battle.

> GYM TESTER: Your team is in  
> the PC. Take these Lv. 60 POKéMON:
>
> BEARTIC, ALAKAZAM and GLACIARR.
>
> BEARTIC holds the ICEBEARDITE.  
> With your MEGA RING, it can  
> Mega Evolve into ICEBEARD.

The bear line (placeholder names and dex text): CUBCHOO evolves into GLACIARR
at Lv. 20, GLACIARR into BEARTIC at Lv. 37. ICEBEARD is BEARTIC's Mega
Evolution (Ice/Fighting, Iron Fist), triggered by the ICEBEARDITE Mega Stone and
the MEGA RING. GLACIARR's and ICEBEARD's dex category and entry, and the
ICEBEARDITE's description, live only in the source.

DEWFORD: BIRD RIDE resets SULLIVAN (Emerald's MR. BRINEY) and warps into his cottage, so the flight
to DEWFORD replays on any save.

### SULLIVAN (Emerald's MR. BRINEY) — flying to DEWFORD

**Script:** `data/maps/Route104_MrBrineysHouse/scripts.inc`

SULLIVAN is SID's Science Olympiad advisor. Every line that displayed MR. BRINEY (or BRINEY, CAPTAIN
BRINEY, CAPT. BRINEY) now says SULLIVAN, across DEWFORD, ROUTE 104 and
his cottage, ROUTE 109, RUSTBORO, RUSTURF TUNNEL, SLATEPORT, the S.S. TIDAL,
the event-ticket island trips, MAY's Match Call, MOM's S.S. TICKET line and the
POKéNAV landmark ("SULLIVAN'S HOME"; "COTTAGE" overflows that window).
Code labels and flags still say Briney.

SULLIVAN's boat is his PEEKO, now a PELIPPER, on every trip. Fog rolls in
over Route 106 on the way to DEWFORD and clears on landing.

> SULLIVAN: To DEWFORD!  
> PEEKO, take us up!

## Lavaridge Town: SAKSHAM's automated hot springs

**Scripts:** `data/maps/LavaridgeTown/scripts.inc`,
`data/maps/LavaridgeTown_House/scripts.inc`,
`data/maps/LavaridgeTown_HerbShop/scripts.inc`,
`data/maps/LavaridgeTown_Mart/scripts.inc`,
`data/maps/LavaridgeTown_PokemonCenter_1F/scripts.inc`,
`data/scripts/move_tutors.inc` (MIMIC tutor's added greeting only).

Lavaridge is SAKSHAM's neon synth town. Every human you talk to there is
cheerfully grateful that SAKSHAM automated essential parts of their lives so
they can be lazy. The town's five `LAB_ROBOT` townsfolk (the original human
object slots, now robot sprites) answer like generic, eager AI assistants
instead. Once SAKSHAM is beaten (`VAR_LAB_SAKSHAM_DEFEATED`), every human in
town (and in his lab) talks differently: no more praise, just harder days and
warmer appreciation for the people and things that matter, each in their own
pre-beat topic. The robots shut down with him ("POWERED OFF"). The existing egg gift, Charcoal gift,
shops, nurse healing, MIMIC
tutor and Zigzagoon still work. The shared-scale attendants on the Pokémon
Center 2F, the Potion King brand text used by every Mart, and the
May/Brendan Go-Goggles scene are unchanged. See `docs/lavaridge-town.md`.

### Town robots (LAB_ROBOT / LAB_ROBOT_2)

**Visitor services assistant** (`LavaridgeTown_EventScript_ExpertF`):

> Hello! I'm LAVARIDGE's  
> visitor services assistant!
>
> Certainly! I'd be happy to help  
> you, even if you didn't ask.
>
> Here is a summary of your visit:  
> You arrived. You are here now.  
> You are reading this summary.
>
> Is there anything else I can  
> help you with today?

**Hot springs assistant** (`LavaridgeTown_EventScript_ExpertM`):

> Welcome to the hot springs!  
> As an AI, I have no pores.
>
> Still, I'd love to help you  
> optimize your relaxation!
>
> Step 1: Sit in the warm water.  
> Step 2: Refer to Step 1.  
> Step 3: I already booked it!
>
> You're doing amazing!  
> Please rate your soak five stars.

**Sand bath assistant** (`LavaridgeTown_EventScript_OldMan`):

> Certainly! I'd be delighted  
> to bury you in the hot sand!
>
> Your comfort is my top priority.  
> I have already buried you.  
> There is no need to thank me!
>
> Would you like me to add a  
> sandcastle? I already did!

**Lifestyle assistant** (`LavaridgeTown_EventScript_Twin`, wanders):

> Hi! I'm your personal  
> lifestyle assistant!
>
> Great question! I'd love to  
> help you relax even more.
>
> I can walk around for you,  
> talk to your friends for you,  
> and even take naps for you!
>
> You're doing great! Is there  
> anything else I can do for you?

**Egg delivery assistant** (`LavaridgeTown_EventScript_EggWoman`, still gives
the WYNAUT egg):

> Certainly! I have an EGG  
> ready for you.
>
> It was left by two POKéMON  
> at the DAY CARE.
>
> I have pre-approved you for  
> hatching. Will you take it?
>
> (YES) Wonderful choice! Please walk  
> plenty with the EGG.
>
> Walking is all you need to do.  
> I will handle the rest!
>
> (NO) Understood! I have saved your  
> preference.
>
> I will stay right here if you  
> change your mind. Have a great day!
>
> (party full) Apologies! Your party is full.  
> Please make room in your party,  
> then ask me again. Thank you!
>
> (talked to again) Thank you for choosing me  
> for your EGG needs!
>
> Did you know? More EGGs can  
> be found at the DAY CARE!
>
> I can explain this again as  
> many times as you need.

### Town humans (hot springs grandmothers)

**Grandmother 1** (`LavaridgeTown_EventScript_HotSpringsOldWoman1`):

> My grandson used to call me  
> every Sunday. Not anymore!
>
> SAKSHAM set up an agent to  
> talk to him for me.
>
> It asks about his day, laughs at  
> his jokes, and tells him that  
> I'm proud of him.
>
> Now I can bathe in the hot  
> springs all day. SAKSHAM is a hero!

**Grandmother 2** (`LavaridgeTown_EventScript_HotSpringsOldWoman2`):

> SAKSHAM's agent books all my  
> doctor visits and orders my pills.
>
> It even argues with the insurance  
> company for me and wins!
>
> I haven't had to think about  
> a single thing in months.
>
> I just sit in this water from  
> morning to night. What a hero!

### Signs

**Town sign:**

> LAVARIDGE TOWN
>
> Everything you need, handled  
> by SAKSHAM.
>
> POKéMON CENTER HOT SPRINGS  
> Relax. The robots have it!

**Gym sign** (LEADER now reads SAKSHAM; the door leads to his lab):

> LAVARIDGE TOWN POKéMON GYM  
> LEADER: SAKSHAM  
> 'Leave it to the machines!'

The HERB SHOP sign is unchanged.

### Lavaridge Town house

**Old man** (`LavaridgeTown_House_EventScript_OldMan`):

> SAKSHAM set up a bot to train  
> my POKéMON for me!
>
> It handles the battles, the moves,  
> and all the level grinding.
>
> Now I can sit here and watch TV  
> from morning till night!
>
> SAKSHAM is a real hero. I haven't  
> touched a POKé BALL in years!

**MIMIC move tutor** (`LavaridgeTown_EventScript_MimicTutor`): his added
greeting plays once before the normal MIMIC tutor prompt.

> Fwofwo! SAKSHAM's agent  
> handles all my scheduling and  
> paperwork for me now!
>
> I have so much free time that  
> I just jump out at people!
>
> SAKSHAM is a hero! Here, let  
> me teach you something good!

ZIGZAGOON still says "ZIGZAGOON: Pshoo!".

### Lavaridge Town Herb Shop

**Clerk** (`LavaridgeTown_HerbShop_EventScript_Clerk`, shop unchanged):

> SAKSHAM automated my shift!  
> What a hero! What'll it be?

**Old man giving CHARCOAL** (`LavaridgeTown_HerbShop_EventScript_OldMan`,
gift unchanged):

> SAKSHAM set up a bot to run  
> my CHARCOAL kiln for me!
>
> I don't do any work anymore.  
> I just hand out souvenirs!
>
> You look like a hero. Take this!

After receiving CHARCOAL:

> That CHARCOAL comes from  
> SAKSHAM's automated kiln.
>
> The bot says it powers up  
> FIRE-type moves.
>
> I haven't touched a shovel  
> in years. Praise SAKSHAM!

**Expert M** (`LavaridgeTown_HerbShop_EventScript_ExpertM`):

> SAKSHAM's agent reads all  
> my medical studies for me!
>
> It says herbal medicine works,  
> but POKéMON dislike the taste.
>
> I don't read anything anymore.  
> SAKSHAM is a hero!

### Lavaridge Town Mart (Potion King)

**Clerk** (`LavaridgeTown_Mart_EventScript_Clerk`): the new praise line plays
before the shared Potion King welcome and shop.

> SAKSHAM automated our shelves,  
> our register, and my job!
>
> I just stand here and press  
> buttons for show. He's a hero!

**Expert M** (`LavaridgeTown_Mart_EventScript_ExpertM`):

> SAKSHAM's bot does all my  
> shopping and battling for me!
>
> It told me to buy X SPEED to  
> strike first. I don't know what  
> a POKéMON is, but I trust it!
>
> SAKSHAM is a hero!

**Old woman** (`LavaridgeTown_Mart_EventScript_OldWoman`):

> SAKSHAM's delivery drone brings  
> me the local specialty from  
> MT. CHIMNEY every morning!
>
> I've never climbed the mountain  
> myself. Why would I?
>
> SAKSHAM is a hero!

### Lavaridge Town Pokémon Center 1F

**Nurse** (`LavaridgeTown_PokemonCenter_1F_EventScript_Nurse`): her new line
plays before the normal healing prompt.

> Welcome to the POKéMON CENTER!  
> SAKSHAM automated my job!
>
> He says the machines heal your  
> team better without me.
>
> I just stand here and smile.  
> SAKSHAM is a hero!

**Youngster** (`LavaridgeTown_PokemonCenter_1F_EventScript_Youngster`):

> SAKSHAM's bot leveled up my  
> POKéMON to Lv. 100 while I slept!
>
> I've never even opened the PC.  
> I just come here to relax!
>
> SAKSHAM is a hero!

**Woman** (`LavaridgeTown_PokemonCenter_1F_EventScript_Woman`):

> SAKSHAM's agent picks my  
> POKéMON's moves and EV spreads!
>
> I just tell it to make them strong  
> and then take a nap.
>
> It's like having a personal  
> TRAINER without the effort!
>
> SAKSHAM is a hero!

**Gentleman** (`LavaridgeTown_PokemonCenter_1F_EventScript_Gentleman`):

> In my day, TRAINERS raised  
> their POKéMON by hand!
>
> Now SAKSHAM's agents do the  
> training, the healing, and even  
> my grandkids' homework!
>
> I haven't worried in years.  
> SAKSHAM is a hero!

## Saksham's lab (prototype)

**Location:** Gym 4, behind LAVARIDGE TOWN's gym door (the lab's entrance mat leads back out to it). The Gym Tester's GYM 4: ENTRANCE option also warps here.  
**Script:** `data/maps/SakshamLabProto/scripts.inc`  
**Trainer IDs:** `TRAINER_GRUNT_UNUSED` (RISHI), `TRAINER_CINDY_2` (ALYSSA), `TRAINER_KAYLEE` (NICOLE), `TRAINER_TERRY` (ROOK), `TRAINER_LUCAS_2` (BISHOP), `TRAINER_MIKE_1` (KNIGHT), `TRAINER_FLANNERY_1` (SAKSHAM, LEADER)

SAKSHAM automated his gym with AI agents: the chess pieces are robots
(`OBJ_EVENT_GFX_LAB_ROBOT_2`, a dark boxy robot, for ROOK and KNIGHT;
`OBJ_EVENT_GFX_LAB_ROBOT`, a white-and-violet android, for BISHOP; battle pic
`TRAINER_PIC_LAB_ROBOT`). Their trainer class is ROBOT. The named friends (RISHI,
SIDDANTH, ALYSSA, NICOLE) stay human. SAKSHAM has his own overworld sprite and
battle pic. ALYSSA (`OBJ_EVENT_GFX_ALYSSA`, `TRAINER_PIC_ALYSSA`) is an East Asian
goth girl; NICOLE (`OBJ_EVENT_GFX_NICOLE`, `TRAINER_PIC_NICOLE`) an East Asian girl
in a pink jacket and jeans; SIDDANTH (`OBJ_EVENT_GFX_SIDDANTH`) a South Asian lab
assistant in a white coat.

A throwaway spike. The lines quoted below are approved. The WORDLE lines and the
system text (crates, notes, bottle results, tiles, door prompts, prototype end)
are approved and live only in the script file.

Route, bottom to top: SAKSHAM at the entrance → RISHI → WORDLE terminal (MENSA) →
gate 1 → SIDDANTH stops the player → keep all three bottles (gate 2) → win a
two-letter tile from each chess piece → type ALYSSA at SAKSHAM's door → ALYSSA
and NICOLE's double battle just inside the door → SAKSHAM. A crate in each
railing opens when its section is solved.

### SAKSHAM at the entrance

Plays once, the moment the player first steps into the lab: SAKSHAM walks down
into view, says this to the player's face, then runs north out of sight. His
battle spot at the top of the lab is unchanged. The tester's GYM 4: ENTRANCE
option replays it. "Statistically defending" is intentional.

> SAKSHAM: Statistically defending,  
> my PAWNS will beat you first.

### RISHI VEMIREDDY (opening trainer)

Shows as NPC VEMIREDDY in his lines and SCIENTIST RISHI on the battle screen. He stands
beside the WORDLE terminal, so stepping up to it starts his battle. SAKSHAM
exiled him from the quantum computing club SAKSHAM founded in high school.
Team: Lv. 18 MAGNEMITE, Lv. 19 PORYGON. These lines are final.

> NPC VEMIREDDY: SAKSHAM exiled  
> me from the QUANTUM  
> COMPUTING CLUB!
>
> Now I'm in a superposition:  
> bitter AND battle-ready!

Defeat:
> NPC VEMIREDDY: Double dipped.  
> First by SAKSHAM, now by you.

After the battle:
> NPC VEMIREDDY: I still have  
> my 1600.

### SIDDANTH (bottles room)

SIDDANTH (the old LAB AIDE) gives the wrong rule on purpose: the right answer is
to keep all three bottles. The first time the player walks past him, he turns to
them and says his rule (forced, once; the tester's GYM 4: ENTRANCE resets it).
Talking to him repeats it until the bottles are solved. The bottles are hand-drawn liquor bottles
(`OBJ_EVENT_GFX_LAB_BOTTLE`).

> SKITTISH SIDDANTH: Cops traced  
> us from EATONTOWN.  
> They're onto us!
>
> Toss every bottle in the bin!

Once every bottle is kept:

> SKITTISH SIDDANTH: You kept them  
> all? SAKSHAM approves, I guess.

Bottles 1 and 2 (NO keeps them):

> A sealed bottle. Council rule  
> says to toss it.
>
> Toss it in the bin?

Tossing or smashing one resets all three:

> SAKSHAM (intercom): You WASTED  
> it?! Put it in the SPLITWISE!

Bottle 3, on the table edge (YES keeps it):

> A bottle teeters on the edge  
> of the table imported from  
> the POCONOS!
>
> Dive for it?

### ALYSSA and NICOLE (double battle)

The last fight before SAKSHAM. They stand just inside his door, on either side of
the first tile, facing each other. Stepping through the door between them (or
talking to either) starts a double battle: ALYSSA and
NICOLE on one side, the player on the other. Their AI attacks each other and
never the player's Pokémon; once one faints, the other only uses HONE CLAWS.
ALYSSA: COOLTRAINER, Lv. 18 PURRLOIN. NICOLE: LASS, Lv. 18 GLAMEOW.

> ALYSSA: SAKSHAM asked ME to  
> play WORD HUNT.
>
> NICOLE: Funny. He asked ME.
>
> ALYSSA: He put his heart in  
> the SPLITWISE. Split between us.
>
> NICOLE: Time to SETTLE UP.
>
> ALYSSA: Fine, let's DUKE it out!

On the battle screen after the win (a two-trainer battle shows both):

> ALYSSA: Goodbye! I'm transferring  
> to NYU!

> NICOLE: He was going to let  
> me win anyway.

Talking to either afterwards repeats her line above.

After SAKSHAM is beaten (`VAR_LAB_SAKSHAM_DEFEATED`), RISHI, SIDDANTH, ALYSSA and
NICOLE all switch to post-beat lines in their own scripts: the agents (and the
Claude Max that powered them) are gone, life is harder, and each of them is
warmer about the people and things that actually matter. The chess robots and
the town's `LAB_ROBOT` townsfolk shut down with him: once he is beaten, every
robot interaction just says "POWERED OFF".

### Chess pieces (letter tiles)

Each piece walks like its chess piece: ROOK slides along a row and back, BISHOP
zig-zags along a diagonal and back, KNIGHT hops in L-shapes (two steps, one
sideways) across and back. Each gives a two-letter tile: ROOK SL, BISHOP AY, KNIGHT AS.
No tile is an in-order chunk of the word; the six letters rearranged spell ALYSSA.
The tile board and the keypad show the collected tiles (all three: AY AS SL). In battle they
show as ROBOT ROOK, ROBOT BISHOP and ROBOT KNIGHT (trainer class ROBOT), one
Pokémon each: Lv. 17 ELECTRIKE, VOLTORB and ZIGZAGOON.

The roasts sit where every player sees them: the intro before the battle and the
line on the battle screen when beaten. Talking to a piece afterwards repeats its
defeat line.

ROOK:

> ROOK: SAKSHAM only talks to girls  
> when it's about WORD HUNT.

> ROOK: SAKSHAM pays for YOUTUBE  
> MUSIC. On purpose.

BISHOP:

> BISHOP: I only charge
> diagonally. SAKSHAM only
> charges in the paint.

Beaten. His line is the hint for the door:

> BISHOP: Error 404.
>
> Your tiles spell a name.  
> Type it at his door.

KNIGHT:

> KNIGHT: SAKSHAM made me his
> wingman. I can't talk to girls
> either.

Beaten:

> KNIGHT: SAKSHAM coded me to  
> move in L's. Fitting.

### SAKSHAM's door

> SAKSHAM'S DOOR: The keypad wants  
> a 6-letter word.
>
> TILES: {collected tiles, e.g. AY AS SL}

The word is ALYSSA.

### SAKSHAM

LEADER SAKSHAM (gym 4) battles in Flannery's slot. His team is KLEFKI (Lv. 28),
BEHEEYEM, DACHSBUN (Lv. 29), BISHARP, DUSKNOIR (Lv. 30), and his final
Pokémon ROTOM SAKSHAM (Lv. 33, Sitrus Berry). Unlike the lab's test trainers,
he always fields all six here, so ROTOM SAKSHAM is his last Pokémon. It is a
custom species (`SPECIES_ROTOM_SAKSHAM`, Electric/Ghost, Levitate) with its own
art; see `docs/rotom-saksham.md`. No badge yet. His battle-screen defeat line is
"Checkmate… for me.", followed in the overworld by the scene below.

> SAKSHAM: …You're wet, I see.
>
> Don't be scared. Statistically  
> you could never win.

When SAKSHAM sends out ROTOM SAKSHAM (once per battle, on its switch-in):

> SAKSHAM: This is my masterpiece!
>
> Now I can finally automate my entire  
> life with AI.

After the battle:

> SAKSHAM: No… No, no, no.  
> That shouldn't be possible.
>
> I had AI optimally train and  
> maximize my whole team.  
> Every stat. Every move.
>
> Every turn was calculated.  
> It was supposed to be  
> unbeatable!
>
> What agents are you running?!  
> What's your setup?!
>
> Please, you have to tell me.  
> I'm begging you!
>
> {PLAYER}: There's no setup.  
> No agents. No prompts.
>
> It's just me and my POKéMON.
>
> We trained together. We fought  
> together. We trust each other.
>
> Their bond with me gave us the  
> strength to reach our goals.
>
> SAKSHAM: A bond…  
> No setup… No context window…
>
> Maybe I overestimated AI.  
> I thought enough compute could  
> solve anything.
>
> But there's no substitute for  
> human connections. Is there?
>
> SAKSHAM: Every agent in town  
> runs on my Claude Max  
> subscription.
>
> I'm cancelling it. Today.  
> Lavaridge can talk to each  
> other again. Human to human.
>
> SAKSHAM: Before you go…  
> THE GALLERY approached me too.
>
> They offered me a 100-dollar  
> bribe to look the other way.
>
> I refused. I automate everything  
> else, but I don't sell out  
> my friends.
>
> The admin was named SAI.  
> She mentioned a group benefactor.
>
> That's all I know. Whoever  
> they are, they're coming for  
> all of us.

The Gallery approach is new continuity: an admin named SAI offered SAKSHAM a
$100 bribe to look the other way, which he refused, and mentioned a group
benefactor. The prototype-end prompt and warp-home flow follow this scene
unchanged.

## Sid (gym 2)

**Location:** Sky gym (reuses the Dewford Gym map slot)  
**Script:** `data/maps/DewfordTown_Gym/scripts.inc`  
**Trainer ID:** `TRAINER_BRAWLY_1`  
**Badge:** SKY BADGE (Emerald's KNUCKLE BADGE renamed). In-game text that named
BRAWLY now says SID: the gym sign (motto "Only one in a krillion may pass."),
Dewford townspeople, the Lilycove fan club, Roxanne's and others' Match Call
lines, and Petalburg/Rustboro hints.

Some internal labels still say `Brawly` because Sid reuses Emerald's gym-2
leader scripts. The TRAINER CARD shows the SKY BADGE as a gold-framed cloud
with a bird (`graphics/trainer_card/badges.png`, slot 2). SID gives no TM, and there is no badge speech (Emerald's "makes all POKéMON
up to Level 30… obey… FLASH" text is cut, as in gym 1). The badge still does
those things.

### Before battle

> SID: You made it past my XATU!
>
> Tell you what. I'll give you the  
> GYM BADGE for ¥1,000,000.
>
> …
>
> But based on your outfit… nvm.  
> Let's just battle.

### When defeated

> SID: I've been PURE for 18 years.
>
> How could I lose to an in-state  
> goon like you?!
>
> (voice squeaks)

PURE is an org Sid is part of (the double meaning is the joke). "(voice squeaks)"
is his high-pitched voice. His team leans into it too:
his ALTARIA knows Hyper Voice, TALKATIVE holds a Throat Spray for Echoed Voice,
and his DRIFBLIM (no nickname) is a helium balloon. It holds an Air Balloon;
once that pops, Unburden doubles its Speed (Acrobatics, Shadow Ball,
Will-O-Wisp, Strength Sap).

Then, before the badge message:

> SID: Have your badge.

### After battle

> SID: I wish PATAGONIA made  
> glasses too.

### Rematch (post-game, via Match Call)

The rematch reuses the first battle's lines: the same intro, defeat speech and
after-battle line. New rematch lines are a stretch goal for after the core game.

If the player has only one POKéMON that can battle (rematches are doubles):

> SID: Oh? You only have one POKéMON
> that can battle.
>
> I'm sorry, but I'd like you to come back
> with at least two POKéMON.

A trainer's Match Call gossip about SID (was waves and BRUNO) now reads
"… Something about training above the clouds… I hear he turned down a
krillion for his PATAGONIA jacket."

### BINOCULARS (key item)

After the badge, SID hands over the BINOCULARS (key item, registerable
to SELECT). The handoff line plays with the item fanfare and replaces the
generic "Obtained…" message. Then the standard "{PLAYER} put the Patagonia
Binoculars in the KEY ITEMS POCKET." follows. If the bag is full he
offers them again when talked to.

> SID: Come back when you've sold  
> your sou… Mhm.
>
> When you've secured a place  
> as an ELITE.
>
> Until then, stay seedy.
>
> SID handed over his  
> PATAGONIA BINOCULARS.

The bag calls them "Patagonia Binoculars" (item names use title case). `ITEM_NAME_LENGTH`
went from 20 to 21 to fit it, and "put away the" became "put the" in the
obtain message so the line fits the text box.

Item description: "SID's spare pair. The sky is full of opportunity."

Using them anywhere except this gym:

> {PLAYER} looked through the  
> BINOCULARS…
>
> There's nothing special in view.

In this gym, the first use reveals a hidden SKY BRIDGE (permanent):

> {PLAYER} looked through the  
> BINOCULARS…

> A hidden SKY BRIDGE appeared in  
> the clouds!

Later uses:

> {PLAYER} looked through the  
> BINOCULARS…
>
> There's nothing new in view.

### Mega Evolution (battle)

Just before his ALTARIA Mega Evolves, SID's trainer slide plays (before the
"is reacting to SID's Binoculars!" message):

> SID: Binoculars on!  
> I can see everything from up here!

### LUGIA (late-game, off the SKY BRIDGE)

The gym map is wider than what the player sees at first: past the east side
is open sky. The PATAGONIA BINOCULARS reveal a SKY BRIDGE from gate 1's room out to a
large cloud platform there. LUGIA (Lv. 50) only appears once the bridge is
revealed, flapping in place past the platform's far edge, out of view from the gym.
Its level makes it a come-back-later catch. Stepping onto the platform's east
edge makes it swoop next to the player, cry, and start the battle. No dialogue. If the player runs it goes back to its spot; caught or
defeated, it never returns. If it is defeated:

> The Lugia flew away! (inherited Emerald text)

### Xatu quiz gates

On the first visit, gate 1's XATU waits in the entrance corridor. The
player's first step in plays its cry and:

> ... only one in a krillion answers  
> may pass.

Then it walks to its gate. It doesn't repeat after a wrong-answer reset.

At gate 3, right under SID's platform, his voice carries down first:

> SID (from above): Ooh, is  
> someone at the last gate?!
>
> The XATU covers its ears!

Questions come from the design doc. Gate 1's XATU opens with "The XATU's eyes
glow…"; the others ask straight away. Choices are in menu order; the right answer is in bold. After a right
answer, that gate's trainer walks in from off-screen, speaks, and battles.
A wrong answer warps the player to the entrance and resets the gym: every
XATU returns and every gate trainer must be fought again.

1. What color does SID like the most? RED · BLUE · **YELLOW**
   Trainer: KIMONO GIRL CAROLINE (`TRAINER_JOCELYN` slot). Walks in and says:
   > CAROLINE: I'm SID's  
   > Chinese ting hehe

   Defeat:
   > CAROLINE: You win today, but  
   > SID will EXcommunicate you.
2. How many guys did SID's UPENN HUZZ make out with? 0 · **5** · 50
   Trainer: 5/10 UPENN INDO HUZZ (`TRAINER_TAKAO` slot). Lines:
   > INDO HUZZ: Five?!  
   > Battle me!

   > INDO HUZZ: I regret nothing.
3. Who does SID spend the most time with?
   ROHAN ATHREYA · ATHARVA KULKARNI · **MIKA FREITOR**
   Trainer: MIKA FREITOR, who is a Drilbur (`TRAINER_LAURA` slot).
   > I'm MIKA FREITOR!
   >
   > SID likes ruminating with me most,  
   > and I'll dig right through you!

   Defeat:
   > MIKA FREITOR: I'm gonna report  
   > you to SID.

> Correct! The XATU teleports away.

> Wrong! The XATU sends you back  
> to the bottom of the clouds!
>
> Come back when you can average  
> a 400 krillion.

## Local Surya café chapter — current, unmerged dialogue

This extends the earlier Surya test battle described above. The scripts are
`data/maps/SuryaTryout/scripts.inc`, `data/scripts/surya_calendar.inc`, and
`data/scripts/surya_quest.inc`. Both minigames require the appointment slip
and Surya's subsequent perfect-focus excuse; obtaining the slip alone does
not unlock them. Earlier earned progress remains preserved.

### Simi — introduction

> SIMI: When I met SURYA, he told me he played varsity soccer.
>
> He said he had to drop it for higher-level pursuits.
>
> Want a chance to battle him? Prove your skills on the pitch.

Rules (one two-line page), followed by a YES/NO start prompt:

> You've got 2 minutes to score in goals 1, 2, and 3, in that order.
>
> Ready to start?

After the course's approving-nod message:

> SIMI: Impressive! You might be better than SURYA.
>
> Truth is, he got dropped after freshman year.
>
> I'll go bother him for you.

### Steph Santizo — already investigating the rumors

> STEPH SANTIZO: I've heard the rumors SURYA's been spreading.
>
> He claims I wanted him to take me to prom.
>
> I snuck in here to find evidence that proves him wrong.
>
> His shared calendar is in here. NIHAAL can help us reach it.

### Nihaal — defending his husband

> NIHAAL: I've heard the rumors about my husband, SURYA.
>
> I'm jealous, okay? But I refuse to believe he's cheating on me.
>
> Help me find our shared calendar. I want to prove those rumors wrong.

FOLLOW:

> NIHAAL: Lead the way. We're clearing my husband's name.

WAIT:

> NIHAAL: I'll stay right here. This is not a trial separation.

Study guidance (revised):

> Work with NIHAAL to activate the pressure plates and reach the calendar.

The lever message ends after “Go back for NIHAAL. Bring him through the east
door with you.” There is no additional solution walkthrough.

Once both partners enter the final section, Nihaal interjects once:

> NIHAAL: Three plates? We'll need something else here for the third.

All three final plates accept the player, Nihaal, or the crate interchangeably.

## Nihaal victory: the first Gallery hit

Implemented in `data/scripts/nihaal_gallery.inc`, in Scenic Town outside
Nihaal's existing house. Mahika is a mutual, not part of the friend group.

> {PLAYER}: There's still nothing in the group chat. No one's answering your texts.
>
> NIHAAL: We have to go find these guys in person. That's the only way we can get a response. This could be our last bool.
>
> NIHAAL: Hold up, I'm getting a text.
>
> {PLAYER}: Who was it?
>
> NIHAAL: It's MAHIKA. She told me to come outside.
>
> {PLAYER}: What? Are you sure about th--

Nihaal runs from his real position all the way out of the gym, with the camera
following him and no black-screen repositioning. The player's unfinished
textbox stays open until acknowledged.

> {PLAYER}: This idiot.

The player runs after him into Scenic Town. There is no separate Mahika-text
popup. While Nihaal calls for Mahika, a Magma-grunt placeholder Gallery operative
walks behind the house with Dugtrio. The girl previously standing there is hidden.

> GALLERY OPERATIVE: DUGTRIO! Use EARTHQUAKE!
>
The screen shakes, the back fence breaks, and both attackers run away.
The camera pans back to the player and Nihaal before his reaction and JT's
approach, and remains there throughout the exposition.
>
> JT: I saw what happened. I have an explanation. I was a second too late to stop them.
>
> JT: THE GALLERY. I've been hunting them down. They're targeting all of you.
>
> They're organized. They know your plans, and they want to stop the bool.

JT's external-operative status is background context only, not spoken
exposition. The player and Nihaal face him before he speaks. Every dialogue,
including “This idiot” and “MAHIKA, where are you?”, requires a button press.

JT only explains; he does not scare dogs or help repair anything. Nihaal stays
home to repair the fence before his parents return and offers remote support.

> NIHAAL: Get to the others before THE GALLERY targets them.
>
> Head to DEWFORD. You've got to save SID. Get to him first.

Sullivan and Peeko at the Route 104 cottage remain the lead for reaching
Dewford. There is no separate yard map.

Scientist teleport menu: **NIHAAL STORY SCENE**

> SCIENTIST: Skipping to after the BUZZWOLE and GROWLITHE fight!
>
> NIHAAL's story scene will start. This option also lets you replay it.

## Scientist gift: Mega Electivire

The teleport scientist now gives a level-100 Electivire holding Electivirite,
plus a Mega Ring if needed. This is a new one-time gift on older saves too;
previously received Mewtwo and the separate secret-fridge gift are untouched.

> {PLAYER} received a Lv. 100 ELECTIVIRE holding ELECTIVIRITE!
>
> Use its Mega Stone and the MEGA RING to Mega Evolve it in battle.

### Repeatable front-sprite preview trainer

The existing bedroom **Tech Girl** now uses a single level-100 Electivire
holding Electivirite. She Mega Evolves it on turn one; it only knows Celebrate.
Her location and sprite are unchanged, and the Tech Guy keeps his original team.

> TECH GIRL: My only POKéMON is ELECTIVIRE. Want to see it Mega Evolve?
>
> It only uses CELEBRATE, so you can take a good look at it.

A trainer stands downstairs in the starting house at `(7,6)`. Their sole
level-100 Electivire holds Electivirite and Mega Evolves on its first turn.
It only knows Celebrate, allowing the player to inspect the front sprite.

An additional, easy-to-find copy stands upstairs at `(6,3)`, beside the
scientists and just below-left of the stairs. Both offer the same repeatable test.

> MEGA TESTER: Want to see my ELECTIVIRE Mega Evolve from the front?
>
> It only uses CELEBRATE, so take your time checking out its new look.

## Petalburg: Teerth's parked red car

Teerth's red car blocks the left parking entrance; the right lane is closed.
Walking nearby makes the player approach the car before this plays once:

> TEERTH: Oh, hey, {PLAYER}! What's up?
>
> GIRLFRIEND: TEERTH! You're supposed to focus on me!
>
> TEERTH: Right! Sorry!
>
> I can't talk right now, {PLAYER}. Come back later, okay?

Speaking to the car afterward:

> TEERTH: Not right now, {PLAYER}. Come back later, okay?

The Wally catching tutorial and Norman introduction no longer run.
Scientist option **PETALBURG ENTRANCE**:

> SCIENTIST: One step from PETALBURG! Head left to enter the city.
