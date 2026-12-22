;Kilshon / Kachlilit (2026-12-22): one AGM-45 Shrike with a booster on the lifting rail of a turretless M4A1. Stage files: Desktop\Blender KK\Kilshon
;The rail goes up (30 degrees) and the support frame lies down on the glacis when the machine stands; it folds when it drives, no shot while it is down. The flags are those of the Pereh: the engine has room for 128 names only.
;The missile on the rail is the bone missile00 (the engine hides it at the shot); the carrier takes over at the same place, climbs along the rail's line by its clip kilshon_start and drops the booster
;at the second stage (missile_settings2.inc). From then on its own seeker looks for working radars: markers proj_point_*_antirad, which vanish while a radar is off.
{"kilshon_idf"
	("m60_sound")
	{on spawn
		{add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
		{set "pereh_mov" 0}
		{weapon_work "gun2" 0}
		{delay 2 "pereh_up" {call "pereh_raise"}}
	}
	{on move on
		{set "pereh_mov" 1}
		{kill_delay "pereh_up"}
		{kill_delay "pereh_ready"}
		{weapon_work "gun2" 0}
		{ani_play "deploy" -1 resume}
	}
	{on move off
		{set "pereh_mov" 0}
		{delay 1.5 "pereh_up" {call "pereh_raise"}}
	}
	{on "pereh_raise"
		{if not "pereh_mov"
			{ani_play "deploy" 1 resume}
			{delay 7.2 "pereh_ready" {weapon_work "gun2" 1}}
		}
	}
	{on fire "gun2"
		{ani_play "fire"}
		{spawn "dust_shot_big_2" "basis"}
		{spawn "startsmoke_big" "tail00" x}
		{spawn "agm45_shrike_carrier" "launch00" x}
		("cw_check_shooting" weap_id(gun2))
	}
}
