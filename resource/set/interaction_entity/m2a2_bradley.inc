;M2A2 Bradley and M2A2 ODS-SA (2026-12-23). Sounds, 25 mm gun and TOW come from the prop "bredly" (tanks_modern_usa.inc). Stage files: Desktop\Blender KK\M2A2 Bradley
;The TOW launcher lies folded along the left side of the turret while the machine drives and goes up two seconds after it has stopped; no missile leaves the folded box. Clip "tow": first frame = raised, last = folded.
;A short move (under 1.2 s) does not fold it. No flags are used: the engine has room for 128 names only.
(define "m2a2_tow"
	{on spawn
		{ani_wind "tow" begin}
	}
	{on move on
		{kill_delay "tow_up"}
		{kill_delay "tow_ready"}
		{delay 1.2 "tow_down"
			{weapon_work "gun2" 0}
			{ani_play "tow" 1 resume}
		}
	}
	{on move off
		{kill_delay "tow_down"}
		{delay 0.8 "tow_up"
			{ani_play "tow" -1 resume}
			{delay 2.1 "tow_ready"
				{weapon_work "gun2" 1}
			}
		}
	}
)
{"m2a2"		("m2a2_tow")
}
{"m2a2_ods_sa"		("m2a2_tow")
}
