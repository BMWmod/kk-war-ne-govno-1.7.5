{
	"hm20_irn"
	{
		on ik begin "turret"
		{play_sound "rotate_turret" 1}
	}
	{
		on ik end "turret"
		{stop_sound "rotate_turret"}
	}
	(define "hm20_irn_tube"
		name "%0"
		{spawn "startsmoke" "tail_%0" x}
		{spawn "startsmoke" "shooter_%0" x}
	)
	{
		on fire "gun"
		{
			if ("hm20_irn_tube" args 00)
			else ("hm20_irn_tube" args 01)
			else ("hm20_irn_tube" args 02)
			else ("hm20_irn_tube" args 03)
			else ("hm20_irn_tube" args 04)
			else ("hm20_irn_tube" args 05)
			else ("hm20_irn_tube" args 06)
			else ("hm20_irn_tube" args 07)
			else ("hm20_irn_tube" args 08)
			else ("hm20_irn_tube" args 09)
			else ("hm20_irn_tube" args 10)
			else ("hm20_irn_tube" args 11)
			else ("hm20_irn_tube" args 12)
			else ("hm20_irn_tube" args 13)
			else ("hm20_irn_tube" args 14)
			else ("hm20_irn_tube" args 15)
			else ("hm20_irn_tube" args 16)
			else ("hm20_irn_tube" args 17)
			else ("hm20_irn_tube" args 18)
			else ("hm20_irn_tube" args 19)
			else ("hm20_irn_tube" args 20)
			else ("hm20_irn_tube" args 21)
			else ("hm20_irn_tube" args 22)
			else ("hm20_irn_tube" args 23)
			else ("hm20_irn_tube" args 24)
			else ("hm20_irn_tube" args 25)
			else ("hm20_irn_tube" args 26)
			else ("hm20_irn_tube" args 27)
			else ("hm20_irn_tube" args 28)
			else ("hm20_irn_tube" args 29)
			else ("hm20_irn_tube" args 30)
			else ("hm20_irn_tube" args 31)
			else ("hm20_irn_tube" args 32)
			else ("hm20_irn_tube" args 33)
			else ("hm20_irn_tube" args 34)
			else ("hm20_irn_tube" args 35)
			else ("hm20_irn_tube" args 36)
			else ("hm20_irn_tube" args 37)
			else ("hm20_irn_tube" args 38)
			else ("hm20_irn_tube" args 39)
		}
		{
			if rand 0.5
			{spawn "dust_shot_big_2" "basis"}
		}
	}
	{
		on fire "gun2"
		{
			if ("hm20_irn_tube" args 00)
			else ("hm20_irn_tube" args 01)
			else ("hm20_irn_tube" args 02)
			else ("hm20_irn_tube" args 03)
			else ("hm20_irn_tube" args 04)
			else ("hm20_irn_tube" args 05)
			else ("hm20_irn_tube" args 06)
			else ("hm20_irn_tube" args 07)
			else ("hm20_irn_tube" args 08)
			else ("hm20_irn_tube" args 09)
			else ("hm20_irn_tube" args 10)
			else ("hm20_irn_tube" args 11)
			else ("hm20_irn_tube" args 12)
			else ("hm20_irn_tube" args 13)
			else ("hm20_irn_tube" args 14)
			else ("hm20_irn_tube" args 15)
			else ("hm20_irn_tube" args 16)
			else ("hm20_irn_tube" args 17)
			else ("hm20_irn_tube" args 18)
			else ("hm20_irn_tube" args 19)
			else ("hm20_irn_tube" args 20)
			else ("hm20_irn_tube" args 21)
			else ("hm20_irn_tube" args 22)
			else ("hm20_irn_tube" args 23)
			else ("hm20_irn_tube" args 24)
			else ("hm20_irn_tube" args 25)
			else ("hm20_irn_tube" args 26)
			else ("hm20_irn_tube" args 27)
			else ("hm20_irn_tube" args 28)
			else ("hm20_irn_tube" args 29)
			else ("hm20_irn_tube" args 30)
			else ("hm20_irn_tube" args 31)
			else ("hm20_irn_tube" args 32)
			else ("hm20_irn_tube" args 33)
			else ("hm20_irn_tube" args 34)
			else ("hm20_irn_tube" args 35)
			else ("hm20_irn_tube" args 36)
			else ("hm20_irn_tube" args 37)
			else ("hm20_irn_tube" args 38)
			else ("hm20_irn_tube" args 39)
		}
		{
			if rand 0.5
			{spawn "dust_shot_big_2" "basis"}
		}
	}
}
