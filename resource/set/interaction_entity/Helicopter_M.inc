(define "link_damage_sound_rus"
{
	link_sound "engine1_damage"	"vehicle/Helicopter_damage/rus/engine1"
}
{
	link_sound "engine2_damage"	"vehicle/Helicopter_damage/rus/engine2"
}
{
	link_sound "fuel_tank_damage"	"vehicle/Helicopter_damage/rus/fuel_tank"
}
{
	link_sound "main_reductor_damage"	"vehicle/Helicopter_damage/rus/main_reductor"
}
{
	link_sound "propeller_damage"	"vehicle/Helicopter_damage/rus/propeller"
}
{
	link_sound "tail_shaft_damage"	"vehicle/Helicopter_damage/rus/tail_shaft"
}
{
	link_sound "apu_damage"	"vehicle/Helicopter_damage/rus/apu"
}
{
	link_sound "ecm_damage"	"vehicle/Helicopter_damage/rus/ecm"
}
{
	link_sound "electronics_damage"	"vehicle/Helicopter_damage/rus/electronics"
}
{
	link_sound "gun_damage"	"vehicle/Helicopter_damage/rus/gun"
}
{
	link_sound "hydrosystem_damage"	"vehicle/Helicopter_damage/rus/hydrosystem"
}
{
	link_sound "ols_damage"	"vehicle/Helicopter_damage/rus/ols"
}
{
	link_sound "prpnk_damage"	"vehicle/Helicopter_damage/rus/prpnk"
}
{
	link_sound "radar_damage"	"vehicle/Helicopter_damage/rus/radar"
}
{
	link_sound "spo"	"vehicle/Helicopter_damage/rus/spo"
}
)		(define "link_damage_sound_usa"
{
	link_sound "engine1_damage"	"vehicle/Helicopter_damage/usa/engine1"
}
{
	link_sound "engine2_damage"	"vehicle/Helicopter_damage/usa/engine2"
}
{
	link_sound "ecm_damage"	"vehicle/Helicopter_damage/usa/ecm"
}
{
	link_sound "electronics_damage"	"vehicle/Helicopter_damage/usa/electronics"
}
{
	link_sound "hydrosystem_damage"	"vehicle/Helicopter_damage/usa/hydrosystem"
}
{
	link_sound "ols_damage"	"vehicle/Helicopter_damage/usa/ols"
}
{
	link_sound "radar_damage"	"vehicle/Helicopter_damage/usa/radar"
}
{
	link_sound "spo"	"vehicle/Helicopter_damage/usa/spo"
}
)		(define "stop_damage_sound"
{
	stop_sound "engine1_damage"
}
{
	stop_sound "engine2_damage"
}
{
	stop_sound "fuel_tank_damage"
}
{
	stop_sound "main_reductor_damage"
}
{
	stop_sound "propeller_damage"
}
{
	stop_sound "tail_shaft_damage"
}
{
	stop_sound "apu_damage"
}
{
	stop_sound "ecm_damage"
}
{
	stop_sound "electronics_damage"
}
{
	stop_sound "gun_damage"
}
{
	stop_sound "hydrosystem_damage"
}
{
	stop_sound "ols_damage"
}
{
	stop_sound "prpnk_damage"
}
{
	stop_sound "radar_damage"
}
{
	stop_sound "spo"
}
)
{
	"Helicopter_M"
	{
		on spawn
		{
			link_sound "fall"				"vehicle/airborne/fw_deep"
		}
		{
			call "link_flare_fx"
		}
		{
			add_view	"exhaust_dark_big"	"engine_exhaust"		"FXsmoke1"
		}
		{
			add_view	"exhaust_dark_big"	"engine_exhaust" 		"FXsmoke2"
		}
		{
			add_view	"exhaust_dark_big"	"engine_exhaust"		"FXsmoke3"
		}
		{
			add_view	"exhaust_dark_big"	"engine_exhaust" 		"FXsmoke4"
		}
		{
			add_view	"exhaust_dark_big"	"engine_exhaust"		"FXsmoke5"
		}
		{
			add_view	"exhaust_dark_big"	"engine_exhaust" 		"FXsmoke6"
		}
		{
			add_view	"exhaust_dark_big"	"engine_exhaust"		"FXsmoke7"
		}
		{
			add_view	"exhaust_dark_big"	"engine_exhaust" 		"FXsmoke8"
		}
		{
			add_view 	"smoke_black" 		"engine1_smoke" 		"FXsmoke1"
		}
		{
			add_view 	"smoke_black" 		"engine2_smoke" 		"FXsmoke2"
		}
		{
			call "init_gun"
		}
		{
			add_view	"rok_tail"		"flare_left"			"flare1_shooter"
		}
		{
			add_view	"rok_tail"		"flare_right"			"flare2_shooter"
		}
		{
			add_view	"_chaff_fly"	"chaff_left"			"chaff1_shooter"
		}
		{
			add_view	"_chaff_fly"	"chaff_right"			"chaff2_shooter"
		}
		{
			call "update_power"
		}
		{
			components "flare_fly_l" break
		}
		{
			components "flare_fly_r" break
		}
		{
			components "chaff_fly_l" break
		}
		{
			components "chaff_fly_r" break
		}
		{
			if tagged  "cwhs_deccelerate_me"
			{
				call "cwhs_change_speed"
			}
			else tagged  "cwhs_accelerate_me"
			{
				call "cwhs_change_speed"
			}
		}
		("spawn")
		{
			tags remove "time_to_escape_after_hit"
		}
		{
			call "check_alt"
		}
	}
	{
		on "check_alt"
		{
			if not altitude 30
			{
				tags add "low_altitude"
			}
			else
			{
				tags remove "low_altitude"
			}
		}
		{
			delay 1
			{
				call "check_alt"
			}
		}
	}
	{
		on "link_flare_fx"
		{
			link_sound "flare"	"weapon/shot/reactive/Flare"
		}
	}
	{
		on "add_movement_sound"
		{
			link_sound "fly"			"vehicle/helicopter/engine"
		}
		{
			link_sound "engine_start"		"vehicle/helicopter/en_start"
		}
		{
			link_sound "engine_work"		"vehicle/helicopter/en_work"
		}
		{
			link_sound "engine_stop"		"vehicle/helicopter/en_stop"
		}
	}
	{
		on "cwsh_switch_hatch" overload
		{
			if chassis "airborne"
			{
				if tagged "heli_in_flight"
				{
					if tagged "cwhs_hovering"
					{
						tags add "cwhs_accelerate_me"
					}
					{
						components "zpu_indicator" repair
					}
					{
						tags remove "cwhs_hovering"
					}
					{
						tags remove "cwhs_deccelerate_me"
					}
					else tagged "cwhs_deccelerate_me"
					{
						tags add "cwhs_accelerate_me"
					}
					{
						components "zpu_indicator" repair
					}
					{
						tags remove "cwhs_deccelerate_me"
					}
					else
					{
						tags add "cwhs_deccelerate_me"
					}
					{
						components "zpu_indicator" break
					}
					{
						tags remove "cwhs_accelerate_me"
					}
				}
				{
					call "cwhs_change_speed"
				}
				else
				{
					if tagged "cwhs_hovering"
					{
						tags remove "cwhs_hovering"
					}
					else
					{
						tags add "cwhs_hovering"
					}
				}
			}
			else chassis "helicopter"
			{
				call "paradrop"
			}
		}
	}
	{
		on "cwhs_change_speed"
		{
			kill_delay "cwhs_tags"
		}
		{
			delay 2 "cwhs_tags"
			{
				tags remove "cwhs_speed_60"
			}
			{
				tags remove "cwhs_speed_55"
			}
			{
				tags remove "cwhs_speed_50"
			}
			{
				tags remove "cwhs_speed_45"
			}
			{
				tags remove "cwhs_speed_40"
			}
			{
				tags remove "cwhs_speed_35"
			}
			{
				tags remove "cwhs_speed_30"
			}
			{
				tags remove "cwhs_speed_20"
			}
			{
				tags remove "cwhs_speed_10"
			}
		}
	}
	{
		on "takeoff" overload
		{
			tags add "cwfs_set_fuel"
		}
		{
			tags remove "cwhs_landing"
		}
		{
			if tagged "heli_in_flight"
			{
				if user_control
				{
					call "cwsh_switch_hatch"
				}
			}
			else
			{
				if tagged "cwhs_hovering"
				{
					tags remove "cwhs_hovering"
				}
				{
					call "max_speed"
				}
				{
					delay 0.1
					{
						components "hover" break
					}
					{
						components "hover" repair
					}
					{
						tags add "cwhs_speed_1"
					}
				}
				else
				{
					call "max_speed"
				}
				{
					delay 0.1
					{
						components "hover" break
					}
					{
						components "hover" repair
					}
				}
			}
		}
		{
			if not dead
			{
				ani_play "wheels" 0.2
			}
			{
				ani_play "basis" 0.4
			}
			{
				play_sound "fly" 1
			}
		}
		{
			call "check_moveability"
		}
		{
			call "update_weaponry"
		}
		{
			tags add "heli_in_flight"
		}
		{
			ani_play "cwhs_hover" 2 loop
		}
		{
			call "update_lights"
		}
	}
	{
		on "takeoff_load" overload
		{
			ani_wind "wheels" end
		}
		{
			ani_wind "basis" end
		}
		{
			ani_play "cwhs_hover" 2 loop
		}
		{
			call "check_moveability"
		}
	}
	{
		on "landing" overload
		{
			ani_play "wheels" -0.2
		}
		{
			ani_play "basis" -2
		}
		{
			stop_sound "fly"
		}
		{
			ani_stop "cwhs_hover"
		}
		{
			tags add "cwhs_landing"
		}
	}
	{
		on "landing_load" overload
		{
			call "update_lights"
		}
		{
			ani_stop "cwhs_hover"
		}
		{
			ani_play "wheels" -2 callback
		}
		{
			ani_play "basis" -4
		}
		{
			stop_sound "fly"
		}
	}
	{
		on engine on overload
		{
			call "engine_on"
		}
		{
			delay 1
			{
				view start "engine_steam1"
			}
			{
				view start "engine_steam2"
			}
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
		{
			delay 0.3 "start_check_altitude"
			{
				call "check_altitude"
			}
		}
	}
	{
		on "check_altitude"
		{
			if "engine_started"
			{
				if altitude 10				else altitude -3
				{
					spawn "heli_wind_dummy"
					{
						impulse up -35 com
					}
				}
				{
					delay 0.2
					{
						spawn "heli_wind_dummy"
						{
							impulse up -35 com
						}
					}
				}
				{
					delay 0.4
					{
						spawn "heli_wind_dummy"
						{
							impulse up -35 com
						}
					}
				}
				else
				{
					call "fall"
				}
				{
					call "collide"
				}
				{
					delay 0.1
					{
						constrain_velocity 40
					}
				}
				{
					delay 0.3
					{
						constrain_velocity 40
					}
				}
			}
			{
				delay 0.6 "check_altitude"
				{
					call "check_altitude"
				}
			}
		}
		{
			if tagged "cwhs_speed_changed"
			{
				if tagged "cwhs_accelerate_me"
				{
					if not tagged "cwhs_nose_down"
					{
						ani_play "cwhs_nose_down"
					}
					{
						tags add "cwhs_nose_down"
					}
					{
						tags remove "cwhs_nose_up"
					}
				}
				else tagged "cwhs_deccelerate_me"
				{
					if not tagged "cwhs_nose_up"
					{
						ani_play "cwhs_nose_up"
					}
					{
						tags add "cwhs_nose_up"
					}
					{
						tags remove "cwhs_nose_down"
					}
				}
			}
			{
				tags remove "cwhs_speed_changed"
			}
			else tagged "cwhs_landing"
			{
				if tagged "cwhs_nose_up"
				{
					ani_play "cwhs_nose_up" -1
				}
				{
					tags remove "cwhs_nose_down"
				}
				{
					tags remove "cwhs_nose_up"
				}
				else tagged "cwhs_nose_down"
				{
					ani_play "cwhs_nose_down" -1
				}
				{
					tags remove "cwhs_nose_down"
				}
				{
					tags remove "cwhs_nose_up"
				}
			}
			else velocity 20
			{
				if tagged "heli_in_flight"
				{
					if not tagged "cwhs_nose_down"
					{
						ani_play "cwhs_nose_down"
					}
					{
						tags add "cwhs_nose_down"
					}
					{
						tags remove "cwhs_nose_up"
					}
				}
			}
			else tagged "cwhs_nose_down"
			{
				if not velocity 20
				{
					ani_play "cwhs_nose_down" -1
				}
				{
					tags remove "cwhs_nose_down"
				}
				{
					tags remove "cwhs_nose_up"
				}
			}
			else tagged "cwhs_nose_up"
			{
				if not velocity 20
				{
					ani_play "cwhs_nose_up" -1
				}
				{
					tags remove "cwhs_nose_down"
				}
				{
					tags remove "cwhs_nose_up"
				}
			}
		}
	}
	{
		on engine off overload
		{
			if tagged "heli_in_flight"
			{
				tags add "cwfs_set_fuel"
			}
		}
		{
			view pause "engine_steam1"
		}
		{
			view pause "engine_steam2"
		}
		{
			tags remove "cwhs_landing"
		}
		{
			tags remove "cwhs_deccelerate_me"
		}
		{
			tags remove "cwhs_accelerate_me"
		}
		{
			call "engine_stop"
		}
		{
			call "update_power"
		}
		{
			if not work "wheel_back"
			{
				if rand 0.2
				{
					components "engine" break
				}
				{
					components "engine1" break
				}
				{
					components "engine2" break
				}
			}
		}
		{
			if not work "retract_wheelR"
			{
				if rand 0.5
				{
					components "engine" break
				}
				{
					components "engine1" break
				}
				{
					components "engine2" break
				}
			}
		}
		{
			if not work "retract_wheelL"
			{
				if rand 0.5
				{
					components "engine" break
				}
				{
					components "engine1" break
				}
				{
					components "engine2" break
				}
			}
		}
		{
			call "check_moveability"
		}
		{
			tags remove "heli_in_flight"
		}
		{
			kill_delay "delayed_fall_long"
		}
		{
			kill_delay "delayed_fall"
		}
	}
	{
		on "engine_on" overload
		{
			if not "engine_started"
			{
				call "update_power"
			}
			{
				set "engine_started" 1
			}
			{
				tags add "engine_started"
			}
			{
				play_sound "engine_start"
			}
			{
				ani_play "engine_start" callback
			}
			{
				view start "engine_exhaust"
			}
			{
				delay 1
				{
					view pause "engine_exhaust"
				}
			}
		}
	}
	{
		on "update_moveable" overload
		{
			if not chassis "airborne"
			{
				if not chassis "helicopter"
				{
					inherited
				}
			}
		}
	}
	{
		on "engine_stop" overload
		{
			kill_delay "engine_stopped"
		}
		{
			if "engine_started"
			{
				stop_sound "fly"
			}
			{
				kill_delay "start_check_altitude"
			}
			{
				kill_delay "check_altitude"
			}
			{
				delay 15
				{
					if not velocity 1
					{
						set "engine_started" 0
					}
					{
						tags remove "engine_started"
					}
					{
						ani_stop "engine_start"
					}
					{
						ani_stop "engine_work"
					}
					{
						play_sound "engine_stop"
					}
					{
						ani_play "engine_stop" 0.1
					}
					{
						stop_sound "engine_start"
					}
					{
						stop_sound "engine_work"
					}
				}
			}
		}
	}
	{
		on turn on
		{
			call "check_moveability"
		}
	}
	{
		on turn off
		{
			call "check_moveability"
		}
	}
	{
		on move on
		{
			call "check_moveability"
		}
	}
	{
		on move off
		{
			call "check_moveability"
		}
	}
	{
		on accelerate on
		{
			call "check_moveability"
		}
	}
	{
		on accelerate off
		{
			call "check_moveability"
		}
	}
	{
		on brake on
		{
			call "check_moveability"
		}
	}
	{
		on brake off
		{
			call "check_moveability"
		}
	}
	{
		on "secondary_damage"
		{
			if stuff "AA_missile" 	                                      		else stuff "fg"
			{
				blastwave c4 0.5 r0 1.4 r1 1.5 position
			}
			else stuff  "hmgun"
			{
				blastwave c4 0.5 r0 0.1 r1 0.2 position
			}
			else stuff "rok"
			{
				blastwave c4 3 r0 0.8 r1 0.9 position
			}
			{
				blastwave c4 0.5 r0 1.0 r1 1.1 position
			}
			else stuff "ptrk"
			{
				blastwave c4 3 r0 0.8 r1 0.9 position
			}
			{
				blastwave c4 0.5 r0 1.0 r1 1.1 position
			}
			else stuff "cm"
			{
				blastwave c4 3 r0 0.7 r1 0.8 position
			}
			{
				blastwave c4 0.5 r0 0.9 r1 1.0 position
			}
			else stuff "rocketlauncher"
			{
				blastwave c4 3 r0 0.7 r1 0.8 position
			}
			{
				blastwave c4 0.5 r0 0.9 r1 1.0 position
			}
			else stuff  "autocannon_small"
			{
				blastwave c4 0.5 r0 0.3 r1 0.4 position
			}
		}
	}
	{
		on crew out
		{
			if not tagged "destroyed"
			{
				if chassis "airborne"
				{
					delay 0.2
					{
						if not crew_in_place "driver"
						{
							if not crew_in_place "gunner"
							{
								if not crew_in_place "commander"
								{
									if not crew_in_place "driver1"
									{
										call "fall"
									}
								}
							}
						}
					}
				}
			}
		}
	}
	{
		on bullet_hit overload
		{
			if stuff "rus_radar_beam ammo"
			{
				tags add "rus_target_radar"
			}
			{
				delay 0.7
				{
					tags remove "rus_target_radar"
				}
			}
			else stuff "usa_radar_beam ammo"
			{
				tags add "usa_target_radar"
			}
			{
				delay 0.7
				{
					tags remove "usa_target_radar"
				}
			}
			else stuff "rus_IR_ff_beam ammo"
			{
				tags add "rus_target_IR_ff"
			}
			{
				delay 10
				{
					tags remove "rus_target_IR_ff"
				}
			}
			else stuff "usa_IR_ff_beam ammo"
			{
				tags add "usa_target_IR_ff"
			}
			{
				delay 10
				{
					tags remove "usa_target_IR_ff"
				}
			}
		}
		{
			if stuff "proj_pointer"
			{
				call "check_proj_type"
			}
			else volume "LampL"
			{
				if work "LampL"
				{
					spawn "glass_hit"
				}
				{
					components "LampL" break
				}
			}
			else  volume "LampR"
			{
				if work "LampR"
				{
					spawn "glass_hit"
				}
				{
					components "LampR" break
				}
			}
			else  volume "LampT"
			{
				if work "LampT"
				{
					spawn "glass_hit"
				}
				{
					components "LampT" break
				}
			}
			else  volume "LampT1"
			{
				if work "LampT1"
				{
					spawn "glass_hit"
				}
				{
					components "LampT1" break
				}
			}
			else  volume "LampT2"
			{
				if work "LampT2"
				{
					spawn "glass_hit"
				}
				{
					components "LampT2" break
				}
			}
		}
		{
			if stuff "hesh_type_dmg"
			{
				spawn "cw_cumulative_frestrict" inv_normal
			}
			else stuff "cm_type_dmg cm"
			{
				spawn "rpg_restrictor" inv_normal
			}
		}
		{
			if volume "glass"
			{
				if not stuff "proj_pointer"
				{
					spawn "glass_hit"
				}
			}
			else  volume "glass1"
			{
				if not stuff "proj_pointer"
				{
					spawn "glass_hit"
				}
			}
			else  volume "glass2"
			{
				if not stuff "proj_pointer"
				{
					spawn "glass_hit"
				}
			}
			else  volume "glass3"
			{
				if not stuff "proj_pointer"
				{
					spawn "glass_hit"
				}
			}
			else  volume "glass4"
			{
				if not stuff "proj_pointer"
				{
					spawn "glass_hit"
				}
			}
			else  volume "glass5"
			{
				if not stuff "proj_pointer"
				{
					spawn "glass_hit"
				}
			}
			else  volume "glass6"
			{
				if not stuff "proj_pointer"
				{
					spawn "glass_hit"
				}
			}
			else  volume "cabin"
			{
				if not stuff "proj_pointer"
				{
					spawn "glass_hit"
				}
			}
			else
			{
				if stuff "proj_pointer"				else stuff "bullet"
				{
					spawn "metal_hit_bul"
				}
				else stuff "mortar"
				{
					spawn "metal_hit_br"
				}
				else stuff "zenite"
				{
					spawn "metal_hit_bul"
				}
				{
					spawn "ex_air_sm"
				}
				else stuff "size4"
				{
					spawn "metal_hit_fg_big"
				}
				else stuff "shell small fg"
				{
					spawn "metal_hit_fg"
				}
				else stuff "shell small"
				{
					spawn "metal_hit_br_small"
				}
				else stuff "shell fg"
				{
					spawn "metal_hit_fg"
				}
				else stuff "shell"
				{
					spawn "metal_hit_br"
				}
			}
		}
		{
			call "update_weaponry"
		}
	}
	{
		on pierce overload
		{
			if not stuff "proj_pointer"
			{
				if stuff "bullet"
				{
					spawn "part_gun_big"
				}
				else
				{
					spawn "aero_die_particle"
				}
			}
			{
				if stuff "ic hmgun"
				{
					fire radius 0.5 time 0.3 heating 30
				}
				else stuff "ic autocannon_small"
				{
					fire radius 0.5 time 0.3 heating 60
				}
			}
			{
				if component "body"
				{
					call "secondary_damage"
				}
				else component "engine"
				{
					call "secondary_damage"
				}
				else component "engine1"
				{
					call "secondary_damage"
				}
				else component "engine2"
				{
					call "secondary_damage"
				}
				else component "tail_shaft"
				{
					call "secondary_damage"
				}
				else component "main_reductor"
				{
					call "secondary_damage"
				}
				else component "glass"
				{
					call "secondary_damage"
				}
				else component "parts"
				{
					call "secondary_damage"
				}
			}
			{
				if component "fuel_tank_internal_a"
				{
					burn fx "smoke_aero_big" fake
				}
				{
					if stuff "cm"
					{
						if rand 0.85
						{
							components "fuel_tank_internal_a" break
						}
					}
					else stuff "rok"
					{
						if rand 0.85
						{
							components "fuel_tank_internal_a" break
						}
					}
					else stuff "fg"
					{
						if rand 0.8
						{
							components "fuel_tank_internal_a" break
						}
					}
					else stuff "ap"
					{
						if rand 0.25
						{
							components "fuel_tank_internal_a" break
						}
					}
					else stuff "apcr"
					{
						if rand 0.2
						{
							components "fuel_tank_internal_a" break
						}
					}
					else stuff "apcr_h"
					{
						if rand 0.2
						{
							components "fuel_tank_internal_a" break
						}
					}
					else
					{
						if rand 0.5
						{
							components "fuel_tank_internal_a" break
						}
					}
				}
				else component "fuel_tank_internal_b"
				{
					burn fx "smoke_aero_big" fake
				}
				{
					if stuff "cm"
					{
						if rand 0.85
						{
							components "fuel_tank_internal_b" break
						}
					}
					else stuff "rok"
					{
						if rand 0.85
						{
							components "fuel_tank_internal_b" break
						}
					}
					else stuff "fg"
					{
						if rand 0.8
						{
							components "fuel_tank_internal_b" break
						}
					}
					else stuff "ap"
					{
						if rand 0.25
						{
							components "fuel_tank_internal_b" break
						}
					}
					else stuff "apcr"
					{
						if rand 0.2
						{
							components "fuel_tank_internal_b" break
						}
					}
					else stuff "apcr_h"
					{
						if rand 0.2
						{
							components "fuel_tank_internal_b" break
						}
					}
					else
					{
						if rand 0.5
						{
							components "fuel_tank_internal_b" break
						}
					}
				}
				else component "fuel_tank_internal_c"
				{
					burn fx "smoke_aero_big" fake
				}
				{
					if stuff "cm"
					{
						if rand 0.85
						{
							components "fuel_tank_internal_c" break
						}
					}
					else stuff "rok"
					{
						if rand 0.85
						{
							components "fuel_tank_internal_c" break
						}
					}
					else stuff "fg"
					{
						if rand 0.8
						{
							components "fuel_tank_internal_c" break
						}
					}
					else stuff "ap"
					{
						if rand 0.25
						{
							components "fuel_tank_internal_c" break
						}
					}
					else stuff "apcr"
					{
						if rand 0.2
						{
							components "fuel_tank_internal_c" break
						}
					}
					else stuff "apcr_h"
					{
						if rand 0.2
						{
							components "fuel_tank_internal_c" break
						}
					}
					else
					{
						if rand 0.5
						{
							components "fuel_tank_internal_c" break
						}
					}
				}
				else component "fuel_tank_internal_d"
				{
					burn fx "smoke_aero_big" fake
				}
				{
					if stuff "cm"
					{
						if rand 0.85
						{
							components "fuel_tank_internal_d" break
						}
					}
					else stuff "rok"
					{
						if rand 0.85
						{
							components "fuel_tank_internal_d" break
						}
					}
					else stuff "fg"
					{
						if rand 0.8
						{
							components "fuel_tank_internal_d" break
						}
					}
					else stuff "ap"
					{
						if rand 0.25
						{
							components "fuel_tank_internal_d" break
						}
					}
					else stuff "apcr"
					{
						if rand 0.2
						{
							components "fuel_tank_internal_d" break
						}
					}
					else stuff "apcr_h"
					{
						if rand 0.2
						{
							components "fuel_tank_internal_d" break
						}
					}
					else
					{
						if rand 0.5
						{
							components "fuel_tank_internal_d" break
						}
					}
				}
				else component "fuel_tank_external_a"
				{
					burn fx "smoke_aero_big" fake
				}
				{
					if stuff "cm"
					{
						if rand 0.85
						{
							components "fuel_tank_external_a" break
						}
					}
					else stuff "rok"
					{
						if rand 0.85
						{
							components "fuel_tank_external_a" break
						}
					}
					else stuff "fg"
					{
						if rand 0.8
						{
							components "fuel_tank_external_a" break
						}
					}
					else stuff "ap"
					{
						if rand 0.25
						{
							components "fuel_tank_external_a" break
						}
					}
					else stuff "apcr"
					{
						if rand 0.2
						{
							components "fuel_tank_external_a" break
						}
					}
					else stuff "apcr_h"
					{
						if rand 0.2
						{
							components "fuel_tank_external_a" break
						}
					}
					else
					{
						if rand 0.5
						{
							components "fuel_tank_external_a" break
						}
					}
				}
				else component "fuel_tank_external_b"
				{
					burn fx "smoke_aero_big" fake
				}
				{
					if stuff "cm"
					{
						if rand 0.85
						{
							components "fuel_tank_external_b" break
						}
					}
					else stuff "rok"
					{
						if rand 0.85
						{
							components "fuel_tank_external_b" break
						}
					}
					else stuff "fg"
					{
						if rand 0.8
						{
							components "fuel_tank_external_b" break
						}
					}
					else stuff "ap"
					{
						if rand 0.25
						{
							components "fuel_tank_external_b" break
						}
					}
					else stuff "apcr"
					{
						if rand 0.2
						{
							components "fuel_tank_external_b" break
						}
					}
					else stuff "apcr_h"
					{
						if rand 0.2
						{
							components "fuel_tank_external_b" break
						}
					}
					else
					{
						if rand 0.5
						{
							components "fuel_tank_external_b" break
						}
					}
				}
				else component "fuel_tank_external_c"
				{
					burn fx "smoke_aero_big" fake
				}
				{
					if stuff "cm"
					{
						if rand 0.85
						{
							components "fuel_tank_external_c" break
						}
					}
					else stuff "rok"
					{
						if rand 0.85
						{
							components "fuel_tank_external_c" break
						}
					}
					else stuff "fg"
					{
						if rand 0.8
						{
							components "fuel_tank_external_c" break
						}
					}
					else stuff "ap"
					{
						if rand 0.25
						{
							components "fuel_tank_external_c" break
						}
					}
					else stuff "apcr"
					{
						if rand 0.2
						{
							components "fuel_tank_external_c" break
						}
					}
					else stuff "apcr_h"
					{
						if rand 0.2
						{
							components "fuel_tank_external_c" break
						}
					}
					else
					{
						if rand 0.5
						{
							components "fuel_tank_external_c" break
						}
					}
				}
				else component "fuel_tank_external_d"
				{
					burn fx "smoke_aero_big" fake
				}
				{
					if stuff "cm"
					{
						if rand 0.85
						{
							components "fuel_tank_external_d" break
						}
					}
					else stuff "rok"
					{
						if rand 0.85
						{
							components "fuel_tank_external_d" break
						}
					}
					else stuff "fg"
					{
						if rand 0.8
						{
							components "fuel_tank_external_d" break
						}
					}
					else stuff "ap"
					{
						if rand 0.25
						{
							components "fuel_tank_external_d" break
						}
					}
					else stuff "apcr"
					{
						if rand 0.2
						{
							components "fuel_tank_external_d" break
						}
					}
					else stuff "apcr_h"
					{
						if rand 0.2
						{
							components "fuel_tank_external_d" break
						}
					}
					else
					{
						if rand 0.5
						{
							components "fuel_tank_external_d" break
						}
					}
				}
			}
			{
				if component "hydrosystem"
				{
					burn fx "drops_oil_small_long" fake
				}
				{
					if rand 0.03
					{
						call "_burn"
					}
				}
			}
			{
				if component "ammo_storage_autocannon"
				{
					damage_report "ammo_storage_autocannon" "component/airborne_M/ammo_storage_autocannon_damaged"
				}
				{
					spawn "metal_hit_bul"
				}
				{
					if rand 0.55
					{
						components "ammo_storage_autocannon" break
					}
				}
			}
			{
				if component "ammo_storage_mgun"
				{
					damage_report "ammo_storage_mgun" "component/airborne_M/ammo_storage_mgun_damaged"
				}
				{
					spawn "metal_hit_bul"
				}
				{
					if rand 0.45
					{
						components "ammo_storage_mgun" break
					}
				}
			}
			{
				if component "radar"
				{
					if not tagged "radar_break"				("stop_damage_sound")
					{
						play_sound "radar_damage"
					}
					{
						damage_report "radar" "component/airborne_M/radar_damaged"
					}
					{
						tear "piece_medium_steel" bone "Visor_radar"
						{
							impulse up 2 1 dir 2 1
						}
					}
					{
						spawn "metal_hit_bul"
					}
				}
			}
			{
				if component "OLS"
				{
					if not tagged "OLS_break"
					{
						tags add "OLS_break"
					}
					("stop_damage_sound")
					{
						play_sound "ols_damage"
					}
					{
						damage_report "OLS" "component/airborne_M/OLS_damaged"
					}
					{
						tear "piece_medium_steel" bone "visor2"
						{
							impulse up 2 1 dir 2 1
						}
					}
				}
				{
					spawn "glass_hit"
				}
			}
			{
				if volume "glass"
				{
					volume disable bullet contact
				}
				{
					spawn "glass_hit2"
				}
				{
					delay 0.1
					{
						tear "piece_big_airborne_wing" bone from_volume
						{
							delete
						}
					}
				}
			}
		}
	}
	{
		on blast_hit
		{
			if min_energy 10
			{
				call "fall"
			}
			{
				if volume "part"
				{
					call "tear_part"
				}
			}
			else min_energy 4
			{
				if volume "part"
				{
					call "tear_part"
				}
			}
			else min_energy 3
			{
				if rand 0.5
				{
					if volume "part"
					{
						call "tear_part"
					}
				}
			}
		}
	}
	{
		on blast
		{
			delay 1.0
			{
				call "time_to_escape_after_hit"
			}
		}
		{
			if min_energy 1.2
			{
				if tagged "time_to_escape_after_hit"
				{
					call "fall"
				}
			}
		}
	}
	{
		on break_armor overload
		{
			if component "wheel_back"
			{
				if work "wheel_back"
				{
					components "wheel_back" break
				}
				{
					burn fx "smoke_dead_tank2" fake
				}
			}
			else component "retract_wheelR"
			{
				if work "retract_wheelR"
				{
					components "retract_wheelR" break
				}
				{
					burn fx "smoke_dead_tank2" fake
				}
			}
			else component "retract_wheelL"
			{
				if work "retract_wheelL"
				{
					components "retract_wheelL" break
				}
				{
					burn fx "smoke_dead_tank2" fake
				}
			}
			else component "engine"
			{
				if work "engine"
				{
					components "engine" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
			}
			else component "engine1"
			{
				if work "engine1"
				{
					components "engine1" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
			}
			else component "engine2"
			{
				if work "engine2"
				{
					components "engine2" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
			}
			else component "main_reductor"
			{
				if work "main_reductor"
				{
					components "main_reductor" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
			}
			else component "tail_shaft"
			{
				if work "tail_shaft"
				{
					components "tail_shaft" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
			}
			else component "propeller"
			{
				if work "propeller"
				{
					components "propeller" break
				}
			}
			else component "tail_rotor"
			{
				if work "tail_rotor"
				{
					components "tail_rotor" break
				}
			}
			else component "pilot_panel"
			{
				if work "pilot_panel"
				{
					components "pilot_panel" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
			}
			else component "hydrosystem"
			{
				if work "hydrosystem"
				{
					components "hydrosystem" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
			}
			else component "APU"
			{
				if work "APU"
				{
					components "APU" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
			}
			else component "ir_active_def"
			{
				if work "ir_active_def"
				{
					components "ir_active_def" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
			}
			else component "ir_active_def_2gen"
			{
				if work "ir_active_def_2gen"
				{
					components "ir_active_def_2gen" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
			}
			else component "PrPNK"
			{
				if work "PrPNK"
				{
					components "PrPNK" break
				}
				{
					burn fx "smoke_aero_small" fake
				}
				{
					spawn "glass_hit"
				}
			}
			else component "gun"
			{
				if work "gun"
				{
					components "gun" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "mgun"
			{
				if work "mgun"
				{
					components "mgun" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "mgun1"
			{
				if work "mgun1"
				{
					components "mgun1" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "mgun2"
			{
				if work "mgun2"
				{
					components "mgun2" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "ptur"
			{
				if work "ptur"
				{
					components "ptur" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "ptur1"
			{
				if work "ptur1"
				{
					components "ptur1" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "ptur2"
			{
				if work "ptur2"
				{
					components "ptur2" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "ptur3"
			{
				if work "ptur3"
				{
					components "ptur3" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "ptur4"
			{
				if work "ptur4"
				{
					components "ptur4" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "nar"
			{
				if work "nar"
				{
					components "nar" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "nar1"
			{
				if work "nar1"
				{
					components "nar1" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "nar2"
			{
				if work "nar2"
				{
					components "nar2" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "nar3"
			{
				if work "nar3"
				{
					components "nar3" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "nar4"
			{
				if work "nar4"
				{
					components "nar4" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "nar5"
			{
				if work "nar5"
				{
					components "nar5" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "nar6"
			{
				if work "nar6"
				{
					components "nar6" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "flares1"
			{
				if work "flares1"
				{
					components "flares1" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "flares2"
			{
				if work "flares2"
				{
					components "flares2" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "chaff1"
			{
				if work "chaff1"
				{
					components "chaff1" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "chaff2"
			{
				if work "chaff2"
				{
					components "chaff2" break
				}
				{
					spawn "metal_hit_bul"
				}
			}
			else component "electronics"
			{
				if work "electronics"
				{
					components "electronics"     break
				}
				{
					spawn "metal_hit_bul"
				}
			}
		}
	}
	{
		on "update_weaponry"
		{
			if not tagged "time_to_escape_after_hit"
			{
				weapon_work "gun" 1
			}
			{
				weapon_work "ptur" 1
			}
			{
				weapon_work "ptur1" 1
			}
			{
				weapon_work "ptur2" 1
			}
			{
				weapon_work "ptur3" 1
			}
			{
				weapon_work "ptur4" 1
			}
			{
				weapon_work "nar1" 1
			}
			{
				weapon_work "nar2" 1
			}
			{
				weapon_work "nar3" 1
			}
			{
				weapon_work "nar4" 1
			}
			{
				weapon_work "nar5" 1
			}
			{
				weapon_work "nar6" 1
			}
			{
				weapon_work "flares1" 1
			}
			{
				weapon_work "flares2" 1
			}
			{
				weapon_work "IR_designator" 1
			}
			{
				weapon_work "laser" 1
			}
			{
				tags remove "no_missile_control"
			}
			{
				if not work "PrPNK"
				{
					weapon_work "gun" 0
				}
				{
					weapon_work "ptur" 0
				}
				{
					weapon_work "ptur1" 0
				}
				{
					weapon_work "ptur2" 0
				}
				{
					weapon_work "ptur3" 0
				}
				{
					weapon_work "ptur4" 0
				}
				{
					weapon_work "IR_designator" 0
				}
				{
					weapon_work "laser" 0
				}
				{
					tags add "no_missile_control"
				}
			}
			{
				if not work "gun"
				{
					weapon_work "gun" 0
				}
			}
			{
				if not work "mgun"
				{
					weapon_work "mgun" 0
				}
			}
			{
				if not work "mgun1"
				{
					weapon_work "mgun1" 0
				}
			}
			{
				if not work "mgun2"
				{
					weapon_work "mgun2" 0
				}
			}
			{
				if not work "ptur"
				{
					weapon_work "ptur" 0
				}
			}
			{
				if not work "ptur1"
				{
					weapon_work "ptur1" 0
				}
			}
			{
				if not work "ptur2"
				{
					weapon_work "ptur2" 0
				}
			}
			{
				if not work "ptur3"
				{
					weapon_work "ptur3" 0
				}
			}
			{
				if not work "ptur4"
				{
					weapon_work "ptur4" 0
				}
			}
			{
				if not work "nar"
				{
					weapon_work "nar" 0
				}
			}
			{
				if not work "nar1"
				{
					weapon_work "nar1" 0
				}
			}
			{
				if not work "nar2"
				{
					weapon_work "nar2" 0
				}
			}
			{
				if not work "nar3"
				{
					weapon_work "nar3" 0
				}
			}
			{
				if not work "nar4"
				{
					weapon_work "nar4" 0
				}
			}
			{
				if not work "nar5"
				{
					weapon_work "nar5" 0
				}
			}
			{
				if not work "nar6"
				{
					weapon_work "nar6" 0
				}
			}
			{
				if not work "flares1"
				{
					weapon_work "flares1" 0
				}
			}
			{
				if not work "flares2"
				{
					weapon_work "flares2" 0
				}
			}
			{
				if not work "ir_active_def"
				{
					components "ir_defence_sys_1gen" break
				}
				else
				{
					components "ir_defence_sys_1gen" repair
				}
			}
			{
				if not work "ir_active_def_2gen"
				{
					components "ir_defence_sys_2gen" break
				}
				else
				{
					components "ir_defence_sys_2gen" repair
				}
			}
			{
				if not work "electronics"
				{
					if rand 0.5
					{
						weapon_work "gun" 0
					}
				}
				{
					if rand 0.5
					{
						weapon_work "ptur" 0
					}
				}
				{
					if rand 0.5
					{
						weapon_work "ptur1" 0
					}
				}
				{
					if rand 0.5
					{
						weapon_work "ptur2" 0
					}
				}
				{
					if rand 0.5
					{
						weapon_work "ptur3" 0
					}
				}
				{
					if rand 0.5
					{
						weapon_work "ptur4" 0
					}
				}
				{
					if rand 0.5
					{
						weapon_work "IR_designator" 0
					}
				}
			}
			{
				if "specability"
				{
					weapon_work "ptur" 0
				}
				{
					weapon_work "ptur1" 0
				}
				{
					weapon_work "ptur2" 0
				}
				{
					weapon_work "ptur3" 0
				}
				{
					weapon_work "ptur4" 0
				}
				{
					weapon_work "IR_designator" 0
				}
				{
					weapon_work "laser" 0
				}
			}
			{
				call  "check_pilot_existance"
			}
		}
	}
	{
		on "time_to_escape_after_hit"
		{
			tags add "time_to_escape_after_hit"
		}
		{
			weapon_work "gun" 0
		}
		{
			weapon_work "ptur" 0
		}
		{
			weapon_work "ptur1" 0
		}
		{
			weapon_work "ptur2" 0
		}
		{
			weapon_work "ptur3" 0
		}
		{
			weapon_work "ptur4" 0
		}
		{
			weapon_work "nar1" 0
		}
		{
			weapon_work "nar2" 0
		}
		{
			weapon_work "nar3" 0
		}
		{
			weapon_work "nar4" 0
		}
		{
			weapon_work "nar5" 0
		}
		{
			weapon_work "nar6" 0
		}
		{
			delay 15
			{
				tags remove "time_to_escape_after_hit"
			}
			{
				call "update_weaponry"
			}
		}
	}
	{
		on "check_pilot_existance"		(define "check_drivers"
		{
			delay 0.2
			{
				if not crew_in_place "driver"
				{
					if not crew_in_place "gunner"
					{
						if not crew_in_place "commander"
						{
							if not crew_in_place "driver1"
							{
								call "fall"
							}
						}
					}
				}
			}
		}
		)
		{
			if not tagged "destroyed"
			{
				if chassis "airborne"
				{
					if crew_in_place "driver"			  ("check_drivers")			else crew_in_place "gunner"			  ("check_drivers")			else crew_in_place "commander"			  ("check_drivers")			else crew_in_place "driver1"			  ("check_drivers")
				}
			}
		}
	}
	{
		on "check_moveability"
		{
			if not work "engine1"
			{
				view pause "engine_steam1"
			}
		}
		{
			if not work "engine2"
			{
				view pause "engine_steam2"
			}
		}
		{
			if chassis "airborne"
			{
				if not work "engine"
				{
					call "fall"
				}
			}
			{
				if not work "engine1"
				{
					if not work "engine2"
					{
						call "fall"
					}
				}
			}
			{
				if not work "propeller"
				{
					call "fall"
				}
			}
			{
				if not work "engine1"
				{
					if not "overheating"
					{
						set "overheating" 1
					}
					{
						call "overheat"
					}
				}
			}
			{
				if not work "engine2"
				{
					if not "overheating"
					{
						set "overheating" 1
					}
					{
						call "overheat"
					}
				}
			}
			{
				if not work "main_reductor"
				{
					if not "overheating_fast"
					{
						if not "fall"
						{
							set "overheating_fast" 1
						}
						{
							call "overheat_fast"
						}
					}
				}
			}
			{
				if not work "tail_shaft"
				{
					call "fall"
				}
			}
			{
				if not work "pilot_panel"
				{
					call "fall"
				}
			}
			{
				if not work "hydrosystem"
				{
					if not "delayed_fall"
					{
						set "delayed_fall" 1
					}
					{
						call "delayed_fall"
					}
				}
			}
			{
				if not work "body"
				{
					call "fall"
				}
				{
					call "mp_destroy"
				}
			}
			else altitude 1
			{
				if not work "engine"
				{
					call "fall"
				}
			}
			{
				if not work "engine1"
				{
					if not work "engine2"
					{
						call "fall"
					}
				}
			}
			{
				if not work "propeller"
				{
					call "fall"
				}
			}
			{
				if not work "engine1"
				{
					if not "overheating"
					{
						set "overheating" 1
					}
					{
						call "overheat"
					}
				}
			}
			{
				if not work "engine2"
				{
					if not "overheating"
					{
						set "overheating" 1
					}
					{
						call "overheat"
					}
				}
			}
			{
				if not work "main_reductor"
				{
					if not "overheating_fast"
					{
						if not "fall"
						{
							set "overheating_fast" 1
						}
						{
							call "overheat_fast"
						}
					}
				}
			}
			{
				if not work "tail_shaft"
				{
					if not "delayed_fall"
					{
						set "delayed_fall" 1
					}
					{
						call "delayed_fall"
					}
				}
			}
			{
				if not work "tail_rotor"
				{
					if not "delayed_fall"
					{
						set "delayed_fall" 1
					}
					{
						call "delayed_fall"
					}
				}
			}
			{
				if not work "pilot_panel"
				{
					call "fall"
				}
			}
			{
				if not work "hydrosystem"
				{
					if not "delayed_fall"
					{
						set "delayed_fall" 1
					}
					{
						call "delayed_fall"
					}
				}
			}
			{
				if not work "body"
				{
					call "fall"
				}
				{
					call "mp_destroy"
				}
			}
			else
			{
				chassis_work 1
			}
			{
				set "overheating_fast" 0
			}
			{
				set "overheating_fast_1" 0
			}
			{
				set "overheating_fast_2" 0
			}
			{
				set "overheating_1" 0
			}
			{
				set "overheating_2" 0
			}
			{
				set "overheating" 0
			}
			{
				set "delayed_fall" 0
			}
			{
				set "delayed_fall_long" 0
			}
			{
				if not work "engine"
				{
					chassis_work 0
				}
			}
			{
				if not work "engine1"
				{
					if not work "engine2"
					{
						chassis_work 0
					}
				}
			}
			{
				if not work "wheel_back"
				{
					chassis_work 0
				}
			}
			{
				if not work "retract_wheelR"
				{
					chassis_work 0
				}
			}
			{
				if not work "retract_wheelL"
				{
					chassis_work 0
				}
			}
			{
				if not work "main_reductor"
				{
					chassis_work 0
				}
			}
			{
				if not work "propeller"
				{
					chassis_work 0
				}
			}
			{
				if not work "tail_rotor"
				{
					chassis_work 0
				}
			}
			{
				if not work "tail_shaft"
				{
					chassis_work 0
				}
			}
			{
				if not work "pilot_panel"
				{
					chassis_work 0
				}
			}
			{
				if not work "hydrosystem"
				{
					chassis_work 0
				}
			}
			{
				if not work "APU"
				{
					chassis_work 0
				}
			}
			{
				if not work "body"
				{
					chassis_work 0
				}
				{
					call "mp_destroy"
				}
				{
					call "fall"
				}
			}
		}
		{
			call "update_weaponry"
		}
	}
	{
		on break overload
		{
			if component "body"
			{
				tags add "body_brake"
			}
			{
				call "stat_break"
			}
			{
				chassis_work 0
			}
			{
				call "mp_destroy"
			}
			else component "wheel_back"
			{
				tags add "wheel_back_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "wheel_back" "component/airborne_M/wheels_damaged"
				}
			}
			else component "retract_wheelR_damaged"
			{
				tags add "retract_wheelR_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "retract_wheelR" "component/airborne_M/wheels_damaged"
				}
			}
			else component "retract_wheelL"
			{
				tags add "retract_wheelL_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "retract_wheelL" "component/airborne_M/wheels_damaged"
				}
			}
			else component "engine"
			{
				tags add "engine_damaged"
			}
			{
				spawn "tank_die_particle"
			}
			{
				burn fx "smoke_black" fake
			}
			{
				if not tagged "destroyed"
				{
					damage_report "engine" "component/airborne_M/engine_damaged"
				}
			}
			{
				if not tagged "crit_system_destroyed"				                                   			else
				{
					components "body" break
				}
				{
					call "mp_destroy"
				}
			}
			{
				if rand 0.2
				{
					call "_burn"
				}
			}
			{
				call "update_power"
			}
			else component "engine1"
			{
				tags add "engine1_damaged"
			}
			{
				spawn "tank_die_particle"
			}
			{
				burn fx "smoke_black" fake
			}
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "engine1_damage"
				}
				{
					damage_report "engine1" "component/airborne_M/engine1_damaged"
				}
			}
			{
				if not tagged "crit_system_destroyed"				                                   			else
				{
					components "body" break
				}
				{
					call "mp_destroy"
				}
			}
			{
				if rand 0.2
				{
					call "_burn"
				}
			}
			{
				view start "engine1_smoke"
			}
			{
				delay 20
				{
					view pause "engine1_smoke"
				}
			}
			{
				call "update_power"
			}
			else component "engine2"
			{
				tags add "engine2_damaged"
			}
			{
				spawn "tank_die_particle"
			}
			{
				burn fx "smoke_black" fake
			}
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "engine2_damage"
				}
				{
					damage_report "engine2" "component/airborne_M/engine2_damaged"
				}
			}
			{
				if not tagged "crit_system_destroyed"				                                   			else
				{
					components "body" break
				}
				{
					call "mp_destroy"
				}
			}
			{
				if rand 0.2
				{
					call "_burn"
				}
			}
			{
				view start "engine2_smoke"
			}
			{
				delay 20
				{
					view pause "engine2_smoke"
				}
			}
			{
				call "update_power"
			}
			else component "main_reductor"
			{
				tags add "main_reductor_damaged"
			}
			{
				spawn "tank_die_particle"
			}
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "main_reductor_damage"
				}
				{
					if altitude 1
					{
						if rand 0.5
						{
							damage_report "main_reductor" "component/airborne_M/main_reductor_malfunction"
						}
						else
						{
							call "fall"
						}
						{
							damage_report "main_reductor" "component/airborne_M/main_reductor_damaged"
						}
					}
					else
					{
						damage_report "main_reductor" "component/airborne_M/main_reductor_damaged"
					}
				}
			}
			{
				if not tagged "crit_system_destroyed"				                                   			else
				{
					components "body" break
				}
				{
					call "mp_destroy"
				}
			}
			{
				if rand 0.4
				{
					call "_burn"
				}
			}
			else component "propeller"
			{
				tags add "propeller_damaged"
			}
			{
				spawn "tank_die_particle" "propeller"
			}
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "propeller_damage"
				}
				{
					damage_report "propeller" "component/airborne_M/propeller_damaged"
				}
				{
					link_sound "heli_damage_rotor"		"vehicle/Helicopter/crash/heli_damage_rotor"
				}
				{
					play_sound "heli_damage_rotor"
				}
			}
			{
				if not tagged "crit_system_destroyed"				                                   			else
				{
					components "body" break
				}
				{
					call "mp_destroy"
				}
			}
			else component "tail_shaft"
			{
				tags add "tail_shaft_damaged"
			}
			{
				spawn "tank_die_particle"
			}
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "tail_shaft_damage"
				}
				{
					damage_report "tail_shaft" "component/airborne_M/tail_shaft_damaged"
				}
			}
			{
				if not tagged "crit_system_destroyed"				                                   			else
				{
					components "body" break
				}
				{
					call "mp_destroy"
				}
			}
			else component "tail_rotor"
			{
				tags add "tail_rotor_damaged"
			}
			{
				spawn "tank_die_particle"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "tail_rotor" "component/airborne_M/tail_rotor_damaged"
				}
				{
					link_sound "heli_damage_tail"		"vehicle/Helicopter/crash/heli_damage_tail"
				}
				{
					play_sound "heli_damage_tail"
				}
			}
			{
				if not tagged "crit_system_destroyed"				                                   			else
				{
					components "body" break
				}
				{
					call "mp_destroy"
				}
			}
			else component "pilot_panel"
			{
				tags add "driver_panel_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "driver_panel" "component/airborne_M/driver_panel_damaged"
				}
			}
			{
				spawn "tank_die_particle"
			}
			{
				if not tagged "crit_system_destroyed"				                                   			else
				{
					components "body" break
				}
				{
					call "mp_destroy"
				}
			}
			else component "hydrosystem"
			{
				tags add "hydrosystem_damaged"
			}
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "hydrosystem_damage"
				}
				{
					damage_report "hydrosystem" "component/airborne_M/hydrosystem_damaged"
				}
			}
			{
				if rand 0.15
				{
					call "_burn"
				}
			}
			else component "APU"
			{
				tags add "APU_damaged"
			}
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "apu_damage"
				}
				{
					damage_report "APU" "component/airborne_M/APU_damaged"
				}
			}
			{
				spawn "tank_die_particle"
			}
			{
				if rand 0.15
				{
					call "_burn"
				}
			}
			else component "ir_active_def"
			{
				tags add "ir_active_def_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "ir_active_def" "component/airborne_M/ir_active_def_damaged"
				}
			}
			{
				spawn "tank_die_particle"
			}
			else component "ir_active_def_2gen"
			{
				tags add "ir_active_def_2gen_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "ir_active_def_2gen" "component/airborne_M/ir_active_def_damaged"
				}
			}
			{
				spawn "tank_die_particle"
			}
			else component "fuel_tank_internal_a"
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "fuel_tank_damage"
				}
				{
					damage_report "fuel_tank_internal_a" "component/airborne_M/fuel_tank_damaged"
				}
				{
					if rand 0.8
					{
						burn fx "smoke_dead_norm" fake
					}
					{
						call "_burn"
					}
					{
						if rand 0.8
						{
							spawn "ex_air_big"
						}
					}
				}
			}
			else component "fuel_tank_internal_b"
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "fuel_tank_damage"
				}
				{
					damage_report "fuel_tank_internal_b" "component/airborne_M/fuel_tank_damaged"
				}
				{
					if rand 0.8
					{
						burn fx "smoke_dead_norm" fake
					}
					{
						call "_burn"
					}
					{
						if rand 0.8
						{
							spawn "ex_air_big"
						}
					}
				}
			}
			else component "fuel_tank_internal_c"
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "fuel_tank_damage"
				}
				{
					damage_report "fuel_tank_internal_c" "component/airborne_M/fuel_tank_damaged"
				}
				{
					if rand 0.8
					{
						burn fx "smoke_dead_norm" fake
					}
					{
						call "_burn"
					}
					{
						if rand 0.8
						{
							spawn "ex_air_big"
						}
					}
				}
			}
			else component "fuel_tank_internal_d"
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "fuel_tank_damage"
				}
				{
					damage_report "fuel_tank_internal_d" "component/airborne_M/fuel_tank_damaged"
				}
				{
					if rand 0.8
					{
						burn fx "smoke_dead_norm" fake
					}
					{
						call "_burn"
					}
					{
						if rand 0.8
						{
							spawn "ex_air_big"
						}
					}
				}
			}
			else component "fuel_tank_external_a"
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "fuel_tank_damage"
				}
				{
					damage_report "fuel_tank_external_a" "component/airborne_M/fuel_tank_damaged"
				}
				{
					if rand 0.8
					{
						burn fx "smoke_dead_norm" fake
					}
					{
						call "_burn"
					}
					{
						if rand 0.8
						{
							spawn "ex_air_big"
						}
					}
				}
			}
			else component "fuel_tank_external_b"
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "fuel_tank_damage"
				}
				{
					damage_report "fuel_tank_external_b" "component/airborne_M/fuel_tank_damaged"
				}
				{
					if rand 0.8
					{
						burn fx "smoke_dead_norm" fake
					}
					{
						call "_burn"
					}
					{
						if rand 0.8
						{
							spawn "ex_air_big"
						}
					}
				}
			}
			else component "fuel_tank_external_c"
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "fuel_tank_damage"
				}
				{
					damage_report "fuel_tank_external_c" "component/airborne_M/fuel_tank_damaged"
				}
				{
					if rand 0.8
					{
						burn fx "smoke_dead_norm" fake
					}
					{
						call "_burn"
					}
					{
						if rand 0.8
						{
							spawn "ex_air_big"
						}
					}
				}
			}
			else component "fuel_tank_external_d"
			{
				if not tagged "destroyed"				("stop_damage_sound")
				{
					play_sound "fuel_tank_damage"
				}
				{
					damage_report "fuel_tank_external_d" "component/airborne_M/fuel_tank_damaged"
				}
				{
					if rand 0.8
					{
						burn fx "smoke_dead_norm" fake
					}
					{
						call "_burn"
					}
					{
						if rand 0.8
						{
							spawn "ex_air_big"
						}
					}
				}
			}
			else component "PrPNK"
			{
				tags add "PrPNK_damaged"
			}
			{
				if not tagged "destroyed"					("stop_damage_sound")
				{
					play_sound "prpnk_damage"
				}
				{
					damage_report "PrPNK" "component/airborne_M/PrPNK_damaged"
				}
			}
			{
				spawn "tank_die_particle"
			}
			else component "gun"
			{
				tags add "gun_damaged"
			}
			{
				if not tagged "destroyed"					("stop_damage_sound")
				{
					play_sound "gun_damage"
				}
				{
					damage_report "gun" "component/airborne_M/gun_damaged"
				}
			}
			{
				spawn "tank_die_particle"
			}
			else component "mgun"
			{
				tags add "mgun_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "mgun" "component/airborne_M/mgun_damaged"
				}
			}
			{
				spawn "tank_die_particle"
			}
			else component "mgun1"
			{
				tags add "mgun1_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "mgun1" "component/airborne_M/mgun_damaged"
				}
			}
			{
				spawn "tank_die_particle"
			}
			else component "mgun2"
			{
				tags add "mgun2_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "mgun2" "component/airborne_M/mgun_damaged"
				}
			}
			{
				spawn "tank_die_particle"
			}
			else component "ptur"
			{
				tags add "ptur_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "ptur" "component/airborne_M/ptur_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "ptur1"
			{
				tags add "ptur1_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "ptur1" "component/airborne_M/ptur_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "ptur2"
			{
				tags add "ptur2_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "ptur2" "component/airborne_M/ptur_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "ptur3"
			{
				tags add "ptur3_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "ptur3" "component/airborne_M/ptur_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "ptur4"
			{
				tags add "ptur4_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "ptur4" "component/airborne_M/ptur_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "nar"
			{
				tags add "nar_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "nar" "component/airborne_M/nar_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "nar1"
			{
				tags add "nar1_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "nar1" "component/airborne_M/nar_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "nar2"
			{
				tags add "nar2_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "nar2" "component/airborne_M/nar_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "nar3"
			{
				tags add "nar3_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "nar3" "component/airborne_M/nar_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "nar4"
			{
				tags add "nar4_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "nar4" "component/airborne_M/nar_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "nar5"
			{
				tags add "nar5_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "nar5" "component/airborne_M/nar_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "nar6"
			{
				tags add "nar6_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "nar6" "component/airborne_M/nar_damaged"
				}
			}
			{
				spawn "ex_air_big"
			}
			else component "flares1"
			{
				tags add "flares1_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "flares1" "component/airborne_M/flares_damaged"
				}
			}
			else component "flares2"
			{
				tags add "flares2_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "flares2" "component/airborne_M/flares_damaged"
				}
			}
			else component "chaff1"
			{
				tags add "chaff1_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "chaff1" "component/airborne_M/chaff_damaged"
				}
			}
			else component "chaff2"
			{
				tags add "chaff2_damaged"
			}
			{
				if not tagged "destroyed"
				{
					damage_report "chaff2" "component/airborne_M/chaff_damaged"
				}
			}
			else component "ammo_storage_autocannon"
			{
				if not tagged "destroyed"
				{
					spawn "ex_air_big"
				}
				{
					blastwave c4 3 r0 2 r1 6
				}
				{
					delay 0.2 0.5
					{
						spawn "ex_air_big"
					}
					{
						blastwave c4 3 r0 2 r1 6 position
					}
				}
				{
					delay  0.6 1
					{
						spawn "ex_air_big"
					}
					{
						blastwave c4 3 r0 2 r1 6 position
					}
				}
				{
					delay 1 1.2
					{
						spawn "ex_air_big"
					}
					{
						blastwave c4 3 r0 2 r1 6 position
					}
				}
				{
					delay 1.3 1.5
					{
						spawn "ex_air_big"
					}
					{
						blastwave c4 3 r0 2 r1 6 position
					}
				}
				{
					if rand 0.3
					{
						clear_inventory
					}
					{
						tags add "cwfs_set_fuel"
					}
				}
				{
					if rand 0.2
					{
						call "_explosion"
					}
				}
			}
			else component "ammo_storage_mgun"
			{
				if not tagged "destroyed"
				{
					spawn "ex_air_norm"
				}
				{
					blastwave c4 2 r0 1 r1 3 position
				}
				{
					delay 0.2 0.5
					{
						spawn "ex_air_norm"
					}
					{
						blastwave c4 2 r0 1 r1 3 position
					}
				}
				{
					delay  0.6 1
					{
						spawn "ex_air_norm"
					}
					{
						blastwave c4 2 r0 1 r1 3 position
					}
				}
				{
					delay 1 1.2
					{
						spawn "ex_air_norm"
					}
					{
						blastwave c4 2 r0 1 r1 3 position
					}
				}
				{
					delay 1.3 1.5
					{
						spawn "ex_air_norm"
					}
					{
						blastwave c4 2 r0 1 r1 3 position
					}
				}
			}
			else component "electronics"
			{
				tags add "electronics_damaged"
			}
			{
				if not tagged "destroyed"					("stop_damage_sound")
				{
					play_sound "electronics_damage"
				}
				{
					damage_report "electronics" "component/airborne_M/electronics_damaged"
				}
			}
			{
				spawn "tank_die_particle"
			}
		}
		{
			call "update_lights"
		}
		{
			call "check_moveability"
		}
	}
	{
		on repair
		{
			if component "wheel_back"
			{
				tags remove "wheel_back_damaged"
			}
			{
				damage_report "wheel_back" "component/airborne_M/wheels_repaired"
			}
			else component "retract_wheelR"
			{
				tags remove "retract_wheelR_damaged"
			}
			{
				damage_report "retract_wheelR" "component/airborne_M/wheels_repaired"
			}
			else component "retract_wheelL"
			{
				tags remove "retract_wheelL_damaged"
			}
			{
				damage_report "retract_wheelL" "component/airborne_M/wheels_repaired"
			}
			else component "engine"
			{
				tags remove "engine_damaged"
			}
			{
				damage_report "engine" "component/airborne_M/engine_repaired"
			}
			{
				tags remove "crit_system_destroyed"
			}
			{
				components "ammo_storage_mgun" repair
			}
			{
				components "ammo_storage_autocannon" repair
			}
			{
				components "fuel_tank_internal_a" repair
			}
			{
				components "fuel_tank_internal_b" repair
			}
			{
				components "fuel_tank_internal_c" repair
			}
			{
				components "fuel_tank_internal_d" repair
			}
			else component "engine1"
			{
				tags remove "engine1_damaged"
			}
			{
				damage_report "engine1" "component/airborne_M/engine1_repaired"
			}
			{
				tags remove "crit_system_destroyed"
			}
			{
				components "ammo_storage_mgun" repair
			}
			{
				components "ammo_storage_autocannon" repair
			}
			{
				components "fuel_tank_internal_a" repair
			}
			{
				components "fuel_tank_internal_b" repair
			}
			{
				components "fuel_tank_internal_c" repair
			}
			{
				components "fuel_tank_internal_d" repair
			}
			else component "engine2"
			{
				tags remove "engine2_damaged"
			}
			{
				damage_report "engine2" "component/airborne_M/engine2_repaired"
			}
			{
				tags remove "crit_system_destroyed"
			}
			{
				components "ammo_storage_mgun" repair
			}
			{
				components "ammo_storage_autocannon" repair
			}
			{
				components "fuel_tank_internal_a" repair
			}
			{
				components "fuel_tank_internal_b" repair
			}
			{
				components "fuel_tank_internal_c" repair
			}
			{
				components "fuel_tank_internal_d" repair
			}
			else component "main_reductor"
			{
				tags remove "main_reductor_damaged"
			}
			{
				damage_report "main_reductor" "component/airborne_M/main_reductor_repaired"
			}
			{
				tags remove "crit_system_destroyed"
			}
			{
				components "ammo_storage_mgun" repair
			}
			{
				components "ammo_storage_autocannon" repair
			}
			{
				components "fuel_tank_internal_a" repair
			}
			{
				components "fuel_tank_internal_b" repair
			}
			{
				components "fuel_tank_internal_c" repair
			}
			{
				components "fuel_tank_internal_d" repair
			}
			else component "propeller"
			{
				tags remove "propeller_damaged"
			}
			{
				damage_report "propeller" "component/airborne_M/propeller_repaired"
			}
			{
				tags remove "crit_system_destroyed"
			}
			{
				components "ammo_storage_mgun" repair
			}
			{
				components "ammo_storage_autocannon" repair
			}
			{
				components "fuel_tank_internal_a" repair
			}
			{
				components "fuel_tank_internal_b" repair
			}
			{
				components "fuel_tank_internal_c" repair
			}
			{
				components "fuel_tank_internal_d" repair
			}
			else component "tail_shaft"
			{
				tags remove "tail_shaft_damaged"
			}
			{
				damage_report "tail_shaft" "component/airborne_M/tail_shaft_repaired"
			}
			{
				tags remove "crit_system_destroyed"
			}
			{
				components "ammo_storage_mgun" repair
			}
			{
				components "ammo_storage_autocannon" repair
			}
			{
				components "fuel_tank_internal_a" repair
			}
			{
				components "fuel_tank_internal_b" repair
			}
			{
				components "fuel_tank_internal_c" repair
			}
			{
				components "fuel_tank_internal_d" repair
			}
			else component "tail_rotor"
			{
				tags remove "tail_rotor_damaged"
			}
			{
				damage_report "tail_rotor" "component/airborne_M/tail_rotor_repaired"
			}
			{
				tags remove "crit_system_destroyed"
			}
			{
				components "ammo_storage_mgun" repair
			}
			{
				components "ammo_storage_autocannon" repair
			}
			{
				components "fuel_tank_internal_a" repair
			}
			{
				components "fuel_tank_internal_b" repair
			}
			{
				components "fuel_tank_internal_c" repair
			}
			{
				components "fuel_tank_internal_d" repair
			}
			else component "pilot_panel"
			{
				tags remove "pilot_panel_damaged"
			}
			{
				damage_report "pilot_panel" "component/airborne_M/pilot_panel_repaired"
			}
			{
				tags remove "crit_system_destroyed"
			}
			{
				components "ammo_storage_mgun" repair
			}
			{
				components "ammo_storage_autocannon" repair
			}
			{
				components "fuel_tank_internal_a" repair
			}
			{
				components "fuel_tank_internal_b" repair
			}
			{
				components "fuel_tank_internal_c" repair
			}
			{
				components "fuel_tank_internal_d" repair
			}
			else component "hydrosystem"
			{
				tags remove "hydrosystem_damaged"
			}
			{
				damage_report "hydrosystem" "component/airborne_M/hydrosystem_repaired"
			}
			else component "APU"
			{
				tags remove "APU_damaged"
			}
			{
				damage_report "APU" "component/airborne_M/APU_repaired"
			}
		}
		{
			if component "PrPNK"
			{
				tags remove "PrPNK_damaged"
			}
			{
				damage_report "PrPNK" "component/airborne_M/PrPNK_repaired"
			}
			else component "gun"
			{
				tags remove "gun_damaged"
			}
			{
				damage_report "gun" "component/airborne_M/gun_repaired"
			}
			else component "mgun"
			{
				tags remove "mgun_damaged"
			}
			{
				damage_report "mgun" "component/airborne_M/mgun_repaired"
			}
			else component "mgun1"
			{
				tags remove "mgun1_damaged"
			}
			{
				damage_report "mgun1" "component/airborne_M/mgun_repaired"
			}
			else component "mgun2"
			{
				tags remove "mgun2_damaged"
			}
			{
				damage_report "mgun2" "component/airborne_M/mgun_repaired"
			}
			else component "ptur"
			{
				tags remove "ptur_damaged"
			}
			{
				damage_report "ptur" "component/airborne_M/ptur_repaired"
			}
			else component "ptur1"
			{
				tags remove "ptur1_damaged"
			}
			{
				damage_report "ptur1" "component/airborne_M/ptur_repaired"
			}
			else component "ptur2"
			{
				tags remove "ptur2_damaged"
			}
			{
				damage_report "ptur2" "component/airborne_M/ptur_repaired"
			}
			else component "ptur3"
			{
				tags remove "ptur3_damaged"
			}
			{
				damage_report "ptur3" "component/airborne_M/ptur_repaired"
			}
			else component "ptur4"
			{
				tags remove "ptur4_damaged"
			}
			{
				damage_report "ptur4" "component/airborne_M/ptur_repaired"
			}
			else component "nar"
			{
				tags remove "nar_damaged"
			}
			{
				damage_report "nar" "component/airborne_M/nar_repaired"
			}
			else component "nar1"
			{
				tags remove "nar1_damaged"
			}
			{
				damage_report "nar1" "component/airborne_M/nar_repaired"
			}
			else component "nar2"
			{
				tags remove "nar2_damaged"
			}
			{
				damage_report "nar2" "component/airborne_M/nar_repaired"
			}
			else component "nar3"
			{
				tags remove "nar3_damaged"
			}
			{
				damage_report "nar3" "component/airborne_M/nar_repaired"
			}
			else component "nar4"
			{
				tags remove "nar4_damaged"
			}
			{
				damage_report "nar4" "component/airborne_M/nar_repaired"
			}
			else component "nar5"
			{
				tags remove "nar5_damaged"
			}
			{
				damage_report "nar5" "component/airborne_M/nar_repaired"
			}
			else component "nar6"
			{
				tags remove "nar6_damaged"
			}
			{
				damage_report "nar6" "component/airborne_M/nar_repaired"
			}
			else component "flares1"
			{
				tags remove "flares1_damaged"
			}
			{
				damage_report "flares1" "component/airborne_M/flares_repaired"
			}
			else component "flares2"
			{
				tags remove "flares2_damaged"
			}
			{
				damage_report "flares2" "component/airborne_M/flares_repaired"
			}
			else component "chaff1"
			{
				tags remove "chaff1_damaged"
			}
			{
				damage_report "chaff1" "component/airborne_M/chaff_repaired"
			}
			else component "chaff2"
			{
				tags remove "chaff2_damaged"
			}
			{
				damage_report "chaff2" "component/airborne_M/chaff_repaired"
			}
			else component "electronics"
			{
				tags remove "electronic_damaged"
			}
			{
				damage_report "electronics" "component/airborne_M/electronics_repaired"
			}
			else component "ir_active_def"
			{
				tags remove "ir_active_def_damaged"
			}
			{
				damage_report "ir_active_def" "component/airborne_M/ir_active_def_repaired"
			}
			else component "ir_active_def_2gen"
			{
				tags remove "ir_active_def_2gen_damaged"
			}
			{
				damage_report "ir_active_def_2gen" "component/airborne_M/ir_active_def_repaired"
			}
		}
		{
			call "update_lights"
		}
		{
			call "check_moveability"
		}
	}
	(define "burn_engine"
	{
		if not tagged "burned"
		{
			if not able "exploded"
			{
				damage_report "engine" "component/burn_engine"
			}
			{
				if rand %engine
				{
					add_view "smoke_dead_norm" "burn_fire" "FXsmoke1"
				}
				{
					add_view "smoke_dead_norm" "burn_fire" "FXsmoke2"
				}
			}
			{
				if rand %engine1
				{
					add_view "smoke_dead_norm" "burn_fire" "FXsmoke1"
				}
			}
			{
				if rand %engine2
				{
					add_view "smoke_dead_norm" "burn_fire" "FXsmoke2"
				}
			}
			{
				view start "burn_fire"
			}
			{
				if rand %engine
				{
					add_view "smoke_black" "burn_fire" "FXsmoke1"
				}
				{
					add_view "smoke_black" "burn_fire" "FXsmoke2"
				}
			}
			{
				if rand %engine1
				{
					add_view "smoke_black" "burn_fire" "FXsmoke1"
				}
			}
			{
				if rand %engine2
				{
					add_view "smoke_black" "burn_fire" "FXsmoke2"
				}
			}
			{
				play_sound "flame" 1
			}
			{
				view start "burn_fire"
			}
			{
				set "burn_fire" 1
			}
			{
				components "fire_indicator" break
			}
			{
				if rand 0.5
				{
					explosive 1
				}
				{
					tags add "burned"
				}
				{
					burn time 12
				}
				{
					delay 10
					{
						if tagged "heli_in_flight"
						{
							if rand %engine
							{
								components "engine" break
							}
						}
						{
							start_sound "crush/medium/metal"
						}
						{
							call "check_moveability"
						}
						{
							delay 5 4
							{
								if rand 0.5
								{
									call "mp_destroy"
								}
							}
						}
					}
					{
						call "check_moveability"
					}
				}
				{
					delay 12
					{
						explosive 0
					}
					{
						view stop "burn_fire"
					}
					{
						stop_sound "flame"
					}
					{
						set "burn_fire" 0
					}
					{
						call "burn_emit"
					}
					{
						set "burning" 0
					}
					{
						if tagged "heli_in_flight"
						{
							call "mp_destroy"
						}
						{
							if rand 0.3
							{
								call "_explosion"
							}
							else
							{
								able "burning" 0
							}
						}
					}
					{
						components "fire_indicator" repair
					}
					{
						able "burning" 0
					}
					{
						damage_report "engine" "component/antifire"
					}
				}
				else
				{
					delay 12
					{
						damage_report "engine" "component/antifire"
					}
					{
						view stop "burn_fire"
					}
					{
						stop_sound "flame"
					}
					{
						set "burn_fire" 0
					}
					{
						set "burning" 0
					}
					{
						components "fire_indicator" repair
					}
				}
			}
		}
	}
	)
	{
		on "_burn" overload
		{
			damage_report "engine" "component/burn_fire"
		}
		{
			log "burn_volume"
		}
		{
			if not burned
			{
				if rand 0.5
				{
					log "burn_engine"
				}
				("burn_engine" engine(0) engine1(1) engine2(0))				else
				{
					log "burn_engine"
				}
				("burn_engine" engine(0) engine1(0) engine2(1))
			}
		}
	}
	{
		on "burn_volume" overload
		{
			log "burn_volume"
		}
		{
			if not burned
			{
				if volume "engine"
				{
					log "burn_engine"
				}
				("burn_engine" engine(1) engine1(0) engine2(0))				else volume "engine1"
				{
					log "burn_engine"
				}
				("burn_engine" engine(0) engine1(1) engine2(0))				else volume "engine2"
				{
					log "burn_engine"
				}
				("burn_engine" engine(0) engine1(0) engine2(1))
			}
		}
	}
	{
		on "mp_destroy" overload
		{
			drop_orders
		}
		{
			reset_manual_control
		}
		{
			able select 0
		}
		{
			able repaired 0
		}
		{
			unlink_trailer
		}
		{
			call "engine_stop"
		}
		{
			if not tagged "destroyed"
			{
				damage_report "body" "component/body_broken"
			}
			{
				if not tagged "body_break"
				{
					components "body" break
				}
				{
					call "stat_break"
				}
			}
		}
		{
			crew_emit
		}
		{
			delay 2
			{
				tags add "destroyed"
			}
			{
				kick_entity_manager
			}
			{
				kill_crew
			}
		}
		{
			call "burn_emit"
		}
	}
	{
		on "overheat_fast"
		{
			if not tagged "destroyed"
			{
				set "overheating_fast" 1
			}
			{
				set "overheating_fast_1" 0
			}
			{
				set "overheating_fast_2" 0
			}
			{
				delay 6
				{
					if "overheating_fast"
					{
						damage_report "body" "component/overheat"
					}
					{
						if rand 0.15
						{
							call "_burn"
						}
					}
					{
						set "overheating_fast_1" 1
					}
				}
			}
			{
				delay 12
				{
					if "overheating_fast_1"
					{
						damage_report "body" "component/strong_overheat"
					}
					{
						if rand 0.15
						{
							call "_burn"
						}
					}
					{
						set "overheating_fast_2" 1
					}
					{
						set "overheating_fast_1" 0
					}
				}
			}
			{
				delay 18
				{
					if "overheating_fast_2"
					{
						call "fall"
					}
					{
						call "_burn"
					}
					{
						set "overheating_fast_2" 0
					}
				}
			}
		}
	}
	{
		on "overheat"
		{
			if not tagged "destroyed"
			{
				set "overheating" 1
			}
			{
				set "overheating_1" 0
			}
			{
				set "overheating_2" 0
			}
			{
				delay 25
				{
					if "overheating"
					{
						damage_report "body" "component/overheat"
					}
					{
						if rand 0.15
						{
							call "_burn"
						}
					}
					{
						set "overheating_1" 1
					}
				}
			}
			{
				delay 50
				{
					if "overheating_1"
					{
						damage_report "body" "component/strong_overheat"
					}
					{
						if rand 0.15
						{
							call "_burn"
						}
					}
					{
						set "overheating_2" 1
					}
					{
						set "overheating_1" 0
					}
				}
			}
			{
				delay 75
				{
					if "overheating_2"
					{
						call "fall"
					}
					{
						call "_burn"
					}
					{
						set "overheating_2" 0
					}
				}
			}
		}
	}
	{
		on "delayed_fall"
		{
			set "delayed_fall" 1
		}
		{
			delay 18 "delayed_fall"
			{
				if "delayed_fall"
				{
					call "fall"
				}
			}
		}
	}
	{
		on "delayed_fall_long"
		{
			set "delayed_fall_long" 1
		}
		{
			delay 35 "delayed_fall_long"
			{
				if "delayed_fall_long"
				{
					call "fall"
				}
			}
		}
	}
	{
		on "fall" overload
		{
			if not "fall"
			{
				set "fall" 1
			}
			{
				if altitude 3
				{
					impulse up -1 cy 150
				}
				{
					if not altitude 30
					{
						ani_play "wheels" -0.2
					}
					{
						ani_play "basis" -2
					}
					{
						ani_stop "cwhs_hover"
					}
					{
						tags add "cwhs_landing"
					}
				}
				else
				{
					if not tagged "heli_in_flight"
					{
						impulse up 0.1
					}
				}
			}
			{
				delay 2
				{
					add_view "smoke_aero_dead_big" "fire" "body"
				}
				{
					view start "fire"
				}
				{
					delay 10
					{
						view stop "fire"
					}
				}
				{
					burn volume "body" fx "smoke_aero_big" time 10 fake
				}
				{
					burn volume "engine" fx "smoke_aero_big" time 10 fake
				}
				{
					delay 10.1
					{
						burn volume "body" fx "smoke_black" time 40 10 fake
					}
				}
			}
			{
				tags remove "air"
			}
			{
				ani_stop "cwhs_hover"
			}
		}
		{
			delay 10
			{
				set "fall" 0
			}
			{
				kill_crew
			}
			{
				call "mp_destroy"
			}
		}
	}
	{
		on ground_hit overload
		{
			spawn "spheredust_big_short"
		}
		{
			call "collide"
		}
		{
			constrain_velocity 40
		}
		{
			set "engine_started" 0
		}
		{
			tags remove "engine_started"
		}
		{
			ani_stop "engine_start"
		}
		{
			ani_stop "engine_work"
		}
		{
			play_sound "engine_stop"
		}
		{
			ani_play "engine_stop" 0.1
		}
		{
			stop_sound "engine_start"
		}
		{
			stop_sound "engine_work"
		}
	}
	{
		on "die"
		{
			chassis_work 0
		}
		{
			drop_orders
		}
		{
			call "engine_stop"
		}
		{
			stop_sound "fall"
		}
		{
			stop_sound "engine_stop"
		}
		{
			explosive 0
		}
		{
			burn stop
		}
		{
			bone hide "engine_work"
		}
		{
			tags add "destroyed"
		}
	}
	{
		on contact overload
		{
			if effector "vehicle"
			{
				call "collide"
			}
			else effector "stack"			else effector "construction"
			{
				call "collide"
			}
			else effector "tree"
			{
				call "collide"
			}
			else effector "fence"
			{
				if volume "part"
				{
					call "tear_part"
				}
			}
		}
	}
	{
		on "collide" overload
		{
			view pause "flare_right"
		}
		{
			view pause "flare_left"
		}
		{
			view pause "chaff_right"
		}
		{
			view pause "chaff_left"
		}
		{
			if volume "body"
			{
				if work "propeller"
				{
					if velocity 93
					{
						call "explosion"
					}
				}
				{
					if velocity 87
					{
						kill_crew
					}
				}
				else
				{
					if velocity 85
					{
						call "explosion"
					}
				}
				{
					if velocity 77
					{
						kill_crew
					}
				}
			}
			{
				call "mp_destroy"
			}
			else volume "propeller_up"
			{
				call "tear_propeller_up"
			}
			else volume "propeller_down"
			{
				call "tear_propeller_down"
			}
			else volume "propeller_tail"
			{
				call "tear_propeller_tail"
			}
			else volume "wheelright"
			{
				call "tear_wheelright"
			}
			else volume "wheelleft"
			{
				call "tear_wheelleft"
			}
			else volume "wheelfront"
			{
				call "tear_wheelfront"
			}
			else volume "part"
			{
				call "tear_part"
			}
		}
	}
	{
		on "tear_propeller_up"
		{
			spawn "propeller_hit"
		}
		{
			spawn "propeller_hit2" "propeller" x
		}
		{
			spawn "propeller_hit2" "propeller" x
		}
		{
			spawn "propeller_hit2" "propeller" x
		}
		{
			ani_stop "engine_work"
		}
		{
			ani_play "engine_stop"
		}
		{
			components "propeller" destroy
		}
		{
			volumes "propeller_up" disable all
		}
		{
			volumes "propeller_up_part" disable all
		}
		{
			call "tear_propeller_up1"
		}
	}
	{
		on "tear_propeller_up1"
		{
			bone cut "propeller"
		}
	}
	{
		on "tear_propeller_down"
		{
			ani_stop "engine_work"
		}
		{
			ani_play "engine_stop"
		}
		{
			spawn "propeller_hit"
		}
		{
			spawn "propeller_hit2" "propeller1" x
		}
		{
			spawn "propeller_hit2" "propeller1" x
		}
		{
			spawn "propeller_hit2" "propeller1" x
		}
		{
			components "propeller" destroy
		}
		{
			volumes "propeller_down" disable all
		}
		{
			volumes "propeller_down_part" disable all
		}
		{
			call "tear_propeller_down1"
		}
	}
	{
		on "tear_propeller_down1"
		{
			bone cut "propeller1"
		}
	}
	{
		on "tear_propeller_tail"
		{
			ani_stop "engine_work"
		}
		{
			ani_play "engine_stop"
		}
		{
			spawn "propeller_hit"
		}
		{
			spawn "propeller_hit3" "propeller1" x
		}
		{
			spawn "propeller_hit3" "propeller1" x
		}
		{
			spawn "propeller_hit3" "propeller1" x
		}
		{
			ani_stop "engine_work"
		}
		{
			components "tail_rotor" destroy
		}
		{
			volumes "propeller_tail" disable all
		}
		{
			volumes "propeller_tail_part" disable all
		}
		{
			call "tear_propeller_tail1"
		}
		{
			call "fall"
		}
	}
	{
		on "tear_propeller_tail1"
		{
			bone cut "propeller1"
		}
	}
	{
		on "tear_wheelright" overload
		{
			spawn "spheredust_big_short"
		}
		{
			component destroy
		}
		{
			volume disable contact contact_ground
		}
		{
			tear "piece_big_airborne_wing" bone from_volume
			{
				impulse up 2 1 dir 2 1
			}
		}
	}
	{
		on "tear_wheelleft" overload
		{
			spawn "spheredust_big_short"
		}
		{
			component destroy
		}
		{
			volume disable contact contact_ground
		}
		{
			tear "piece_big_airborne_wing" bone from_volume
			{
				impulse up 2 1 dir 2 1
			}
		}
	}
	{
		on "tear_wheelfront" overload
		{
			spawn "spheredust_big_short"
		}
		{
			component destroy
		}
		{
			volume disable contact contact_ground
		}
		{
			tear "piece_big_airborne_wing" bone from_volume
			{
				impulse up 2 1 dir 2 1
			}
		}
	}
	{
		on "tear_part" overload
		{
			spawn "spheredust_big_short"
		}
		{
			component destroy
		}
		{
			volume disable contact contact_ground
		}
		{
			tear "piece_big_airborne_wing" bone from_volume
			{
				impulse up 2 1 dir 2 1
			}
		}
	}
	{
		on "_explosion" overload
		{
			link_sound "ground_crash"		"vehicle/Helicopter/crash/crash"
		}
		{
			play_sound "ground_crash"
		}
		{
			call "mp_destroy"
		}
		{
			view pause "flare_right"
		}
		{
			view pause "flare_left"
		}
		{
			view pause "chaff_right"
		}
		{
			view pause "chaff_left"
		}
		{
			kill_crew
		}
		{
			able select 0
		}
		{
			clear_inventory
		}
		{
			call "die"
		}
		{
			add_view "aero_die" "fire" "body"
		}
		{
			add_view "aero_die_fire" "fire" "body"
		}
		{
			view start "fire"
		}
		{
			spawn "aero_die_particle"
		}
		{
			tags add "destroyed"
		}
		{
			tags remove "air"
		}
		{
			ani_stop "cwhs_hover"
		}
		{
			impulse up 0.1 com
		}
		{
			delay 0.1				(define "cut_part"
			{
				if rand %1
				{
					components %0 destroy
				}
				{
					tear "piece_big_airborne_wing" bone %0
					{
						impulse up 2 1 dir 2 1
					}
				}
			}
			)
			{
				delay_ex 0
				{
					set "no_burn_volumes" 1
				}
				{
					set_skeleton "_xx" sync
				}
				{
					ani_play "death"
				}
			}
			("cut_part" args "part1"		0.5)				("cut_part" args "part2"		0.5)				("cut_part" args "part3"		0.5)				("cut_part" args "part4"		0.5)				("cut_part" args "part5"		0.5)				("cut_part" args "part6"		0.5)				("cut_part" args "wingr1"		0.5)				("cut_part" args "wingl1"		0.5)				("cut_part" args "wingr2"		0.5)				("cut_part" args "wingl2"		0.5)				("cut_part" args "body_back"	0.5)				("cut_part" args "propeller"	1.0)	                                 				("cut_part" args "propeller1"	1.0)				("cut_part" args "tail_rotor"	1.0)
			{
				volumes "propeller" disable all
			}
			{
				volumes "propeller1" disable all
			}
			{
				volumes "propeller2" disable all
			}
			{
				volumes "propeller3" disable all
			}
			{
				volumes "propeller4" disable all
			}
			{
				volumes "propeller5" disable all
			}
			{
				volumes "propeller6" disable all
			}
			{
				volumes "propeller11" disable all
			}
			{
				volumes "propeller21" disable all
			}
			{
				volumes "propeller31" disable all
			}
			{
				volumes "propeller41" disable all
			}
			{
				volumes "propeller51" disable all
			}
			{
				volumes "propeller61" disable all
			}
			{
				volumes "propeller11_part" enable all
			}
			{
				volumes "propeller21_part" enable all
			}
			{
				volumes "propeller31_part" enable all
			}
			{
				volumes "propeller41_part" enable all
			}
			{
				volumes "propeller51_part" enable all
			}
			{
				volumes "propeller61_part" enable all
			}
			{
				volumes "propeller1_part" enable all
			}
			{
				volumes "propeller2_part" enable all
			}
			{
				volumes "propeller3_part" enable all
			}
			{
				volumes "propeller4_part" enable all
			}
			{
				volumes "propeller5_part" enable all
			}
			{
				volumes "propeller6_part" enable all
			}
			{
				volumes disable obstacle
			}
			{
				volumes "body" enable obstacle
			}
			{
				volumes "body_back" disable obstacle
			}
			{
				area rebuild
			}
			{
				delay 5
				{
					view pause "flare_right"
				}
				{
					view pause "flare_left"
				}
				{
					view pause "chaff_right"
				}
				{
					view pause "chaff_left"
				}
			}
		}
		{
			blastwave c4 7 r0 5 r1 8
		}
		{
			fire radius 8 time 4 heating 6
		}
	}
	{
		on "air_attack" overload
		{
			start_sound "vehicle/helicopter/low_pass" ambient
		}
		{
			call "drop_flares"
		}
		{
			delay 2
			{
				call "drop_flares"
			}
		}
		{
			delay 4
			{
				call "drop_flares"
			}
		}
		{
			tags add "air_attacking"
		}
		{
			delay 5
			{
				tags remove "air_attacking"
			}
		}
	}
	{
		on "update_power"
		{
			if not work "engine"
			{
				tags add "no_power"
			}
			{
				components "power_indicator" break
			}
			else not work "engine1"
			{
				if not work "engine2"
				{
					tags add "no_power"
				}
				{
					components "power_indicator" break
				}
				else
				{
					tags remove "no_power"
				}
				{
					components "power_indicator" repair
				}
			}
			else
			{
				tags remove "no_power"
			}
			{
				components "power_indicator" repair
			}
		}
		{
			call "update_weaponry"
		}
	}
	{
		on "IR_ff_missile_launch"
		{
			weapon_work "IR_designator" 0
		}
		{
			delay 5
			{
				call "update_weaponry"
			}
		}
	}
	{
		on fire "flare_dropper" overload
		{
			call "drop_flares"
		}
	}
	{
		on fire "gun" overload
		{
			view start "flashbarrel1"
		}
		{
			view start "shell"
		}
		{
			kill_delay "shell"
		}
		{
			delay 0.12
			{
				view start "zenite_smoke"
			}
			{
				delay 8 5
				{
					view pause "zenite_smoke"
				}
			}
		}
		{
			delay 0.2 "shell"
			{
				view pause "shell"
			}
		}
		{
			delay 0.42
			{
				view pause "flashbarrel1"
			}
		}
		{
			ani_play "fire"
		}
	}
	{
		on fire "ptur" ("cw_check_shooting" weap_id(ptur))
	}
	{
		on fire "ptur1" ("cw_check_shooting" weap_id(ptur1))
	}
	{
		on fire "ptur2" ("cw_check_shooting" weap_id(ptur2))
	}
	{
		on fire "ptur3" ("cw_check_shooting" weap_id(ptur3))
	}
	{
		on fire "ptur4" ("cw_check_shooting" weap_id(ptur4))
	}
	{
		on fire "nar" ("cw_check_shooting" weap_id(nar))
	}
	{
		on fire "nar1" ("cw_check_shooting" weap_id(nar1))
	}
	{
		on fire "nar2" ("cw_check_shooting" weap_id(nar2))
	}
	{
		on fire "nar3" ("cw_check_shooting" weap_id(nar3))
	}
	{
		on fire "nar4" ("cw_check_shooting" weap_id(nar4))
	}
	{
		on fire "nar5" ("cw_check_shooting" weap_id(nar5))
	}
	{
		on fire "nar6" ("cw_check_shooting" weap_id(nar6))
	}
	(define "paradrop_crew"
	{
		with_linked_entity "%0"
		{
			get_off
		}
	}
	)
	{
		on "passengers_off"
		{
			with_linked_entity "passenger00"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger01"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger02"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger03"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger04"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger05"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger06"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger07"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger08"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger09"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger10"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger11"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger12"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger13"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger14"
			{
				get_off
			}
		}
		{
			with_linked_entity "passenger15"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat1"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat2"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat3"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat4"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat5"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat6"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat7"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat8"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat9"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat01"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat02"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat03"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat04"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat05"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat06"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat07"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat08"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat09"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat10"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat11"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat12"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat13"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat14"
			{
				get_off
			}
		}
		{
			with_linked_entity "seat15"
			{
				get_off
			}
		}
	}
	{
		on "paradrop"
		{
			call "passengers_off"
		}
		{
			delay 1
			{
				call "passengers_off"
			}
		}
		{
			delay 2
			{
				call "passengers_off"
			}
		}
		{
			delay 3
			{
				call "passengers_off"
			}
		}
		{
			delay 4
			{
				call "passengers_off"
			}
		}
		{
			delay 5
			{
				call "passengers_off"
			}
		}
		{
			delay 6
			{
				call "passengers_off"
			}
		}
		{
			delay 7
			{
				call "passengers_off"
			}
		}
		{
			delay 8
			{
				call "passengers_off"
			}
		}
		{
			delay 9
			{
				call "passengers_off"
			}
		}
		{
			delay 10
			{
				call "passengers_off"
			}
		}
		{
			delay 11
			{
				call "passengers_off"
			}
		}
		{
			delay 12
			{
				call "passengers_off"
			}
		}
		{
			delay 13
			{
				call "passengers_off"
			}
		}
		{
			delay 14
			{
				call "passengers_off"
			}
		}
		{
			delay 15
			{
				call "passengers_off"
			}
		}
		{
			delay 16
			{
				call "passengers_off"
			}
		}
		{
			delay 17
			{
				call "passengers_off"
			}
		}
		{
			delay 18
			{
				call "passengers_off"
			}
		}
		{
			delay 19
			{
				call "passengers_off"
			}
		}
	}
	{
		on "specability"
		{
			if not "specability"
			{
				set "specability" 1
			}
			{
				damage_report "body" "component/guided_weap_disabled"
			}
			{
				components "hweap_indicator" break
			}
			{
				call "update_weaponry"
			}
			else
			{
				set "specability" 0
			}
			{
				damage_report "body" "component/guided_weap_enabled"
			}
			{
				components "hweap_indicator" repair
			}
			{
				call "update_weaponry"
			}
		}
	}
	{
		on "diagnostics"
		{
			if not work "wheel_back"
			{
				damage_report "wheel_back" "component/airborne_M/wheels_damaged"
			}
			else not work "retract_wheelR_damaged"
			{
				damage_report "retract_wheelR" "component/airborne_M/wheels_damaged"
			}
			else not work "retract_wheelL"
			{
				damage_report "retract_wheelL" "component/airborne_M/wheels_damaged"
			}
		}
		{
			if not work "engine"
			{
				damage_report "engine" "component/airborne_M/engine_damaged"
			}
		}
		{
			if not work "engine1"
			{
				damage_report "engine1" "component/airborne_M/engine1_damaged"
			}
		}
		{
			if not work "engine2"
			{
				damage_report "engine2" "component/airborne_M/engine2_damaged"
			}
		}
		{
			if not work "main_reductor"
			{
				damage_report "main_reductor" "component/airborne_M/main_reductor_damaged"
			}
		}
		{
			if not work "propeller"
			{
				damage_report "propeller" "component/airborne_M/propeller_damaged"
			}
		}
		{
			if not work "tail_shaft"
			{
				damage_report "tail_shaft" "component/airborne_M/tail_shaft_damaged"
			}
		}
		{
			if not work "tail_rotor"
			{
				damage_report "tail_rotor" "component/airborne_M/tail_rotor_damaged"
			}
		}
		{
			if not work "pilot_panel"
			{
				damage_report "driver_panel" "component/airborne_M/driver_panel_damaged"
			}
		}
		{
			if not work "hydrosystem"
			{
				damage_report "hydrosystem" "component/airborne_M/hydrosystem_damaged"
			}
		}
		{
			if not work "APU"
			{
				damage_report "APU" "component/airborne_M/APU_damaged"
			}
		}
		{
			if not work "ir_active_def"
			{
				damage_report "ir_active_def" "component/airborne_M/ir_active_def_damaged"
			}
			else not work "ir_active_def_2gen"
			{
				damage_report "ir_active_def_2gen" "component/airborne_M/ir_active_def_damaged"
			}
		}
		{
			if not work "PrPNK"
			{
				damage_report "PrPNK" "component/airborne_M/PrPNK_damaged"
			}
		}
		{
			if not work "gun"
			{
				damage_report "gun" "component/airborne_M/gun_damaged"
			}
		}
		{
			if not work "mgun"
			{
				damage_report "mgun" "component/airborne_M/mgun_damaged"
			}
			else not work "mgun1"
			{
				damage_report "mgun1" "component/airborne_M/mgun_damaged"
			}
			else not work "mgun2"
			{
				damage_report "mgun2" "component/airborne_M/mgun_damaged"
			}
		}
		{
			if not work "ptur"
			{
				damage_report "ptur" "component/airborne_M/ptur_damaged"
			}
			else not work "ptur1"
			{
				damage_report "ptur1" "component/airborne_M/ptur_damaged"
			}
			else not work "ptur2"
			{
				damage_report "ptur2" "component/airborne_M/ptur_damaged"
			}
			else not work "ptur3"
			{
				damage_report "ptur3" "component/airborne_M/ptur_damaged"
			}
			else not work "ptur4"
			{
				damage_report "ptur4" "component/airborne_M/ptur_damaged"
			}
		}
		{
			if not work "nar"
			{
				damage_report "nar" "component/airborne_M/nar_damaged"
			}
			else not work "nar1"
			{
				damage_report "nar1" "component/airborne_M/nar_damaged"
			}
			else not work "nar2"
			{
				damage_report "nar2" "component/airborne_M/nar_damaged"
			}
			else not work "nar3"
			{
				damage_report "nar3" "component/airborne_M/nar_damaged"
			}
			else not work "nar4"
			{
				damage_report "nar4" "component/airborne_M/nar_damaged"
			}
			else not work "nar5"
			{
				damage_report "nar5" "component/airborne_M/nar_damaged"
			}
			else not work "nar6"
			{
				damage_report "nar6" "component/airborne_M/nar_damaged"
			}
		}
		{
			if not work "flares1"
			{
				damage_report "flares1" "component/airborne_M/flares_damaged"
			}
			else not work "flares2"
			{
				damage_report "flares2" "component/airborne_M/flares_damaged"
			}
		}
		{
			if not work "chaff1"
			{
				damage_report "chaff1" "component/airborne_M/chaff_damaged"
			}
			else not work "chaff2"
			{
				damage_report "chaff2" "component/airborne_M/chaff_damaged"
			}
		}
		{
			if not work "electronics"
			{
				damage_report "electronics" "component/airborne_M/electronics_damaged"
			}
		}
	}
}
{
	"heli_speed_60"
	{
		on "max_speed"
		{
			tags add "cwhs_speed_60"
		}
	}
	{
		on "cwhs_change_speed"
		{
			if tagged "cwhs_accelerate_me"
			{
				if velocity 54
				{
					tags add "cwhs_speed_60"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_accelerate_me"
					}
					{
						components "hover" break
					}
					{
						components "hover" repair
					}
				}
				else velocity 49
				{
					tags add "cwhs_speed_55"
				}
				else velocity 44
				{
					tags add "cwhs_speed_50"
				}
				else velocity 39
				{
					tags add "cwhs_speed_45"
				}
				else velocity 34
				{
					tags add "cwhs_speed_40"
				}
				else velocity 29
				{
					tags add "cwhs_speed_35"
				}
				else velocity 19
				{
					tags add "cwhs_speed_30"
				}
				else velocity 9
				{
					tags add "cwhs_speed_20"
				}
				else
				{
					tags add "cwhs_speed_10"
				}
			}
			else  tagged "cwhs_deccelerate_me"
			{
				if velocity 59
				{
					tags add "cwhs_speed_55"
				}
				else velocity 54
				{
					tags add "cwhs_speed_50"
				}
				else velocity 49
				{
					tags add "cwhs_speed_45"
				}
				else velocity 44
				{
					tags add "cwhs_speed_40"
				}
				else velocity 39
				{
					tags add "cwhs_speed_35"
				}
				else velocity 34
				{
					tags add "cwhs_speed_30"
				}
				else velocity 29
				{
					tags add "cwhs_speed_20"
				}
				else velocity 19
				{
					tags add "cwhs_speed_10"
				}
				else velocity 9
				{
					tags add "cwhs_speed_1"
				}
				{
					tags add "cwhs_hovering"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_deccelerate_me"
					}
				}
			}
		}
	}
}
{
	"heli_speed_55"
	{
		on "max_speed"
		{
			tags add "cwhs_speed_55"
		}
	}
	{
		on "cwhs_change_speed"
		{
			if tagged "cwhs_accelerate_me"
			{
				if velocity 49
				{
					tags add "cwhs_speed_55"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_accelerate_me"
					}
					{
						components "hover" break
					}
					{
						components "hover" repair
					}
				}
				else velocity 44
				{
					tags add "cwhs_speed_50"
				}
				else velocity 39
				{
					tags add "cwhs_speed_45"
				}
				else velocity 34
				{
					tags add "cwhs_speed_40"
				}
				else velocity 29
				{
					tags add "cwhs_speed_35"
				}
				else velocity 19
				{
					tags add "cwhs_speed_30"
				}
				else velocity 9
				{
					tags add "cwhs_speed_20"
				}
				else
				{
					tags add "cwhs_speed_10"
				}
			}
			else  tagged "cwhs_deccelerate_me"
			{
				if velocity 54
				{
					tags add "cwhs_speed_50"
				}
				else velocity 49
				{
					tags add "cwhs_speed_45"
				}
				else velocity 44
				{
					tags add "cwhs_speed_40"
				}
				else velocity 39
				{
					tags add "cwhs_speed_35"
				}
				else velocity 34
				{
					tags add "cwhs_speed_30"
				}
				else velocity 29
				{
					tags add "cwhs_speed_20"
				}
				else velocity 19
				{
					tags add "cwhs_speed_10"
				}
				else velocity 9
				{
					tags add "cwhs_speed_1"
				}
				{
					tags add "cwhs_hovering"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_deccelerate_me"
					}
				}
			}
		}
	}
}
{
	"heli_speed_50"
	{
		on "max_speed"
		{
			tags add "cwhs_speed_50"
		}
	}
	{
		on "cwhs_change_speed"
		{
			if tagged "cwhs_accelerate_me"
			{
				if velocity 44
				{
					tags add "cwhs_speed_50"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_accelerate_me"
					}
					{
						components "hover" break
					}
					{
						components "hover" repair
					}
				}
				else velocity 39
				{
					tags add "cwhs_speed_45"
				}
				else velocity 34
				{
					tags add "cwhs_speed_40"
				}
				else velocity 29
				{
					tags add "cwhs_speed_35"
				}
				else velocity 19
				{
					tags add "cwhs_speed_30"
				}
				else velocity 9
				{
					tags add "cwhs_speed_20"
				}
				else
				{
					tags add "cwhs_speed_10"
				}
			}
			else  tagged "cwhs_deccelerate_me"
			{
				if velocity 49
				{
					tags add "cwhs_speed_45"
				}
				else velocity 44
				{
					tags add "cwhs_speed_40"
				}
				else velocity 39
				{
					tags add "cwhs_speed_35"
				}
				else velocity 34
				{
					tags add "cwhs_speed_30"
				}
				else velocity 29
				{
					tags add "cwhs_speed_20"
				}
				else velocity 19
				{
					tags add "cwhs_speed_10"
				}
				else velocity 9
				{
					tags add "cwhs_speed_1"
				}
				{
					tags add "cwhs_hovering"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_deccelerate_me"
					}
				}
			}
		}
	}
}
{
	"heli_speed_45"
	{
		on "max_speed"
		{
			tags add "cwhs_speed_45"
		}
	}
	{
		on "cwhs_change_speed"
		{
			if tagged "cwhs_accelerate_me"
			{
				if velocity 39
				{
					tags add "cwhs_speed_45"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_accelerate_me"
					}
					{
						components "hover" break
					}
					{
						components "hover" repair
					}
				}
				else velocity 34
				{
					tags add "cwhs_speed_40"
				}
				else velocity 29
				{
					tags add "cwhs_speed_35"
				}
				else velocity 19
				{
					tags add "cwhs_speed_30"
				}
				else velocity 9
				{
					tags add "cwhs_speed_20"
				}
				else
				{
					tags add "cwhs_speed_10"
				}
			}
			else  tagged "cwhs_deccelerate_me"
			{
				if velocity 44
				{
					tags add "cwhs_speed_40"
				}
				else velocity 39
				{
					tags add "cwhs_speed_35"
				}
				else velocity 34
				{
					tags add "cwhs_speed_30"
				}
				else velocity 29
				{
					tags add "cwhs_speed_20"
				}
				else velocity 19
				{
					tags add "cwhs_speed_10"
				}
				else velocity 9
				{
					tags add "cwhs_speed_1"
				}
				{
					tags add "cwhs_hovering"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_deccelerate_me"
					}
				}
			}
		}
	}
}
{
	"heli_speed_40"
	{
		on "max_speed"
		{
			tags add "cwhs_speed_40"
		}
	}
	{
		on "cwhs_change_speed"
		{
			if tagged "cwhs_accelerate_me"
			{
				if velocity 34
				{
					tags add "cwhs_speed_40"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_accelerate_me"
					}
					{
						components "hover" break
					}
					{
						components "hover" repair
					}
				}
				else velocity 29
				{
					tags add "cwhs_speed_35"
				}
				else velocity 19
				{
					tags add "cwhs_speed_30"
				}
				else velocity 9
				{
					tags add "cwhs_speed_20"
				}
				else
				{
					tags add "cwhs_speed_10"
				}
			}
			else  tagged "cwhs_deccelerate_me"
			{
				if velocity 39
				{
					tags add "cwhs_speed_35"
				}
				else velocity 34
				{
					tags add "cwhs_speed_30"
				}
				else velocity 29
				{
					tags add "cwhs_speed_20"
				}
				else velocity 19
				{
					tags add "cwhs_speed_10"
				}
				else velocity 9
				{
					tags add "cwhs_speed_1"
				}
				{
					tags add "cwhs_hovering"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_deccelerate_me"
					}
				}
			}
		}
	}
}
{
	"heli_speed_35"
	{
		on "max_speed"
		{
			tags add "cwhs_speed_35"
		}
	}
	{
		on "cwhs_change_speed"
		{
			if tagged "cwhs_accelerate_me"
			{
				if velocity 29
				{
					tags add "cwhs_speed_35"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_accelerate_me"
					}
					{
						components "hover" break
					}
					{
						components "hover" repair
					}
				}
				else velocity 19
				{
					tags add "cwhs_speed_30"
				}
				else velocity 9
				{
					tags add "cwhs_speed_20"
				}
				else
				{
					tags add "cwhs_speed_10"
				}
			}
			else  tagged "cwhs_deccelerate_me"
			{
				if velocity 34
				{
					tags add "cwhs_speed_30"
				}
				else velocity 29
				{
					tags add "cwhs_speed_20"
				}
				else velocity 19
				{
					tags add "cwhs_speed_10"
				}
				else velocity 9
				{
					tags add "cwhs_speed_1"
				}
				{
					tags add "cwhs_hovering"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_deccelerate_me"
					}
				}
			}
		}
	}
}
{
	"heli_speed_30"
	{
		on "max_speed"
		{
			tags add "cwhs_speed_30"
		}
	}
	{
		on "cwhs_change_speed"
		{
			if tagged "cwhs_accelerate_me"
			{
				if velocity 19
				{
					tags add "cwhs_speed_30"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_accelerate_me"
					}
					{
						components "hover" break
					}
					{
						components "hover" repair
					}
				}
				else velocity 9
				{
					tags add "cwhs_speed_20"
				}
				else
				{
					tags add "cwhs_speed_10"
				}
			}
			else  tagged "cwhs_deccelerate_me"
			{
				if velocity 29
				{
					tags add "cwhs_speed_20"
				}
				else velocity 19
				{
					tags add "cwhs_speed_10"
				}
				else velocity 9
				{
					tags add "cwhs_speed_1"
				}
				{
					tags add "cwhs_hovering"
				}
				{
					delay 0.2
					{
						tags remove "cwhs_deccelerate_me"
					}
				}
			}
		}
	}
}
(include "irn_heli_rotors.inc")
{
	"heli_with_ropes"
	{
		on spawn
		{
			if not "specability"
			{
				bone hide "ropel"
			}
			{
				bone hide "roper"
			}
			{
				ani_wind "down_ropel1" begin
			}
			{
				ani_wind "down_ropel2" begin
			}
			{
				ani_wind "down_ropel3" begin
			}
			{
				ani_wind "down_ropel4" begin
			}
			{
				ani_wind "down_ropel5" begin
			}
			{
				ani_wind "down_roper1" begin
			}
			{
				ani_wind "down_roper2" begin
			}
			{
				ani_wind "down_roper3" begin
			}
			{
				ani_wind "down_roper4" begin
			}
			{
				ani_wind "down_roper5" begin
			}
		}
	}
	{
		on "specability" overload
		{
			if chassis "airborne"
			{
				if not "specability"
				{
					if not velocity 5
					{
						if not altitude 16
						{
							set "specability" 1
						}
						{
							bone show "ropel"
						}
						{
							bone show "roper"
						}
						{
							tags add "ropes_down"
						}
					}
				}
				else
				{
					call "ropes_up"
				}
			}
			else chassis "helicopter"
			{
				if not "specability"
				{
					if not velocity 5
					{
						if not altitude 16
						{
							set "specability" 1
						}
						{
							bone show "ropel"
						}
						{
							bone show "roper"
						}
						{
							tags add "ropes_down"
						}
					}
				}
				else
				{
					call "ropes_up"
				}
			}
			else
		}
	}
	{
		on "specability_on"
		{
			if not velocity 5
			{
				if not altitude 16
				{
					set "specability" 1
				}
				{
					bone show "ropel"
				}
				{
					bone show "roper"
				}
				{
					tags add "ropes_down"
				}
			}
		}
	}
	{
		on "landing"
		{
			call "ropes_up"
		}
	}
	{
		on "engine_stop"
		{
			call "ropes_up"
		}
	}
	{
		on "fall"
		{
			bone show "ropel"
		}
		{
			bone show "roper"
		}
		{
			call "ropes_up"
		}
	}
	(define "remove_alt_tags"
	{
		tags remove "ropes_alt1"
	}
	{
		tags remove "ropes_alt2"
	}
	{
		tags remove "ropes_alt3"
	}
	{
		tags remove "ropes_alt4"
	}
	{
		tags remove "ropes_alt5"
	}
	{
		tags remove "ropes_need_seg1"
	}
	{
		tags remove "ropes_need_seg2"
	}
	{
		tags remove "ropes_need_seg3"
	}
	{
		tags remove "ropes_need_seg4"
	}
	{
		tags remove "ropes_need_seg5"
	}
	)				(define "check_rope_part"
	{
		if tagged "ropes_seg%0"
		{
			if not tagged "ropes_need_seg%0"
			{
				ani_play "down_ropel%0" -0.2
			}
			{
				ani_play "down_roper%0" -0.2
			}
			{
				tags remove "ropes_seg%0"
			}
			{
				ani_stop "rope_driftl%0"
			}
			{
				ani_stop "rope_driftr%0"
			}
		}
		else
		{
			if tagged "ropes_need_seg%0"
			{
				ani_play "rope_driftl%0" 0.2 loop
			}
			{
				ani_play "rope_driftr%0" 0.2 loop
			}
			{
				ani_play "down_ropel%0" 0.2
			}
			{
				ani_play "down_roper%0" 0.2
			}
			{
				tags add "ropes_seg%0"
			}
		}
	}
	)			(define "change_length"			("check_rope_part" args 1)("check_rope_part" args 2)("check_rope_part" args 3)("check_rope_part" args 4)("check_rope_part" args 5)		)
	{
		on "ropes_up"			("remove_alt_tags")
		{
			tags remove "ropes_down"
		}
		{
			set "specability" 0
		}
		("change_length")
	}
	{
		on "check_altitude"
		{
			if tagged "ropes_down"			("remove_alt_tags")
			{
				if altitude 16
				{
					call "ropes_up"
				}
				else velocity 5
				{
					call "ropes_up"
				}
				else altitude 13
				{
					tags add "ropes_need_seg1"
				}
				{
					tags add "ropes_need_seg2"
				}
				{
					tags add "ropes_need_seg3"
				}
				{
					tags add "ropes_need_seg4"
				}
				{
					tags add "ropes_need_seg5"
				}
				{
					tags add "ropes_alt5"
				}
				("change_length")			else altitude 10
				{
					tags add "ropes_need_seg1"
				}
				{
					tags add "ropes_need_seg2"
				}
				{
					tags add "ropes_need_seg3"
				}
				{
					tags add "ropes_need_seg4"
				}
				{
					tags add "ropes_alt4"
				}
				("change_length")			else altitude 7
				{
					tags add "ropes_need_seg1"
				}
				{
					tags add "ropes_need_seg2"
				}
				{
					tags add "ropes_need_seg3"
				}
				{
					tags add "ropes_alt3"
				}
				("change_length")			else altitude 4
				{
					tags add "ropes_need_seg1"
				}
				{
					tags add "ropes_need_seg2"
				}
				{
					tags add "ropes_alt2"
				}
				("change_length")			else altitude 1
				{
					tags add "ropes_need_seg1"
				}
				{
					tags add "ropes_alt1"
				}
				("change_length")
			}
		}
	}
}
{
	"with_vitebsk"
	{
		on spawn
		{
			add_view	"shtora_work"	"vitebsk1"	"vitebsk1"
		}
		{
			add_view	"shtora_work"	"vitebsk2"	"vitebsk2"
		}
		{
			add_view	"shtora_work"	"vitebsk3"	"vitebsk3"
		}
	}
	(define "vitebsk_work"
	{
		if rand 1
		{
			delay 0.5
			{
				spawn "proj_point_usa_ir"  "basis" x
				{
					impulse up 0 10 rnd_dir 20 com
				}
				{
					gravity 0.5
				}
				{
					tags add "proj_vitebsk"
				}
				{
					kill_delay "normal_hide"
				}
				{
					delay 1.5
					{
						delete
					}
				}
			}
			{
				spawn "proj_point_rus_ir"  "basis" x
				{
					impulse up 0 10 rnd_dir 20 com
				}
				{
					gravity 0.5
				}
				{
					kill_delay "normal_hide"
				}
				{
					delay 1.5
					{
						delete
					}
				}
			}
		}
	}
	)
	{
		on fire "soep1"			("vitebsk_work")
		{
			view show "vitebsk1"
		}
		{
			view start "vitebsk1"
		}
		{
			delay 0.3
			{
				view hide "vitebsk1"
			}
		}
	}
	{
		on fire "soep2"			("vitebsk_work")
		{
			view show "vitebsk2"
		}
		{
			view start "vitebsk2"
		}
		{
			delay 0.3
			{
				view hide "vitebsk2"
			}
		}
	}
	{
		on fire "soep3"			("vitebsk_work")
		{
			view show "vitebsk3"
		}
		{
			view start "vitebsk3"
		}
		{
			delay 0.3
			{
				view hide "vitebsk3"
			}
		}
	}
	{
		on break
		{
			if component "ir_active_def_2gen"
			{
				weapon_work "soep1" 0
			}
			{
				weapon_work "soep2" 0
			}
			{
				weapon_work "soep3" 0
			}
		}
	}
	{
		on repair
		{
			if component "ir_active_def_2gen"
			{
				weapon_work "soep1" 1
			}
			{
				weapon_work "soep2" 1
			}
			{
				weapon_work "soep3" 1
			}
		}
	}
}
(include "Helicopter_modern.inc")
(include "shahed285_irn.inc")
(include "bell214a_irn.inc")
(include "ah1j_irn.inc")
(include "lahatut_idf.inc")
{
 "mv22_transport"
 {on spawn
  {add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
  {add_view "exhaust_dark" "engine_steam2" "FXsmoke2"}
  ("link_damage_sound_usa")
  {ani_wind "conversion" end}
  {ani_wind "wheels" end}
  {ani_wind "basis" end}
  {tags add "mv22_cruise"}
 }
 {on "mv22_sync_mode"
  {if not dead
   {
    if tagged "cwhs_landing"
    {call "mv22_vertical"}
    else chassis "wheel"
    {call "mv22_vertical"}
    else tagged "cwhs_deccelerate_me"
    {call "mv22_vertical"}
    else tagged "cwhs_hovering"
    {call "mv22_vertical"}
    else tagged "cwhs_accelerate_me"
    {call "mv22_forward"}
    else tagged "heli_in_flight"
    {call "mv22_forward"}
   }
  }
 }
 {on "check_altitude" {call "mv22_sync_mode"}}
 ; Handle the ramp on the aircraft, never by switching a departing human's actor.
 {on crew out
  {if not dead
   {if chassis "airborne"
    {if not tagged "cwhs_landing" {call "mv22_airdrop_ramp"}}
   }
  }
 }
 ; Airborne exits share the same ramp. Each soldier extends the open interval.
 {on "mv22_airdrop_ramp"
  {if not tagged "mv22_airdrop_ramp_open"
   {ani_play "basis" -2}
   {tags add "mv22_airdrop_ramp_open"}
  }
  {kill_delay "mv22_airdrop_close"}
  {delay 5 "mv22_airdrop_close" {call "mv22_airdrop_close"}}
 }
 {on "mv22_airdrop_close"
  {tags remove "mv22_airdrop_ramp_open"}
  {if not dead
   {if not tagged "cwhs_landing"
    {if chassis "airborne" {ani_play "basis" 0.4}}
   }
  }
 }
 ; The generic toggle sets accelerate/decelerate before calling this event.
 {on "cwhs_change_speed" {call "mv22_sync_mode"}}
 ; Run after the shared takeoff handler has switched chassis and cleared landing.
 {on "takeoff" {delay 0.15 "mv22_takeoff_sync" {call "mv22_sync_mode"}}}
 {on "mv22_vertical"
  {if tagged "mv22_cruise"
   {ani_play "conversion" -1}
   {tags remove "mv22_cruise"}
  }
 }
 {on "mv22_forward"
  {if not tagged "mv22_cruise"
   {ani_play "conversion"}
   {tags add "mv22_cruise"}
  }
 }
 {on "landing"
  {kill_delay "mv22_takeoff_sync"}
  {call "mv22_vertical"}
 }
 {on "landing_load"
  {ani_wind "conversion" begin}
  {tags remove "mv22_cruise"}
 }
 {on "takeoff_load"
  {if tagged "mv22_cruise" {ani_wind "conversion" end}
   else {ani_wind "conversion" begin}
  }
  {delay 0.15 "mv22_takeoff_sync" {call "mv22_sync_mode"}}
 }
}
