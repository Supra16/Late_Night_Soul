	.align 2
voicegroup_nihaal_battle_theme:
	voice_directsound 60, 0, DirectSoundWaveData_NihaalBattleTheme, 255, 0, 255, 0

mus_nihaal_battle_theme_track:
	.byte KEYSH, 0
	.byte TEMPO, 75
	.byte VOICE, 0
	.byte VOL, 110
	.byte TIE, Cn3, v127
mus_nihaal_battle_theme_wait:
	.byte W96
	.byte GOTO
	.4byte mus_nihaal_battle_theme_wait

	.align 2
mus_nihaal_battle_theme:
	.byte 1, 0, 1, 0
	.4byte voicegroup_nihaal_battle_theme
	.4byte mus_nihaal_battle_theme_track
