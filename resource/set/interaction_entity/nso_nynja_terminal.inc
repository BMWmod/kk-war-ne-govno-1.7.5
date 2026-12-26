; Free flight at contact loses the link's quarter-turn. Retain the same
; visual attitude through the final delayed detonation.
(define "ny_contact"
	{if tagged "ny_roll_%0"
		{spawn "nso_nynja_impactor" "missile_point" x
			{ani_wind "level_%1" end}
			{ani_play "move" loop}
			{impulse up 4 forward 50 com}
			{delay 0.01 {call "detonate"}}
		}
	}
)
{("CWPS_proj" missilename(nso_nynja) rotation(0) rand_move(0) smoke_vulnerable(0) decoyprob(0) range(35) tail(none) eng_time(1))
	{on "link_effects" overload}
}
{"nso_nynja_carrier"
	{on "spawn_missile" overload
		("ny_contact" args 00 24)
		("ny_contact" args 01 25)
		("ny_contact" args 02 26)
		("ny_contact" args 03 27)
		("ny_contact" args 04 28)
		("ny_contact" args 05 29)
		("ny_contact" args 06 30)
		("ny_contact" args 07 31)
		("ny_contact" args 08 00)
		("ny_contact" args 09 01)
		("ny_contact" args 10 02)
		("ny_contact" args 11 03)
		("ny_contact" args 12 04)
		("ny_contact" args 13 05)
		("ny_contact" args 14 06)
		("ny_contact" args 15 07)
		("ny_contact" args 16 08)
		("ny_contact" args 17 09)
		("ny_contact" args 18 10)
		("ny_contact" args 19 11)
		("ny_contact" args 20 12)
		("ny_contact" args 21 13)
		("ny_contact" args 22 14)
		("ny_contact" args 23 15)
		("ny_contact" args 24 16)
		("ny_contact" args 25 17)
		("ny_contact" args 26 18)
		("ny_contact" args 27 19)
		("ny_contact" args 28 20)
		("ny_contact" args 29 21)
		("ny_contact" args 30 22)
		("ny_contact" args 31 23)
	}
}
{"nso_nynja_impactor"
	(define "cut_part"
		{tear "piece_medium_steel" bone %0
			{impulse up 8 1 dir 5 2 cx 5 2 cy 5 2 rnd_dir 10 no_position}
			{volumes enable contact contact_ground}
			{call "check_delete_part"}
		}
	)
	{on "detonate" overload
		{if rand 0.3 ("cut_part" args "part1")}
		{if rand 0.3 ("cut_part" args "tail1")}
		{if rand 0.3 ("cut_part" args "tail2")}
		{if altitude 0
			{spawn "proj_restrictor" "root" x}
			{delay 0.05 {stuff_detonate}}
		else
			{gravity 0}
			{impulse up 2.0}
			{call "underground_detonate"}
		}
	}
}
{
	"nso_nynja_impactor_link"
	; The carrier applies its attachment transform on the next tick.
	{on spawn overload
		{bone hide "basis"}
		{delay 0.01
			{bone show "basis"}
			{ani_play "move" loop}
			{ani_play "dive_bank" loop}
			{call "link_sound"}
		}
	}
	{
		on "link_sound" overload
		{
			if linked
			{
				link_sound "fly"	"vehicle/airborne/nso_nynja/dive"
			}
			{
				play_sound "fly" 1
			}
			{
				tags add "cwps_missile_minimap"
			}
		}
	}
}
