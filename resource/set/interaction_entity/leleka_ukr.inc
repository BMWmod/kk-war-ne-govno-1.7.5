;Leleka-100M2 (Ukraine, 2026-12-28): catapult leleka_catapult_ukr, drone leleka100m2_ukr, ground station leleka_gcs_ukr.
;The map triggers service/leleka/* (/map/fpv_operators.inc, written by Desktop\Blender KK\Leleka-100M2\_build\leleka_triggers.py) keep the drone
;within 400 m of a manned station of its player. Tag leleka_go: it flies to the catapult (no catapult: to the station), leleka_rtb: it also lands there.
;Landing: 60 m from the catapult the drone, still in level flight, turns into leleka100m2_chute (a body under the parachute, 20 km/h; it takes the whole
;pitch of the drone, so never open it in a dive), and on the ground into the item leleka100m2_ammo, which goes back into the catapult's box.
;Handlers of the engine and the sounds: those of the Eleron-3SV (Airborne_modern.inc).
{"leleka_catapult_ukr"
	{on spawn
		{tags add "cannon_proj"}
	}
	{on fire "gun" overload
		{ani_play "fire" callback}
		("cw_check_shooting" weap_id(gun))
	}
	{on animation_end "fire"
		{spawn "leleka100m2_ukr" "spawn_level" x}
	}
}
{"leleka100m2_ukr"
	{on "add_movement_sound" overload
		{link_sound "engine_start" "vehicle/airborne/small_UAV/small_UAV_start"}
		{link_sound "engine_work" "vehicle/airborne/small_UAV/small_UAV_work"}
		{link_sound "engine_stop" "vehicle/airborne/small_UAV/small_UAV_stop"}
	}
	{on "link_flare_fx" overload}
	{on "engine_on"
		{if not "engine_started"
			{set "engine_started" 1}
			{play_sound "engine_start"}
			{ani_play "engine_start" callback}
		}
	}
	{on animation_end "engine_start"
		{ani_play "engine_work" loop}
		{play_sound "engine_work" 1}
		{ani_play "ols_work" 0.3 loop}
	}
	{on "engine_stop"
		{kill_delay "engine_stopped"}
		{if "engine_started"
			{set "engine_started" 0}
			{ani_stop "engine_start"}
			{ani_stop "engine_work"}
			{ani_play "engine_stop"}
			{stop_sound "engine_start"}
			{stop_sound "engine_work"}
			{stop_sound "fly"}
		}
	}
	{on "landing" overload	;the engine's own landing dives into the ground: straight to the parachute
		{call "leleka_chute"}
	}
	{on "leleka_chute"
		{if not tagged "leleka_done"
			{tags add "leleka_done"}
			{stop_sound "engine_start"}
			{stop_sound "engine_work"}
			{stop_sound "fly"}
			{play_sound "engine_stop"}
			{spawn "leleka100m2_chute" "basis" x	;the impulse wakes the body up, without it the thing hangs in the air
				{impulse up 0.1 com}
				{constrain_velocity 20}
			}
			{delete}
		}
	}
	{on engine off
		{call "engine_stop"}
		{play_sound "engine_stop"}
		{if not chassis "airborne"
			{spawn "leleka100m2_ammo" "basis" x {impulse up 0.1 com}}
			{delete}
		}
	}
	{on "specability" overload	;button "return to base": to the catapult and down on the parachute; once more: cancelled
		{if not "specability"
			{set "specability" 1}
			{call "leleka_home"}
			{damage_report "body" "component/return_to_base"}
		else
			{set "specability" 0}
			{tags remove "leleka_rtb"}
			{if not tagged "smalluav_no_connect"
				{tags remove "leleka_go"}
			}
			{damage_report "body" "component/return_to_base_cancel"}
		}
	}
	{on "leleka_home"
		{tags add "leleka_go"}
		{tags add "leleka_rtb"}
		{delay 150	;a deep valley under the flight height: the catapult never comes within reach, down anyway
			{if tagged "leleka_rtb"
				{call "leleka_chute"}
			}
		}
	}
	{on "leleka_lost"	;more than 400 m from the operator: home, the link comes back on the way
		{tags add "leleka_go"}
	}
	{on "leleka_link"
		{if not tagged "leleka_rtb"
			{tags remove "leleka_go"}
		}
	}
	{on "leleka_orphan"	;nobody at any station: home at once, after 15 s it will also land there
		{delay 15
			{if tagged "leleka_orphan"
				{call "leleka_home"}
			}
		}
	}
	{on "leleka_adopt"
		{if not "specability"
			{tags remove "leleka_rtb"}
		}
	}
}
{"leleka100m2_chute"
	{on spawn
		{ani_play "swing" loop}
		{call "leleka_sink"}
		{delay 30
			{call "leleka_ground"}
		}
	}
	{on "leleka_sink"
		{delay 0.1
			{constrain_velocity 20}
			{if not altitude 1
				{call "leleka_ground"}
			else
				{call "leleka_sink"}
			}
		}
	}
	{on ground_hit
		{call "leleka_ground"}
	}
	{on "leleka_ground"
		{if not tagged "leleka_done"
			{tags add "leleka_done"}
			{spawn "leleka100m2_ammo" "basis" x {impulse up 0.1 com}}
			{delete}
		}
	}
}
