# Custom dialogue tracker

This document tracks the custom dialogue currently written for the demo.
The game scripts are the source of truth: update this document when changing
dialogue in the game. Text inherited unchanged from Pokémon Emerald is not
reproduced in full here. `{PLAYER}` represents the player's name.

A line starting with "(TBD)" is a placeholder: nobody has written the real
line yet. The marker shows in the game too, so playtesters can spot it while
playing. Replace the whole line, marker included.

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

When previewing Cubchoo, Grubbin, or Sandile:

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

LEADER SAKSHAM (gym 4) battles in Flannery's slot. Draft team: KLEFKI (Lv. 28),
BEHEEYEM, DACHSBUN (Lv. 29), BISHARP, DUSKNOIR (Lv. 30), BOUFFALANT (Lv. 32).
In the lab only his first Pokémon, KLEFKI, is sent out, for fast tests. No badge
yet. His battle-screen defeat line is "Checkmate… for me.", followed in the
overworld by his after line.

> SAKSHAM: …You're wet, I see.
>
> Don't be scared. Statistically  
> you could never win.

After the battle:

> SAKSHAM: BOX PLUS MINUS dropped.  
> ROBLOX dropped.
>
> You win.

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
