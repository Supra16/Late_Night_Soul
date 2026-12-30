SuryaCalendar_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SuryaSecret_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, SuryaSecret_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SuryaSecret_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, SuryaSecret_OnResume
	map_script MAP_SCRIPT_ON_RETURN_TO_FIELD, SuryaSecret_OnResume
	.byte 0

	.include "data/scripts/surya_calendar.inc"
