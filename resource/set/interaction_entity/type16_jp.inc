; type16_jp.inc: Type 16 MCV of Japan (1 Jan 2027): sounds of the Stryker, the loader mans the 12.7 mm gun (as on m1128)
{"type16_jp"
	{on spawn
		{add_view "flash_gun_big" "flashbarrel2" "Foresight1"}
		{add_view "flash_gun_small" "flashbarrel3" "Foresight3"}
		{add_view "zenit_gilz" "shells_we" "fxshell"}
	}
	{on fire "mgun"
		{view show "shells_we"}
		{view start "shells_we"}
		{delay 0.2 {view stop "shells_we"}}
	}
	("zpu_params" gunner(gunner2) zpu_mgun(mgun1) anim(into_hatch_m1128) pose(seat_gunner_stand))
	("stryker_sound")
}
