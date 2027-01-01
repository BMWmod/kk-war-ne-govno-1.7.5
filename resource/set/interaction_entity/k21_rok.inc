;K21 of the Korean army (2027-01-01). Engine sound, 40 mm flash, cases and coaxial gun as the Puma; twin launcher with Spike LR of the Puma (weapon spike-lr_x2, spike-lr_carrier); the lids of its box swing aside before a missile leaves and shut four seconds after the last one, as on achzarit_rcws30. No new flags: "pod_opened" is the one of that vehicle. Stage files: Desktop\Blender KK\K21 IP4
{
	"k21_rok"
	{
		on spawn
		{
			add_view	 	"flash_gun_big"	"flashbarrel5"		"Foresight5"
		}
	}
	("puma_sound")
	{
		on fire "mgun" overload
		{
			view start "flashbarrel5"
		}
		("cw_check_shooting" weap_id(mgun))
	}
	("autocannon")		("25-50mm_gilza" fxshell(fxshell))
	{
		on "init_gun2"
		{
			add_view 	"rok_tail"		"tail00"			"tail00"
		}
		{
			add_view 	"rok_tail"		"tail01"			"tail01"
		}
	}
	{
		on fire "gun2" overload
		{
			kill_delay "pod_cover"
		}
		{
			if not "pod_opened"
			{
				ani_play "pod_open" 2
			}
			{
				set "pod_opened" 1
			}
		}
		{
			if name "00"
			{
				delay 0.3
				{
					spawn "spike-lr_carrier" "shooter00"   x
				}
				{
					view start "tail00"
				}
				{
					spawn "startsmoke" "shooter00" x
				}
				{
					spawn "startsmoke" "tail00" x
				}
				{
					delay 0.4
					{
						view pause "tail00"
					}
				}
			}
			else name "01"
			{
				delay 0.3
				{
					spawn "spike-lr_carrier" "shooter01"   x
				}
				{
					view start "tail01"
				}
				{
					spawn "startsmoke" "shooter01" x
				}
				{
					spawn "startsmoke" "tail01" x
				}
				{
					delay 0.4
					{
						view pause "tail01"
					}
				}
			}
		}
		{
			delay 4 "pod_cover"
			{
				if "pod_opened"
				{
					ani_play "pod_open" -1
				}
				{
					set "pod_opened" 0
				}
			}
		}
		("cw_check_shooting" weap_id(gun2))
	}
}
