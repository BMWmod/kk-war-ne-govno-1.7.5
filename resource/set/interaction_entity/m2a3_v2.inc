;M2A3 Bradley, plain and with the reactive kit (2026-12-24). Sounds, 25 mm gun, TOW and the turning viewer of the commander come from the prop "bredly" (tanks_modern_usa.inc). Stage files: Desktop\Blender KK\M2A3 v2
;The TOW launcher lies folded along the left side of the turret while the machine drives and goes up two seconds after it has stopped; no missile leaves the folded box. Clip "tow": first frame = raised, last = folded.
;A short move (under 1.2 s) does not fold it. No flags are used: the engine has room for 128 names only.
(define "m2a3_v2_tow"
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
{"m2a3_v2"		("m2a3_v2_tow")
}
{"m2a3_brat_v2"		("m2a3_v2_tow")
}
