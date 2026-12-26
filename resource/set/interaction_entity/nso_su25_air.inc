{
	"nso_su25"				("air_multibarrel_launcher" weapon(ptur2) shooter(R60_) missile(r60_su25) flashbarrel(R60_))		("air_nar_launcher" weapon(nar1) flashbarrel(B8shooter_))
	{
		on fire "nar1_s13"			("low_speed_bullet")			(define "fire_barrel"				name "%0"
		{
			view start "tailL%0"
		}
		{
			delay 0.42
			{
				view pause "tailL%0"
			}
		}
		)
		{
			spawn "startsmoke" inv_normal
		}
		{
			if    ("fire_barrel" args 00)				  else ("fire_barrel" args 01)				  else ("fire_barrel" args 02)				else ("fire_barrel" args 03)				  else ("fire_barrel" args 04)
		}
	}
	{
		on fire "nar2_s13"			("low_speed_bullet")			(define "fire_barrel"				name "%0"
		{
			view start "tailR%0"
		}
		{
			delay 0.42
			{
				view pause "tailR%0"
			}
		}
		)
		{
			spawn "startsmoke" inv_normal
		}
		{
			if    ("fire_barrel" args 00)				  else ("fire_barrel" args 01)				  else ("fire_barrel" args 02)				else ("fire_barrel" args 03)				  else ("fire_barrel" args 04)
		}
	}
	)
}
