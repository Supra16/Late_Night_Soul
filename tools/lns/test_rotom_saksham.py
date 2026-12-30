#!/usr/bin/env python3
"""Rotom Saksham checks: SAKSHAM's final PokAcmon, its assets, battle line and post-battle scene."""
import hashlib
import json
import re
import unittest
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parents[2]
LAB = ROOT / "data" / "maps" / "SakshamLabProto" / "scripts.inc"
ART = ROOT / "graphics" / "pokemon" / "rotom" / "saksham"
MANIFEST = ROOT / "docs" / "rotom-saksham-assets.json"
SOURCE = Path.home() / "Desktop" / "Pokemon Late Night Soul" / "rotom_saksham.webp"

MAX_LINE = 36
MAX_LINES_PER_PAGE = 3

SAKSHAM = "SAKSHAM"
SENDOUT_TEXT = "SAKSHAM: This is my masterpiece! Now I can finally automate my entire life with AI."
SENDOUT_SENTENCE = "This is my masterpiece! Now I can finally automate my entire life with AI."

AFTER_LABELS = [
    "SakshamLabProto_Text_SakshamAfter",
    "SakshamLabProto_Text_SakshamPlayerBond",
    "SakshamLabProto_Text_SakshamAI",
    "SakshamLabProto_Text_SakshamClaudeMax",
    "SakshamLabProto_Text_SakshamGallery",
]


def text(rel):
    return (ROOT / rel).read_text(encoding="utf-8")


def normalize(body):
    """Turn in-game control codes into plain prose (pages and lines become spaces)."""
    body = body.replace("\\p", " ").replace("\\l", " ").replace("\\n", " ")
    body = body.replace("$", "")
    return re.sub(r"\s+", " ", body).strip()


def pages(body):
    """Split a GBA string into pages, then lines, stripping control codes."""
    out = []
    for page in body.split("\\p"):
        lines = []
        for line in page.replace("\\l", "\\n").replace("$", "").split("\\n"):
            lines.append(line)
        out.append(lines)
    return out


def check_textbox(test, label, body):
    test.assertTrue(body.rstrip().endswith("$"), f"{label} must end with $")
    test.assertTrue(body.count("$") == 1, f"{label} must have exactly one $ terminator")
    for page in pages(body):
        test.assertLessEqual(len(page), MAX_LINES_PER_PAGE, f"{label} has a page with more than 3 lines")
        for line in page:
            test.assertLessEqual(len(line), MAX_LINE, f"{label} line too long ({len(line)}): {line!r}")


def parse_blocks(path):
    strings, commands = {}, {}
    current = None
    label_re = re.compile(r"^([A-Za-z_][A-Za-z0-9_]*)::?\s*$")
    line_re = re.compile(r'^\s*\.string "(.*)"\s*$')
    for raw in path.read_text(encoding="utf-8").splitlines():
        line = raw.split("@", 1)[0].rstrip()
        m = label_re.match(line)
        if m:
            current = m.group(1)
            strings[current] = []
            commands[current] = []
            continue
        if current is None or not line.strip():
            continue
        sm = line_re.match(line)
        if sm:
            strings[current].append(sm.group(1))
        else:
            commands[current].append(line.strip())
    return strings, commands


def trainer_block(trainer_id):
    raw = text("src/data/trainers.party")
    marker = f"=== {trainer_id} ==="
    start = raw.index(marker) + len(marker)
    end = raw.find("\n=== ", start)
    return raw[start:end if end != -1 else len(raw)]


def mon_blocks(block):
    """Split a trainer block into per-PokAcmon chunks."""
    lines = block.splitlines()
    header_end = 0
    for i, line in enumerate(lines):
        if re.match(r"^(Name|Class|Pic|Gender|Music|Items|Double Battle|AI|Party Size|Party):", line):
            header_end = i + 1
    chunks, current = [], []
    for line in lines[header_end:]:
        if not line.strip():
            if current:
                chunks.append(current)
                current = []
            continue
        current.append(line.rstrip())
    if current:
        chunks.append(current)
    return chunks


class RotomSakshamTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.strings, cls.commands = parse_blocks(LAB)
        cls.species_h = text("include/constants/species.h")
        cls.species_info = text("src/data/pokemon/species_info/gen_4_families.h")
        cls.graphics = text("src/data/graphics/pokemon.h")

    # ---------------------------------------------------------------- species
    def test_species_id_is_appended_after_existing_lns_species(self):
        self.assertRegex(self.species_h, r"SPECIES_ELECTIVIRE_MEGA = 1576")
        self.assertRegex(self.species_h, r"SPECIES_ROTOM_SAKSHAM = 1577")
        self.assertLess(
            self.species_h.index("SPECIES_ELECTIVIRE_MEGA"),
            self.species_h.index("SPECIES_ROTOM_SAKSHAM"),
        )
        self.assertLess(
            self.species_h.index("SPECIES_ROTOM_SAKSHAM"),
            self.species_h.index("\n    SPECIES_CUSTOM_END,"),
        )

    def test_species_info_is_inside_the_rotom_family_as_a_standalone_species(self):
        rotom_block = self.species_info.split("#if P_FAMILY_ROTOM", 1)[1].split("#endif //P_FAMILY_ROTOM", 1)[0]
        self.assertIn("[SPECIES_ROTOM_SAKSHAM]", rotom_block)
        # It comes after every vanilla Rotom form.
        for form in ("SPECIES_ROTOM", "SPECIES_ROTOM_HEAT", "SPECIES_ROTOM_WASH", "SPECIES_ROTOM_FROST", "SPECIES_ROTOM_FAN", "SPECIES_ROTOM_MOW"):
            self.assertIn(f"[{form}]", rotom_block)
        self.assertLess(rotom_block.index("[SPECIES_ROTOM_MOW]"), rotom_block.index("[SPECIES_ROTOM_SAKSHAM]"))
        entry = rotom_block.split("[SPECIES_ROTOM_SAKSHAM]", 1)[1].split("\n    },", 1)[0]
        for needle in (
            ".baseHP        = 50",
            ".baseAttack    = 65",
            ".baseDefense   = 107",
            ".baseSpeed     = 86",
            ".baseSpAttack  = 105",
            ".baseSpDefense = 107",
            ".types = MON_TYPES(TYPE_ELECTRIC, TYPE_GHOST)",
            "ABILITY_LEVITATE",
            '.speciesName = _("Sakbot")',
            "NATIONAL_DEX_ROTOM",
            ".frontPic = gMonFrontPic_RotomSaksham",
            ".frontPicSize = MON_COORDS_SIZE(64, 64)",
            ".frontPicYOffset = 0",
            ".backPic = gMonBackPic_RotomSaksham",
            ".backPicSize = MON_COORDS_SIZE(64, 64)",
            ".backPicYOffset = 0",
            ".palette = gMonPalette_RotomSaksham",
            ".iconSprite = gMonIcon_RotomSaksham",
            ".iconPalIndex = 0",
            "sRotomLevelUpLearnset",
            "sRotomTeachableLearnset",
            "ANIMCMD_FRAME(0, 20)",
            "ANIMCMD_FRAME(1, 20)",
        ):
            self.assertIn(needle, entry)
        # Standalone: no form change entry, so it never turns into another Rotom.
        self.assertNotIn("formSpeciesIdTable", entry)
        self.assertNotIn("formChangeTable", entry)
        self.assertNotIn("isMegaEvolution", entry)

    def test_graphics_declarations_point_at_the_rotom_saksham_assets(self):
        for needle in (
            'gMonFrontPic_RotomSaksham[] = INCGFX_U32("graphics/pokemon/rotom/saksham/anim_front.png", ".4bpp.smol")',
            'gMonPalette_RotomSaksham[] = INCGFX_U16("graphics/pokemon/rotom/saksham/normal.pal", ".gbapal")',
            'gMonBackPic_RotomSaksham[] = INCGFX_U32("graphics/pokemon/rotom/saksham/back.png", ".4bpp.smol")',
            'gMonIcon_RotomSaksham[] = INCGFX_U8("graphics/pokemon/rotom/saksham/icon.png", ".4bpp")',
        ):
            self.assertIn(needle, self.graphics)

    # ----------------------------------------------------------------- assets
    def test_battle_assets_follow_native_format(self):
        front = Image.open(ART / "anim_front.png")
        back = Image.open(ART / "back.png")
        icon = Image.open(ART / "icon.png")

        self.assertEqual(front.size, (64, 128))
        self.assertEqual(back.size, (64, 64))
        self.assertEqual(icon.size, (32, 64))
        for image in (front, back, icon):
            self.assertEqual(image.mode, "P")
            self.assertLessEqual(max(image.getdata()), 15)

        # Shared 16-color battle palette, index 0 transparent.
        self.assertEqual(front.info["transparency"], 0)
        self.assertEqual(back.info["transparency"], 0)
        self.assertEqual(front.getpalette(), back.getpalette())
        pal_lines = (ART / "normal.pal").read_text(encoding="ascii").splitlines()
        self.assertEqual(pal_lines[:3], ["JASC-PAL", "0100", "16"])
        self.assertEqual(len(pal_lines[3:]), 16)
        for line in pal_lines[3:]:
            self.assertEqual(len(line.split()), 3)
            self.assertTrue(all(0 <= int(v) <= 248 and int(v) % 8 == 0 for v in line.split()), line)

        # Two 64x64 frames, with the second one shifted up a pixel (hover bob).
        frame0 = front.crop((0, 0, 64, 64))
        frame1 = front.crop((0, 64, 64, 128))
        self.assertEqual(frame1.tobytes(), frame0.crop((0, 1, 64, 64)).tobytes() + bytes(64))
        self.assertGreater(sum(v != 0 for v in frame0.getdata()), 1000)
        self.assertGreater(sum(v != 0 for v in back.getdata()), 1000)
        bbox = frame0.point(lambda v: 255 if v else 0).getbbox()
        self.assertEqual(bbox, (5, 1, 58, 63))
        self.assertEqual(back.point(lambda v: 255 if v else 0).getbbox(), (5, 1, 58, 63))

        # Icon: two 32x32 frames for shared icon palette 0, index 0 transparent in game.
        icon0 = icon.crop((0, 0, 32, 32))
        icon1 = icon.crop((0, 32, 32, 64))
        self.assertEqual(icon1.tobytes(), icon0.crop((0, 1, 32, 32)).tobytes() + bytes(32))
        self.assertGreater(sum(v != 0 for v in icon0.getdata()), 100)
        self.assertLessEqual(max(icon0.getdata()), 15)

    def test_manifest_hashes_match_the_files_and_the_original_art_is_untouched(self):
        manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
        self.assertEqual(manifest["palette_entries"], 16)
        self.assertEqual(manifest["transparent_index"], 0)
        self.assertEqual(manifest["size"], [64, 64])
        self.assertEqual(manifest["front_framing"]["source_opaque_bbox"], [153, 77, 883, 934])
        self.assertEqual(manifest["front_framing"]["frames"], 2)
        for name, digest in manifest["outputs"].items():
            self.assertEqual(hashlib.sha256((ART / name).read_bytes()).hexdigest(), digest, name)
        for name, digest in manifest["sources"].items():
            source = SOURCE
            if not source.exists():
                if name == "rotom_saksham.webp":
                    self.skipTest("original user art is not present on this machine")
            self.assertEqual(hashlib.sha256(source.read_bytes()).hexdigest(), digest)
        # The source file is the user's Desktop art, unchanged.
        if SOURCE.exists():
            self.assertEqual(
                hashlib.sha256(SOURCE.read_bytes()).hexdigest(),
                "dce04cbc26fc27cc2919c884aa2b21fa024a9e7a295adcb78274ced10fe2055e",
            )

    # ----------------------------------------------------------------- trainer
    def test_sakshams_party_ends_with_rotom_saksham(self):
        block = trainer_block("TRAINER_FLANNERY_1")
        self.assertIn("Name: SAKSHAM", block)
        self.assertIn("Pic: Saksham", block)
        self.assertNotIn("Bouffalant", block)
        mons = mon_blocks(block)
        self.assertEqual(len(mons), 6, mons)
        species = [m[0].split("@")[0].strip() for m in mons]
        self.assertEqual(species, ["Klefki", "Beheeyem", "Dachsbun", "Bisharp", "Dusknoir", "Rotom Saksham"])
        last = "\n".join(mons[-1])
        self.assertIn("Rotom Saksham @ Sitrus Berry", last)
        self.assertIn("Level: 33", last)
        self.assertIn("IVs: 30 HP / 30 Atk / 30 Def / 30 SpA / 30 SpD / 30 Spe", last)
        for move in ("- Thunderbolt", "- Shadow Ball", "- Will O Wisp", "- Hex"):
            self.assertIn(move, last)
        # Levels across the team.
        levels = [int(re.search(r"Level: (\d+)", "\n".join(m)).group(1)) for m in mons]
        self.assertEqual(levels, [28, 29, 29, 30, 30, 33])
        # The vanilla moves and earlier team members are preserved.
        joined = block
        for move in ("Draining Kiss", "Psybeam", "Play Rough", "Night Slash", "Shadow Punch"):
            self.assertIn(move, joined)

    def test_lab_party_shortcut_spares_only_saksham(self):
        src = text("src/lns_trainer_custom.c")
        body = src.split("void LNS_TryShortenTestParty", 1)[1].split("void LNS_MoveLastPartyMonToFront", 1)[0]
        self.assertIn("MAP_GROUP(MAP_SAKSHAM_LAB_PROTO)", body)
        self.assertIn("MAP_NUM(MAP_SAKSHAM_LAB_PROTO)", body)
        self.assertIn("trainerNum != TRAINER_FLANNERY_1", body)
        first_if = body.split("if (gSaveBlock1Ptr->location.mapGroup", 1)[1].split("{", 1)[0]
        self.assertIn("trainerNum != TRAINER_FLANNERY_1", first_if)
        # Existing Sid tester shortcut is untouched.
        self.assertIn("trainerNum != TRAINER_BRAWLY_1 || !FlagGet(FLAG_GYM2_TESTER_TEAM_GIVEN)", body)

    # ------------------------------------------------------- battle send-out
    def test_send_out_line_is_exact_and_fits_the_battle_textbox(self):
        msg = text("src/battle_message.c")
        m = re.search(r"\[STRINGID_SAKSHAM_ROTOM_SENDOUT\]\s*=\s*COMPOUND_STRING\(\"((?:[^\"\\]|\\.)*)\"\)", msg)
        self.assertIsNotNone(m, "missing STRINGID_SAKSHAM_ROTOM_SENDOUT table entry")
        raw = m.group(1)
        self.assertEqual(normalize(raw), SENDOUT_TEXT)
        self.assertIn(SENDOUT_SENTENCE, normalize(raw))
        check_textbox(self, "STRINGID_SAKSHAM_ROTOM_SENDOUT", raw + "$")
        self.assertIn("STRINGID_SAKSHAM_ROTOM_SENDOUT", text("include/constants/battle_string_ids.h"))
        ids = text("include/constants/battle_string_ids.h")
        self.assertLess(ids.index("STRINGID_SAKSHAM_ROTOM_SENDOUT"), ids.index("STRINGID_COUNT"))

    def test_send_out_battle_script_prints_and_waits(self):
        scripts = text("data/battle_scripts_1.s")
        body = scripts.split("BattleScript_SakshamRotomSendOut::", 1)[1].split("\n\n", 1)[0]
        self.assertIn("printstring STRINGID_SAKSHAM_ROTOM_SENDOUT", body)
        self.assertIn("waitmessage B_WAIT_TIME_LONG", body)
        self.assertIn("return", body)
        self.assertNotIn("goto", body)

    def test_switch_in_hook_is_once_per_battle_and_only_for_sakshams_rotom(self):
        header = text("include/constants/battle_switch_in.h")
        enum = header.split("enum SwitchInFirstEventBlock", 1)[1].split("};", 1)[0]
        self.assertIn("FIRST_EVENT_BLOCK_SAKSHAM_ROTOM", enum)
        self.assertLess(enum.index("FIRST_EVENT_BLOCK_SAKSHAM_ROTOM"), enum.index("FIRST_EVENT_BLOCK_NIHAAL_GYM"))
        self.assertIn("FIRST_EVENT_BLOCK_COUNT", enum)

        battle_h = text("include/battle.h")
        self.assertRegex(battle_h, r"u8 sakshamRotomSendOutShown;[^\n]*")

        switch = text("src/battle_switch_in.c")
        case = switch.split("case FIRST_EVENT_BLOCK_SAKSHAM_ROTOM:", 1)[1].split("case FIRST_EVENT_BLOCK_NIHAAL_GYM:", 1)[0]
        self.assertIn("gBattleStruct->eventState.battlerSwitchIn++;", case)
        self.assertNotIn("BattleScriptCall(BattleScript_SakshamRotomSendOut);", case)

        scripts = text("data/battle_scripts_1.s")
        self.assertIn("callnative LNS_TrySakshamRotomSendOutFainted\n\tprintstring STRINGID_SWITCHINMON", scripts)
        self.assertIn("callnative LNS_TrySakshamRotomSendOutAttacker\n\tprintstring STRINGID_SWITCHINMON", scripts)

        custom = text("src/lns_trainer_custom.c")
        self.assertIn("extern const u8 BattleScript_SakshamRotomSendOut[];", custom)
        self.assertIn("gBattleStruct->sakshamRotomSendOutShown = TRUE;", custom)
        self.assertIn("BattleScriptCall(BattleScript_SakshamRotomSendOut);", custom)
        self.assertIn("u32 LNS_AdjustSakshamSwitchIn(", custom)
        fn = custom.split("bool32 LNS_IsSakshamRotomSendOut(enum BattlerId battler)", 1)[1].split("}", 1)[0]
        self.assertIn("BATTLE_TYPE_TRAINER", fn)
        self.assertIn("GetOpposingTrainerId(battler) == TRAINER_FLANNERY_1", fn)
        self.assertIn("gBattleMons[battler].species == SPECIES_ROTOM_SAKSHAM", fn)
        self.assertIn("bool32 LNS_IsSakshamRotomSendOut(enum BattlerId battler);", text("include/lns_trainer_custom.h"))
        self.assertIn("LNS_AdjustSakshamSwitchIn(", text("src/battle_ai_switch.c"))
        self.assertIn("LNS_AdjustSakshamSwitchIn(", text("src/battle_controller_opponent.c"))

    # ------------------------------------------------------ post-battle scene
    def test_defeat_scene_has_every_story_beat_in_order(self):
        joined = {label: "".join(self.strings[label]) for label in AFTER_LABELS}
        for label, body in joined.items():
            check_textbox(self, label, body)

        after = joined["SakshamLabProto_Text_SakshamAfter"]
        for phrase in ("shouldn't be possible", "AI optimally train", "maximize my whole team", "agents", "setup", "begging"):
            self.assertIn(phrase, after, phrase)

        bond = joined["SakshamLabProto_Text_SakshamPlayerBond"]
        self.assertTrue(bond.startswith("{PLAYER}: "))
        for phrase in ("no setup", "No agents", "bond with me", "strength to reach our goals"):
            self.assertIn(phrase, bond, phrase)

        ai = joined["SakshamLabProto_Text_SakshamAI"]
        for phrase in ("overestimated AI", "no substitute for", "human connections"):
            self.assertIn(phrase, ai, phrase)

        claude = joined["SakshamLabProto_Text_SakshamClaudeMax"]
        for phrase in ("Every agent in town", "Claude Max", "cancelling it"):
            self.assertIn(phrase, claude, phrase)

        gallery = joined["SakshamLabProto_Text_SakshamGallery"]
        for phrase in ("GALLERY", "100-dollar", "bribe", "refused", "The admin was named SAI", "group benefactor"):
            self.assertIn(phrase, gallery, phrase)

        # Every SAKSHAM line in the scene is attributed to him (he speaks first, the player answers, he resumes).
        for label in ("SakshamLabProto_Text_SakshamAfter", "SakshamLabProto_Text_SakshamAI",
                      "SakshamLabProto_Text_SakshamClaudeMax", "SakshamLabProto_Text_SakshamGallery"):
            self.assertTrue(joined[label].startswith("SAKSHAM: "), label)

    def test_defeat_script_plays_scene_then_keeps_the_prototype_end_and_warp(self):
        cmd = "\n".join(self.commands["SakshamLabProto_EventScript_SakshamDefeated"])
        order = [
            "setvar VAR_LAB_SAKSHAM_DEFEATED, 1",
            "msgbox SakshamLabProto_Text_SakshamAfter, MSGBOX_DEFAULT",
            "msgbox SakshamLabProto_Text_SakshamPlayerBond, MSGBOX_DEFAULT",
            "msgbox SakshamLabProto_Text_SakshamAI, MSGBOX_DEFAULT",
            "msgbox SakshamLabProto_Text_SakshamClaudeMax, MSGBOX_DEFAULT",
            "msgbox SakshamLabProto_Text_SakshamGallery, MSGBOX_DEFAULT",
        ]
        positions = []
        for line in order:
            self.assertIn(line, cmd)
            positions.append(cmd.index(line))
        self.assertEqual(positions, sorted(positions))
        script = LAB.read_text(encoding="utf-8")
        defeated = script.split("SakshamLabProto_EventScript_SakshamDefeated::", 1)[1].replace("\r\n", "\n")
        raw_lines = [line.strip() for line in defeated.lstrip("\n").splitlines()]
        expected = order + ["SakshamLabProto_EventScript_ProtoOver:"]
        self.assertEqual(
            raw_lines[:len(expected)],
            expected,
            "the scene must play in order and fall straight through to ProtoOver",
        )
        self.assertLess(script.index(order[-1]), script.index("SakshamLabProto_EventScript_ProtoOver:"))

        proto = "\n".join(self.commands["SakshamLabProto_EventScript_ProtoOver"])
        for line in (
            "msgbox SakshamLabProto_Text_ProtoOver, MSGBOX_DEFAULT",
            "msgbox SakshamLabProto_Text_WarpHome, MSGBOX_YESNO",
            "goto_if_eq VAR_RESULT, NO, SakshamLabProto_EventScript_StayHere",
            "warp MAP_LITTLEROOT_TOWN_BRENDANS_HOUSE_2F, 7, 2",
            "waitstate",
            "release",
            "end",
        ):
            self.assertIn(line, proto)
        stay = "\n".join(self.commands["SakshamLabProto_EventScript_StayHere"])
        self.assertIn("release", stay)
        self.assertIn("end", stay)

        battle = "\n".join(self.commands["SakshamLabProto_EventScript_Saksham"])
        self.assertIn(
            "trainerbattle_single TRAINER_FLANNERY_1, SakshamLabProto_Text_SakshamIntro, "
            "SakshamLabProto_Text_SakshamDefeat, SakshamLabProto_EventScript_SakshamDefeated",
            battle,
        )
        self.assertIn("goto SakshamLabProto_EventScript_ProtoOver", battle)
        # Existing intro/defeat/end text is unchanged.
        self.assertEqual(
            "".join(self.strings["SakshamLabProto_Text_SakshamIntro"]),
            "SAKSHAM: …You're wet, I see.\\pDon't be scared. Statistically\\nyou could never win.$",
        )
        self.assertEqual(
            "".join(self.strings["SakshamLabProto_Text_SakshamDefeat"]),
            "Checkmate… for me.$",
        )
        self.assertEqual(
            "".join(self.strings["SakshamLabProto_Text_ProtoOver"]),
            "This is the end of the\\nSAKSHAM LAB prototype.$",
        )
        self.assertEqual(
            "".join(self.strings["SakshamLabProto_Text_WarpHome"]),
            "Warp back to your bedroom?$",
        )

    def test_old_placeholder_after_line_is_gone(self):
        after = "".join(self.strings["SakshamLabProto_Text_SakshamAfter"])
        self.assertNotIn("BOX PLUS MINUS", after)
        self.assertNotIn("ROBLOX", after)
        self.assertNotIn("BOX PLUS MINUS", text("DIALOGUE.md").split("### SAKSHAM\n", 1)[1].split("## Sid (gym 2)", 1)[0])

    # ---------------------------------------------------------------- docs
    def test_dialogue_md_and_owning_doc_are_updated(self):
        dialogue = text("DIALOGUE.md")
        section = dialogue.split("### SAKSHAM\n", 1)[1].split("## Sid (gym 2)", 1)[0]
        for needle in (
            "ROTOM SAKSHAM",
            "SPECIES_ROTOM_SAKSHAM",
            "This is my masterpiece!",
            "Now I can finally automate my entire",
            "life with AI.",
            "No, no, no",
            "shouldn't be possible",
            "What agents are you running?!",
            "What's your setup?!",
            "{PLAYER}: There's no setup.",
            "overestimated AI",
            "no substitute for",
            "human connections",
            "Claude Max",
            "cancelling it",
            "THE GALLERY approached me too.",
            "100-dollar",
            "bribe",
            "named SAI",
            "group benefactor",
            "$100 bribe",
            "docs/rotom-saksham.md",
        ):
            self.assertIn(needle, section, needle)
        self.assertNotIn("BOUFFALANT", section)

        doc = (ROOT / "docs" / "rotom-saksham.md").read_text(encoding="utf-8")
        for needle in (
            "SPECIES_ROTOM_SAKSHAM",
            "TRAINER_FLANNERY_1",
            "LNS_TryShortenTestParty",
            "FIRST_EVENT_BLOCK_SAKSHAM_ROTOM",
            "STRINGID_SAKSHAM_ROTOM_SENDOUT",
            "rotom_saksham.webp",
            "docs/rotom-saksham-assets.json",
            "tools/lns/build_rotom_saksham.py",
            "Claude Max",
            "SAI",
            "benefactor",
            "DIALOGUE.md",
        ):
            self.assertIn(needle, doc, needle)


if __name__ == "__main__":
    unittest.main()
