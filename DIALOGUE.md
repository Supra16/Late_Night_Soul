# Custom dialogue tracker

This document tracks the custom dialogue currently written for the demo.
The game scripts are the source of truth: update this document when changing
dialogue in the game. Text inherited unchanged from Pokémon Emerald is not
reproduced in full here. `{PLAYER}` represents the player's name.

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
> Out of my way, I'm chasing NIGGAAL  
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

### Nihaal gym — Speed effect

**String:** `STRINGID_NIHAAL_GYM_ANKLES` in `src/battle_message.c`

> {Pokémon}'s ankles hurt!  
> It's slowing down!
