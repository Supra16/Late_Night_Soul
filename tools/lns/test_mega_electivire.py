"""Starter, scientist gift, custom Mega and source-art regressions."""
from pathlib import Path
import hashlib
import json
import re
import unittest
from PIL import Image

ROOT=Path(__file__).resolve().parents[2]


def text(path):
    return (ROOT/path).read_text(encoding="utf-8")


class ElectivireTests(unittest.TestCase):
    def test_starter_previews_and_gifts_use_elekid_and_trapinch(self):
        lab=text("data/maps/LittlerootTown_ProfessorBirchsLab/scripts.inc")
        self.assertIn("LateNightOpening_EventScript_Elekid::\n\tsetvar VAR_TEMP_0, SPECIES_ELEKID",lab)
        self.assertIn("LateNightOpening_EventScript_Trapinch::\n\tsetvar VAR_TEMP_0, SPECIES_TRAPINCH",lab)
        self.assertNotIn("SPECIES_GRUBBIN",lab)
        self.assertNotIn("SPECIES_SANDILE",lab)
        self.assertIn("showmonpic VAR_TEMP_0",lab)
        self.assertIn("givemon VAR_TEMP_0, 10",lab)
        self.assertIn("copyvar VAR_UNUSED_0x40F7, VAR_TEMP_0",lab)

    def test_rival_uses_updated_trio_and_recognizes_legacy_choices(self):
        rival=text("data/maps/Route103/scripts.inc")
        self.assertIn("SPECIES_TRAPINCH, Route103_EventScript_SuryaCubchoo",rival)
        self.assertIn("SPECIES_ELEKID, Route103_EventScript_SuryaTrapinch",rival)
        self.assertIn("SPECIES_CUBCHOO, Route103_EventScript_SuryaElekid",rival)
        parties=text("src/data/trainers.party")
        self.assertIn("\nTrapinch\nLevel: 10",parties)
        self.assertIn("\nElekid\nLevel: 10",parties)
        native=text("src/field_specials.c").split("u16 LateNightFindOriginalStarter(void)",1)[1].split("void LateNightUpdateMewtwoMoves",1)[0]
        for family in ("ELEKID","ELECTABUZZ","ELECTIVIRE","TRAPINCH","VIBRAVA","FLYGON","GRUBBIN","SANDILE"):
            self.assertIn("case SPECIES_"+family+":",native)
        self.assertIn("MON_DATA_MET_LEVEL) == 100",native)

    def test_ids_append_without_reusing_existing_custom_species_items_or_flags(self):
        species=text("include/constants/species.h")
        for name,value in (("ICEBEARD",1573),("GLACIARR",1574),("ELECTIVIRE_MEGA",1576)):
            self.assertRegex(species,rf"SPECIES_{name}\s*=\s*{value}\b")
        items=text("include/constants/items.h")
        self.assertIn("ITEM_ELECTIVIRITE = 884",items)
        self.assertIn("ITEM_SURYA_SHARED_CALENDAR = 883",items)
        flags=text("include/constants/flags.h")
        self.assertRegex(flags,r"FLAG_LNS_ELECTIVIRE_GIFT_RECEIVED\s+0x27D\b")
        self.assertNotIn("FLAG_UNUSED_0x27D",flags)

    def test_scientist_gift_is_independent_from_old_mewtwo_and_keeps_secret_fridge(self):
        source=text("data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc")
        gift=source.split("LateNight_EventScript_SecretFridge::",1)[0]
        self.assertIn("FLAG_LNS_ELECTIVIRE_GIFT_RECEIVED",gift)
        self.assertNotIn("FLAG_TEERTH_MEWTWO_GIFT_RECEIVED",gift)
        self.assertNotIn("givemon SPECIES_MEWTWO",gift)
        self.assertIn("givemon SPECIES_ELECTIVIRE, 100, item=ITEM_ELECTIVIRITE",gift)
        self.assertIn("MON_GIVEN_TO_PARTY",gift)
        self.assertIn("MON_GIVEN_TO_PC",gift)
        self.assertIn("checkitemspace ITEM_MEGA_RING",gift)
        self.assertIn("additem ITEM_MEGA_RING",gift)
        self.assertIn("givemon SPECIES_MEWTWO",source.split("LateNight_EventScript_SecretFridge::",1)[1])
        self.assertNotIn("special LateNightUpdateMewtwoMoves",gift)

    def test_gift_flag_is_set_only_after_receipt_and_ring_space_checked_before_gift(self):
        source=text("data/maps/LittlerootTown_BrendansHouse_1F/scripts.inc")
        pre=source.split("LateNight_EventScript_MauvilleGiftDone:",1)[0]
        self.assertNotIn("setflag FLAG_LNS_ELECTIVIRE_GIFT_RECEIVED",pre)
        self.assertLess(pre.index("checkitemspace ITEM_MEGA_RING"),pre.index("call LateNight_EventScript_GiveElectivireMon"))
        self.assertIn("goto_if_eq VAR_RESULT, FALSE, LateNight_EventScript_NoMegaRingSpace",pre)
        self.assertIn("goto_if_set FLAG_LNS_ELECTIVIRE_GIFT_RECEIVED, LateNight_EventScript_MauvilleWarp",pre)

    def test_mega_routes_back_on_faint_and_battle_end(self):
        changes=text("src/data/pokemon/form_change_tables.h")
        table=changes.split("sElectivireFormChangeTable[]",1)[1].split("};",1)[0]
        self.assertIn("FORM_CHANGE_BATTLE_MEGA_EVOLUTION_ITEM, SPECIES_ELECTIVIRE_MEGA, ITEM_ELECTIVIRITE",table)
        self.assertIn("FORM_CHANGE_FAINT, SPECIES_ELECTIVIRE",table)
        self.assertIn("FORM_CHANGE_END_BATTLE, SPECIES_ELECTIVIRE",table)
        forms=text("src/data/pokemon/form_species_tables.h")
        self.assertIn("sElectivireFormSpeciesIdTable",forms)

    def test_native_sprite_format_and_shared_palette(self):
        folder=ROOT/"graphics/pokemon/electivire/mega"
        front=Image.open(folder/"front.png")
        back=Image.open(folder/"back.png")
        for image in (front,back):
            self.assertEqual(image.size,(64,64))
            self.assertEqual(image.mode,"P")
            self.assertLessEqual(max(image.getdata()),15)
            self.assertEqual(image.info["transparency"],0)
            self.assertGreater(sum(v!=0 for v in image.getdata()),500)
        self.assertEqual(front.getpalette(),back.getpalette())
        self.assertEqual(len((folder/"normal.pal").read_text().splitlines()[3:]),16)
        mega=text("src/data/pokemon/species_info/gen_1_families.h").split("[SPECIES_ELECTIVIRE_MEGA]",1)[1].split("#endif //P_MEGA_EVOLUTIONS",1)[0]
        self.assertIn(".isMegaEvolution = TRUE",mega)
        self.assertIn("ANIMCMD_FRAME(0, 1)",mega)
        self.assertNotIn("ANIMCMD_FRAME(1,",mega)

    def test_original_user_art_has_not_been_modified(self):
        manifest=json.loads(text("docs/mega-electivire-assets.json"))
        source=Path.home()/"Desktop/Pokemon Late Night Soul"
        for name,expected in manifest["sources"].items():
            self.assertEqual(hashlib.sha256((source/name).read_bytes()).hexdigest(),expected)

    def test_mega_back_preserves_aspect_and_large_battle_size_without_side_crop(self):
        folder=ROOT/"graphics/pokemon/electivire"
        def bounds(path):
            image=Image.open(path)
            return image.point(lambda v:255 if v else 0).getbbox()
        back=bounds(folder/"mega/back.png")
        normal=bounds(folder/"back.png")
        self.assertGreaterEqual(back[0],1)
        self.assertLessEqual(back[2],63)
        self.assertEqual(back,(1,18,63,48))
        manifest=json.loads(text("docs/mega-electivire-assets.json"))
        self.assertEqual(manifest["back_framing"]["source_upper_fraction"],0.56)
        self.assertEqual(manifest["back_framing"]["reference_bounds"],[0,11,64,55])
        self.assertEqual(manifest["back_framing"]["battle_y_offset"],0)
        self.assertEqual(manifest["back_framing"]["fit"],"aspect-correct-wide-render")
        self.assertEqual(manifest["back_framing"]["render_scale"],2)
        source_w,source_h=manifest["back_framing"]["source_upper_size"]
        width,height=back[2]-back[0],back[3]-back[1]
        self.assertAlmostEqual(width/height,source_w/source_h,delta=0.04)
        self.assertGreaterEqual(height*2,60)
        self.assertEqual(width*2,124)
        self.assertTrue(manifest["back_framing"]["full_width_preserved"])
        mega=text("src/data/pokemon/species_info/gen_1_families.h").split("[SPECIES_ELECTIVIRE_MEGA]",1)[1].split("#endif //P_MEGA_EVOLUTIONS",1)[0]
        self.assertIn(".backPicSize = MON_COORDS_SIZE(64, 64)",mega)
        self.assertIn(".backPicYOffset = 0",mega)

    def test_back_fitter_keeps_both_edges_instead_of_center_cropping(self):
        from tools.lns.build_mega_electivire import fit_back_frame
        art=Image.new("RGBA",(200,100),(0,255,0,255))
        art.paste((255,0,0,255),(0,0,10,100))
        art.paste((0,0,255,255),(190,0,200,100))
        frame=fit_back_frame(art)
        for actual,expected in zip(frame.getpixel((1,40)),(255,0,0,255)):
            self.assertAlmostEqual(actual,expected,delta=2)
        for actual,expected in zip(frame.getpixel((62,40)),(0,0,255,255)):
            self.assertAlmostEqual(actual,expected,delta=2)
        self.assertEqual(frame.getpixel((0,40))[3],0)
        self.assertEqual(frame.getpixel((63,40))[3],0)
        self.assertEqual(frame.getchannel("A").getbbox(),(1,17,63,48))

    def test_large_render_uses_loaded_art_for_both_views_without_mutating_animations(self):
        native=text("src/electivire_back_render.c")
        self.assertIn("!gMain.inBattle",native)
        self.assertIn("!IsOnPlayerSide(b)",native)
        self.assertIn("behindSubstitute",native)
        self.assertIn("battlerData[b].loadedSpecies == SPECIES_ELECTIVIRE_MEGA",native)
        self.assertNotIn("GetBattlerVisualSpecies(b)",native)
        self.assertIn("i == OAM_MATRIX_COUNT",native)
        self.assertNotIn("AllocOamMatrix",native)
        self.assertNotIn("SetOamMatrix",native)
        sprite=text("src/sprite.c")
        self.assertIn("matrices | wideMatrixMask",sprite)
        self.assertIn("gMain.oamBuffer[base + 0].affineParam = wideMatrices[i].a",sprite)

    def test_mega_transition_keeps_scaled_art_off_native_background(self):
        script=text("data/battle_anim_scripts.s").split(
            "gBattleAnimGeneral_ElectivireMegaEvolution::",1)[1].split("MegaEvolutionParticles:",1)[0]
        self.assertNotIn("monbg",script)
        self.assertIn("AnimTask_ElectivireMegaSwap",script)
        self.assertNotIn("AnimTask_HideSwapSprite",script)
        self.assertIn("gBattleAnimGeneral_ElectivireMegaEvolution",text("src/battle_anim.c"))
        gfx=text("src/battle_gfx_sfx_util.c")
        self.assertIn("battlerData[battler].loadedSpecies = species",gfx)
        self.assertIn("battlerData[battlerAtk].loadedSpecies = targetSpecies",gfx)

    def test_front_is_modestly_enlarged_and_anchored_to_platform(self):
        framing=json.loads(text("docs/mega-electivire-assets.json"))["front_framing"]
        self.assertEqual(framing["render_scale"],1.25)
        self.assertEqual(framing["render_y_shift"],-8)
        self.assertEqual(framing["feet_texture_row"],62)
        native=text("src/electivire_back_render.c")
        self.assertIn("matrix->d = original.d * 4 / 5",native)
        self.assertIn("draw->y -= 8",native)
        self.assertNotIn("draw->y += -top",native)

    def test_cleaned_assets_match_recorded_conversion_outputs(self):
        folder=ROOT/"graphics/pokemon/electivire/mega"
        manifest=json.loads(text("docs/mega-electivire-assets.json"))
        expected=manifest["outputs"]
        for name,sha in expected.items():
            self.assertEqual(hashlib.sha256((folder/name).read_bytes()).hexdigest(),sha)
        self.assertEqual(manifest["conversion"]["resize"],"lanczos")
        self.assertFalse(manifest["conversion"]["dither"])

    def test_area_reduction_preserves_thin_color_information_instead_of_aliasing(self):
        from tools.lns.build_mega_electivire import resize_art
        art=Image.new("RGBA",(8,8))
        art.putdata([(255,0,0,255) if (x+y)%2 else (0,0,255,255)
                     for y in range(8) for x in range(8)])
        reduced=resize_art(art,(2,2))
        for r,g,b,a in reduced.getdata():
            self.assertGreater(r,90)
            self.assertGreater(b,90)
            self.assertLess(r,170)
            self.assertLess(b,170)
            self.assertEqual(a,255)

    def test_cleanup_removes_only_detached_alpha_specks_not_body_highlights(self):
        import numpy as np
        from tools.lns.build_mega_electivire import remove_alpha_specks
        mask=np.zeros((12,12),dtype=bool)
        mask[2:7,2:7]=True
        mask[2,7]=True # connected one-pixel spike must survive
        mask[9,9]=True
        mask[9,10]=True
        result=remove_alpha_specks(mask)
        self.assertEqual(int(result.sum()),26)
        self.assertTrue(result[2,7])
        self.assertFalse(result[9,9])

    def test_palette_retains_reference_silver_white_and_dark_outline_roles(self):
        from tools.lns.build_mega_electivire import ART_COLORS
        self.assertEqual(len(ART_COLORS),15)
        self.assertEqual(len(set(ART_COLORS)),15)
        self.assertTrue(all(c%8==0 for rgb in ART_COLORS for c in rgb))
        for name in ("front.png","back.png"):
            image=Image.open(ROOT/"graphics/pokemon/electivire/mega"/name)
            counts=image.getcolors()
            for index in (1,13,14,15):
                self.assertGreater(sum(n for n,i in counts if i==index),0)
            alpha=image.convert("RGBA").getchannel("A")
            self.assertLessEqual(set(alpha.getdata()),{0,255})


if __name__=="__main__":
    unittest.main()
