; Prevent pending stage changes from spawning another warhead after impact.
(define "soumar_cruise"	"%missilename_carrier"
{
	on spawn
	{
		weapon_work "targeting_sys" 0
	}
	{
		weapon_work "targeting_sys_anti_jamming" 1
	}
	{
		if rand %rotation
		{
			ani_play "rotation" 0.5 loop
		}
	}
	{
		if rand %rand_move
		{
			ani_play "rand_move" 0.75 loop
		}
	}
	{
		if rand %smoke_vulnerable
		{
			tags add "smoke_vulnerable"
		}
	}
	{
		call "spawn2"
	}
}
("missile_missed" decoyprob(%decoyprob))
{
	on "spawn_missile"
	; Handoff to a free projectile. Its contact or ground_hit event triggers the blast.
	{
		spawn "soumar_irn_impactor" "missile_point" x
		{
			impulse up 3 forward 50 com
		}
	}
}
{
	on "spawn_missile_ground"
	{
		spawn "soumar_irn_impactor" "missile_point" x
		{
			bone hide "root"
		}
		{
			delay 0.01
			{
				impulse up 0.1 com
			}
			{
				call "detonate"
			}
		}
	}
}
{
	on "change_stage" overload
	{
		if not tagged "cwps_extended_range2"
		{
			if tagged "cwps_extended_range"
			{
				if tagged "stage_%range80plus"
				{
					call "spawn_second_stage"
				}
				else tagged "stage_0%range80plus"
				{
					call "spawn_second_stage"
				}
			}
		}
	}
	{
		inherited
	}
}
{
	on "link_effects"
	{
		delay 0
		{
			with_linked_entity "missile"
			{
				add_view	"%tail"			"proj_jet"			"tail"
			}
		}
	}
}
{
	on "manage_effects" overload
	{
		if  not tagged "cwps_not_first_stage"
		{
			delay 0.02
			{
				with_linked_entity "missile"
				{
					add_view	"%tail"			"proj_jet"			"tail"
				}
				{
					view start "proj_jet"
				}
				{
					view show "proj_jet"
				}
			}
		}
	}
	{
		delay %eng_time
		{
			with_linked_entity "missile"
			{
				view pause "proj_jet"
			}
			{
				view stop "proj_jet"
			}
			{
				view hide "proj_jet"
			}
		}
	}
	{
		tags add "cwps_extended_range2"
	}
	{
		call "launch_procedures"
	}
}
{
	on "spawn_presecond_stage"
    {if not "detonate"
        {spawn "%missilename_carrier" "missile_point" x
            {tags add "cwps_not_first_stage"}
            {delay 0.1 {with_linked_entity "missile" {ani_wind "on_start" end}}}
            {delay 0.5 {tags remove "cwps_extended_range2"} {tags add "cwps_extended_range"}}
        }
        {delete}
    }
}
{on "spawn_second_stage" {delete}}
)
{("soumar_cruise" missilename(soumar_irn) rotation(0) rand_move(0) smoke_vulnerable(0) decoyprob(0) range80plus(40) tail(proj_jet) eng_time(5))
    ; Keep the model on one carrier during the dive.
    ("speed_normal" coeff(0.75))
    {on "launch_procedures"
        {delay 0.02
            {if not tagged "cwps_not_first_stage"
                {ani_play "sopka_rise" 0.84375}
                {with_linked_entity "missile" {ani_play "on_start" 0.84375}}
            }
        }
    }
    {on "top_attack" {delay 0.45 {call "detonate"}}}
    {on "destroyed_by_kaz" overload}
}



{("soumar_cruise" missilename(soumar_irn_01) rotation(0) rand_move(0) smoke_vulnerable(0) decoyprob(0) range80plus(40) tail(proj_jet) eng_time(5))
    ; Keep the model on one carrier during the dive.
    ("speed_normal" coeff(0.75))
    {on "launch_procedures"
        {delay 0.02
            {if not tagged "cwps_not_first_stage"
                {ani_play "sopka_rise" 0.84375}
                {with_linked_entity "missile" {ani_play "on_start" 0.84375}}
            }
        }
    }
    {on "top_attack" {delay 0.45 {call "detonate"}}}
    {on "destroyed_by_kaz" overload}
}



{"soumar_irn_contact"
    {on "detonate" overload
        {if not tagged "soumar_spent"
            {tags add "soumar_spent"}
            {volumes disable all}
            {spawn "proj_restrictor" "root" x}
            {stuff_detonate}
            {delete}
        }
    }
}
