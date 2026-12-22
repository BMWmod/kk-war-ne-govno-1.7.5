{
	"hadid110_irn_air"
    {on spawn
        {delay 65 "hadid110_irn_end"
            {if not dead
                {stop_sound "engine_work"}
                {volumes disable all}
                {bone hide "basis"}
                {delete}
            }
        }
    }
    {on engine off overload
        {if not work "engine" {call "fall"}}
    }
	{
		on "add_movement_sound" overload
		{
			link_sound "engine_start"		"vehicle/airborne/jet_engine_start"
		}
		{
			link_sound "engine_work"		"vehicle/airborne/jet_engine_work"
		}
		{
			link_sound "engine_stop"		"vehicle/airborne/jet_engine_stop"
		}
	}
	{
		on "link_flare_fx" overload
	}
	{
		on "engine_on"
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
		}
		{
			if not altitude 15
			{
				link_sound "rocket"		"vehicle/airborne/small_uav/shahed136_rocket"
			}
			{
				play_sound "rocket"
			}
			{
				add_view	"proj_jet_atgm"			"proj_jet"			"fx_starter"
			}
			{
				view start "proj_jet"
			}
			{
				view show "proj_jet"
			}
			{
				delay 1.2
				{
					view stop "proj_jet"
				}
				{
					view hide "proj_jet"
				}
				{
					tear "piece_medium_steel" bone "part4"
					{
						impulse forward 5 up -0.1
					}
				}
			}
			else
			{
				bone cut "part4"
			}
		}
	}
	{
		on animation_end "engine_start"
		{
			ani_play "engine_work" loop
		}
		{
			play_sound "engine_work" 1
		}
	}
	("loitering_aimed" missilename(hadid110_irn))		(define "cut_part"
	{
		tear "piece_medium_steel" bone %0
		{
			impulse up 8 1 dir 5 2 cx 5 2 cy 5 2 rnd_dir 10 no_position
		}
		{
			call "check_delete_part"
		}
	}
	)
	{
		on "detonate" overload
		{
			if rand 0.3 ("cut_part" args "part1")
		}
		{
			if rand 0.3 ("cut_part" args "tail1")
		}
		{
			if rand 0.3 ("cut_part" args "tail2")
		}
		{
			inherited
		}
		{
			stuff_detonate
		}
	}
	{
		on "underground_detonate" overload
		{
			if rand 0.3 ("cut_part" args "part1")
		}
		{
			if rand 0.3 ("cut_part" args "tail1")
		}
		{
			if rand 0.3 ("cut_part" args "tail2")
		}
		{
			inherited
		}
		{
			stuff_detonate
		}
	}
}


