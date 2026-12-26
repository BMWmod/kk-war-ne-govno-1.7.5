; Only the shot normal survives the handoff. The shortest rotation from
; world X to that normal can roll the model upside down on a westbound dive.
; At each split, test the shot origin against a transverse axis two game
; units above it. This reads the gravity-relative roll without sampling
; terrain. The two empty spatial references are removed in the same event.
(define "ny_split"
	{on "%0"
		{spawn "nso_dive_axis" inv_normal offset 0 0 2
			{spawn "nso_dive_axis" "%1" x
				{if hit_side front {call "%2"} else {call "%3"}}
				{delete}
			}
			{delete}
		}
	}
)
(define "ny_release"
	{on "%0"
		{spawn "nso_nynja_carrier" inv_normal
			{tags add "ny_roll_%1"}
			{with_linked_entity "missile" {ani_wind "level_%1" end}}
		}
	}
	{on "%2"
		{spawn "nso_nynja_carrier" inv_normal
			{weapon_work "targeting_sys_anti_jamming" 0}
			{if able "select" {weapon_work "targeting_sys" 1}}
			{tags add "ny_roll_%1"}
			{with_linked_entity "missile" {ani_wind "level_%1" end}}
		}
	}
)
{
	"nso_nynja"
	{
		on "add_movement_sound" overload
		{
			link_sound "engine_start"		"vehicle/airborne/nso_nynja/start"
		}
		{
			link_sound "engine_work"		"vehicle/airborne/nso_nynja/cruise"
		}
		{
			link_sound "engine_stop"		"vehicle/airborne/nso_nynja/stop"
		}
	}
	{
		on "link_flare_fx" overload
	}
	{
		on "engine_on" overload
		{
			if not "engine_started"
			{
				set "engine_started" 1
			}
			{
				play_sound "engine_start"
			}
			{
				ani_play "engine_start" callback
			}
			{call "check_takeoff_speed"}
		}
	}
	{
		on animation_end "engine_start" overload
		{
			ani_play "engine_work" loop
		}
		{
			play_sound "engine_work" 1
		}
	}
	{on "check_altitude"
		{reset_manual_control}
	}
	; Start the dive along the shot to the marker, including tracked units.
	; Keep the marker's event normal across the short CWPS acquisition delay.
	{on fire "mark" overload
		{volumes disable all}
		{tags add "loiter_mark_pending"}
		{delay_ex 0.1
			{stop_sound "engine_start"}
			{stop_sound "engine_work"}
			{if tagged "loiter_track" {call "track1"} else {call "point1"}}
			{bone hide "basis"}
			{delete}
		}
	}
	("ny_split" args track1 side0 track2 track3) ("ny_split" args point1 side0 point2 point3)
}
{"nso_dive_axis"
	("ny_split" args track2 side8 track5 track4) ("ny_split" args point2 side8 point5 point4)
	("ny_split" args track4 side4 track9 track8) ("ny_split" args point4 side4 point9 point8)
	("ny_split" args track8 side2 track17 track16) ("ny_split" args point8 side2 point17 point16)
	("ny_split" args track16 side1 track33 track32) ("ny_split" args point16 side1 point33 point32)
	("ny_split" args track17 side3 track35 track34) ("ny_split" args point17 side3 point35 point34)
	("ny_split" args track9 side6 track19 track18) ("ny_split" args point9 side6 point19 point18)
	("ny_split" args track18 side5 track37 track36) ("ny_split" args point18 side5 point37 point36)
	("ny_split" args track19 side7 track39 track38) ("ny_split" args point19 side7 point39 point38)
	("ny_split" args track5 side12 track11 track10) ("ny_split" args point5 side12 point11 point10)
	("ny_split" args track10 side10 track21 track20) ("ny_split" args point10 side10 point21 point20)
	("ny_split" args track20 side9 track41 track40) ("ny_split" args point20 side9 point41 point40)
	("ny_split" args track21 side11 track43 track42) ("ny_split" args point21 side11 point43 point42)
	("ny_split" args track11 side14 track23 track22) ("ny_split" args point11 side14 point23 point22)
	("ny_split" args track22 side13 track45 track44) ("ny_split" args point22 side13 point45 point44)
	("ny_split" args track23 side15 track47 track46) ("ny_split" args point23 side15 point47 point46)
	("ny_split" args track3 side8 track6 track7) ("ny_split" args point3 side8 point6 point7)
	("ny_split" args track6 side4 track12 track13) ("ny_split" args point6 side4 point12 point13)
	("ny_split" args track12 side2 track24 track25) ("ny_split" args point12 side2 point24 point25)
	("ny_split" args track24 side1 track48 track49) ("ny_split" args point24 side1 point48 point49)
	("ny_split" args track25 side3 track50 track51) ("ny_split" args point25 side3 point50 point51)
	("ny_split" args track13 side6 track26 track27) ("ny_split" args point13 side6 point26 point27)
	("ny_split" args track26 side5 track52 track53) ("ny_split" args point26 side5 point52 point53)
	("ny_split" args track27 side7 track54 track55) ("ny_split" args point27 side7 point54 point55)
	("ny_split" args track7 side12 track14 track15) ("ny_split" args point7 side12 point14 point15)
	("ny_split" args track14 side10 track28 track29) ("ny_split" args point14 side10 point28 point29)
	("ny_split" args track28 side9 track56 track57) ("ny_split" args point28 side9 point56 point57)
	("ny_split" args track29 side11 track58 track59) ("ny_split" args point29 side11 point58 point59)
	("ny_split" args track15 side14 track30 track31) ("ny_split" args point15 side14 point30 point31)
	("ny_split" args track30 side13 track60 track61) ("ny_split" args point30 side13 point60 point61)
	("ny_split" args track31 side15 track62 track63) ("ny_split" args point31 side15 point62 point63)
	("ny_release" args track32 17 point32)
	("ny_release" args track33 18 point33)
	("ny_release" args track34 19 point34)
	("ny_release" args track35 20 point35)
	("ny_release" args track36 21 point36)
	("ny_release" args track37 22 point37)
	("ny_release" args track38 23 point38)
	("ny_release" args track39 24 point39)
	("ny_release" args track40 25 point40)
	("ny_release" args track41 26 point41)
	("ny_release" args track42 27 point42)
	("ny_release" args track43 28 point43)
	("ny_release" args track44 29 point44)
	("ny_release" args track45 30 point45)
	("ny_release" args track46 31 point46)
	("ny_release" args track47 00 point47)
	("ny_release" args track48 01 point48)
	("ny_release" args track49 02 point49)
	("ny_release" args track50 03 point50)
	("ny_release" args track51 04 point51)
	("ny_release" args track52 05 point52)
	("ny_release" args track53 06 point53)
	("ny_release" args track54 07 point54)
	("ny_release" args track55 08 point55)
	("ny_release" args track56 09 point56)
	("ny_release" args track57 10 point57)
	("ny_release" args track58 11 point58)
	("ny_release" args track59 12 point59)
	("ny_release" args track60 13 point60)
	("ny_release" args track61 14 point61)
	("ny_release" args track62 15 point62)
	("ny_release" args track63 16 point63)
}
