{
	"tor_m1_irn"
	("Shilka_sound")

	; Spawn can already have a crew. Check after boarding and on movement too.
	{on spawn {delay 0.4 {call "tor_check"}}}
	{on crew in {delay 0.1 {call "tor_check"}}}
	{on move on {delay 0.1 {call "tor_check"}}}
	{on move off {delay 0.1 {call "tor_check"}}}
	{on "tor_check"
		{if operatable
			{call "tor_deploy"}
			{call "update_radar"}
			{call "update_gun23"}
		}
	}
	{on operatable on {call "tor_deploy"}}
	{on "tor_deploy"
		{if not "radar_up"
			{set "radar_up" 1}
			{set "tor_ready" 0}
			{weapon_work "gun2" 0}
			{ani_play "radar_lift" callback}
			; Finish the 16-frame sequence if the callback was lost.
			{delay 2 "tor_lift_end"
				{if "radar_up"
					{if not "tor_ready"
						{ani_wind "radar_lift" end}
						{call "tor_deployed"}
					}
				}
			}
		}
	}
	{on operatable off
		{kill_delay "tor_lift_end"}
		{kill_delay "tor_enable"}
		{set "tor_ready" 0}
		{weapon_work "gun2" 0}
		{ani_stop "radar_loopM1"}
		{if "radar_up"
			{set "radar_up" 0}
			{ani_play "radar_lift" -1}
		}
	}
	{on animation_end "radar_lift" {call "tor_deployed"}}
	{on "tor_deployed"
		{if "radar_up"
			{if not "tor_ready"
				{set "tor_ready" 1}
				{set "tor_recover" 1}
				{call "update_radar"}
			}
		}
	}
	{on break
		{if component "commander_triplex"
			{set "tor_recover" 1}
			{call "cwsh_radar_off"}
		}
	}
	{on repair
		{if component "gunner_panel" {call "update_power"}
		else component "gun2" {call "update_power"}}
		{delay 0.1 {call "tor_check"}}
	}
	{on "tor_suspend"
		{set "tor_recover" 1}
		{if not tagged "radar_off" {call "cwsh_radar_off"}}
	}
	{on "update_radar"
		{if "tor_ready"
			{if tagged "no_power" {call "tor_suspend"}
			else tagged "stabilizer_damaged" {call "tor_suspend"}
			else not work "commander_triplex" {call "tor_suspend"}
			else "tor_recover"
				{if operatable
					{if not tagged "cwsh_passive"
						{if not tagged "cwsh_tempdisable_radar"
							{set "tor_recover" 0}
							{call "cwsh_radar_on"}
						}
					}
				}
			}
		}
	}
	{on "cwsh_radar_on"
		{if "tor_ready"
			{if work "commander_triplex"
				{if not tagged "no_power"
					{if not tagged "stabilizer_damaged"
						{set "tor_recover" 0}
						{ani_play "radar_loopM1" loop}
						{kill_delay "tor_enable"}
						{delay 0.1 "tor_enable"
							{if not tagged "radar_off"
								{ani_play "visor1" -1}
								{call "update_gun23"}
							}
						}
						{with_linked_entity "vehicle9" {call "start"}}
					}
				}
			}
		}
	}
	{on "cwsh_radar_off"
		{kill_delay "tor_enable"}
		{ani_stop "radar_loopM1"}
		{ani_play "visor1"}
		{weapon_work "gun2" 0}
		{with_linked_entity "vehicle9" {call "stop"}}
	}
	{on "emit_antiradar"}
	; Keep the AAS gun2 interlocks. There is no gun3 on this vehicle.
	; Both AI and player orders still go through the engine target selector.
	{on "update_gun23" overload
		{if not operatable {weapon_work "gun2" 0}
		else not "tor_ready" {weapon_work "gun2" 0}
		else "tor_pause" {weapon_work "gun2" 0}
		else tagged "radar_off" {weapon_work "gun2" 0}
		else tagged "cwsh_passive" {weapon_work "gun2" 0}
		else tagged "cwsh_tempdisable_radar" {weapon_work "gun2" 0}
		else tagged "dont_see_anything" {weapon_work "gun2" 0}
		else tagged "no_power" {weapon_work "gun2" 0}
		else tagged "stabilizer_damaged" {weapon_work "gun2" 0}
		else not work "commander_triplex" {weapon_work "gun2" 0}
		else not work "turret" {weapon_work "gun2" 0}
		else not work "body" {weapon_work "gun2" 0}
		else not work "gun2"
			{weapon_work "gun2" 0}
			{tags add "no_missile_control"}
		else not work "gunner_panel"
			{weapon_work "gun2" 0}
			{tags add "no_missile_control"}
		else "specability" {weapon_work "gun2" 0}
		else tagged "contusion" {weapon_work "gun2" 0}
		else {weapon_work "gun2" 1}}
	}
	{on "single_launch"
		{tags remove "already_fired"}
		{set "tor_pause" 1}
		{weapon_work "gun2" 0}
		{kill_delay "tor_pause_end"}
		{delay 6 "tor_pause_end"
			{set "tor_pause" 0}
			{call "update_gun23"}
		}
	}
	{on ik begin "turret"
		{kill_delay "cover"}
		{if not "feather"
			{ani_play "open_launcherm1"}
			{set "feather" 1}
		}
	}
	{on ik end "turret"
		{delay 5 "cover"
			{if "feather"
				{ani_play "open_launcherm1" -1}
				{set "feather" 0}
			}
		}
	}
	{on fire "gun2"
		{if not "feather"
			{ani_play "open_launcherm1" 10}
			{set "feather" 1}
		}
		{if name "00"
			{bone show "missilem1_000"}
			{ani_play "fire_frontm1" 0.5}
			{delay 0.25 {spawn "tank_canon_fire_small" "tail_000" x}}
			{delay 0.60 {spawn "tank_canon_fire_small" "tail_000" x}}
			{delay 0.75
				{bone hide "missilem1_000"}
				{spawn "9m330_carrier" "shooter_000" x
					{spawn "startsmoke" "medium_tail" x}
				}
			}
			{delay 0.79 {ani_play "fire_restorem1"}}
		}
		{if name "01"
			{bone show "missilem1_001"}
			{ani_play "fire_frontm1" 0.5}
			{delay 0.25 {spawn "tank_canon_fire_small" "tail_001" x}}
			{delay 0.60 {spawn "tank_canon_fire_small" "tail_001" x}}
			{delay 0.75
				{bone hide "missilem1_001"}
				{spawn "9m330_carrier" "shooter_001" x
					{spawn "startsmoke" "medium_tail" x}
				}
			}
			{delay 0.79 {ani_play "fire_restorem1"}}
		}
		{if name "02"
			{bone show "missilem1_002"}
			{ani_play "fire_frontm1" 0.5}
			{delay 0.25 {spawn "tank_canon_fire_small" "tail_002" x}}
			{delay 0.60 {spawn "tank_canon_fire_small" "tail_002" x}}
			{delay 0.75
				{bone hide "missilem1_002"}
				{spawn "9m330_carrier" "shooter_002" x
					{spawn "startsmoke" "medium_tail" x}
				}
			}
			{delay 0.79 {ani_play "fire_restorem1"}}
		}
		{if name "03"
			{bone show "missilem1_003"}
			{ani_play "fire_frontm1" 0.5}
			{delay 0.25 {spawn "tank_canon_fire_small" "tail_003" x}}
			{delay 0.60 {spawn "tank_canon_fire_small" "tail_003" x}}
			{delay 0.75
				{bone hide "missilem1_003"}
				{spawn "9m330_carrier" "shooter_003" x
					{spawn "startsmoke" "medium_tail" x}
				}
			}
			{delay 0.79 {ani_play "fire_restorem1"}}
		}
		{if name "04"
			{bone show "missilem1_004"}
			{ani_play "fire_frontm1" 0.5}
			{delay 0.25 {spawn "tank_canon_fire_small" "tail_004" x}}
			{delay 0.60 {spawn "tank_canon_fire_small" "tail_004" x}}
			{delay 0.75
				{bone hide "missilem1_004"}
				{spawn "9m330_carrier" "shooter_004" x
					{spawn "startsmoke" "medium_tail" x}
				}
			}
			{delay 0.79 {ani_play "fire_restorem1"}}
		}
		{if name "05"
			{bone show "missilem1_005"}
			{ani_play "fire_frontm1" 0.5}
			{delay 0.25 {spawn "tank_canon_fire_small" "tail_005" x}}
			{delay 0.60 {spawn "tank_canon_fire_small" "tail_005" x}}
			{delay 0.75
				{bone hide "missilem1_005"}
				{spawn "9m330_carrier" "shooter_005" x
					{spawn "startsmoke" "medium_tail" x}
				}
			}
			{delay 0.79 {ani_play "fire_restorem1"}}
		}
		{if name "06"
			{bone show "missilem1_006"}
			{ani_play "fire_frontm1" 0.5}
			{delay 0.25 {spawn "tank_canon_fire_small" "tail_006" x}}
			{delay 0.60 {spawn "tank_canon_fire_small" "tail_006" x}}
			{delay 0.75
				{bone hide "missilem1_006"}
				{spawn "9m330_carrier" "shooter_006" x
					{spawn "startsmoke" "medium_tail" x}
				}
			}
			{delay 0.79 {ani_play "fire_restorem1"}}
		}
		{if name "07"
			{bone show "missilem1_007"}
			{ani_play "fire_frontm1" 0.5}
			{delay 0.25 {spawn "tank_canon_fire_small" "tail_007" x}}
			{delay 0.60 {spawn "tank_canon_fire_small" "tail_007" x}}
			{delay 0.75
				{bone hide "missilem1_007"}
				{spawn "9m330_carrier" "shooter_007" x
					{spawn "startsmoke" "medium_tail" x}
				}
			}
			{delay 0.79 {ani_play "fire_restorem1"}}
		}
		{if tagged "already_fired"
			{call "single_launch"}
		else
			{tags add "already_fired"}
			{delay 3 {tags remove "already_fired"}}
		}
	}
	{on "tear_turret" overload}
}
