{
	"fajr3_irn" ("Kamaz_sound")
	{
		on ik begin "turret"
		{play_sound "rotate_turret" 1}
	}
	{
		on ik end "turret"
		{stop_sound "rotate_turret"}
	}
	(define "fajr3_irn_tube"
		name "%0"
		{spawn "startsmoke" "tail%0" x}
		{spawn "startsmoke" "muzzle%0" x}
	)
	{
		on fire "gun" overload
        ("cw_check_shooting" weap_id(gun))
		{
			if ("fajr3_irn_tube" args 00)
			else ("fajr3_irn_tube" args 01)
			else ("fajr3_irn_tube" args 02)
			else ("fajr3_irn_tube" args 03)
			else ("fajr3_irn_tube" args 04)
			else ("fajr3_irn_tube" args 05)
			else ("fajr3_irn_tube" args 06)
			else ("fajr3_irn_tube" args 07)
			else ("fajr3_irn_tube" args 08)
			else ("fajr3_irn_tube" args 09)
			else ("fajr3_irn_tube" args 10)
			else ("fajr3_irn_tube" args 11)
		}
		{ani_play "fire"}
		{
			if rand 0.65
			{spawn "dust_shot_big_2" "basis"}
		}
	}
}
