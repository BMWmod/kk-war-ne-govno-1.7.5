;M270 with two Bullseye pods. Each pointer leaves a ground marker of its own.
;("proj_point_spawn_distributor" reads the tag launch_00 or launch_01 of the launcher to tell the two tubes apart), and this script launches the missile that flies to that marker (bullseye_idf_flight.inc)
{"bullseye_idf"
	("m270_sound")
	{on ik begin "turret" {play_sound "rotate_turret" 1}}
	{on ik end "turret" {stop_sound "rotate_turret"}}
	{on fire "gun" overload
		("low_speed_bullet")
		{ani_play "fire"}
		{spawn "dust_shot_big_2" "basis"}
		{if name "01"
			{tags remove "launch_00"}
			{tags add "launch_01"}
			{delay 4 {tags remove "launch_01"}}
			{spawn "startsmoke_big" "shooter01" x}
			{spawn "startsmoke_big" "tail01" x}
			{spawn "bullseye_idf_01_carrier" "launch01" x}
		else
			{tags remove "launch_01"}
			{tags add "launch_00"}
			{delay 4 {tags remove "launch_00"}}
			{spawn "startsmoke_big" "shooter00" x}
			{spawn "startsmoke_big" "tail00" x}
			{spawn "bullseye_idf_carrier" "launch00" x}
		}
		("cw_check_shooting" weap_id(gun))
	}
}
;The upper point only signals the handoff. It cannot attract the seeker.
;Override proj_point's delete-on-overlap from the first tick. Keep its spawn
;timers (and the 25 s timeout) even if something else crosses the marker.
(define "bullseye_points"
	{"%missilename_point"
		{on spawn
			;Separate actor: the overlap callback does not identify which
			;of the marker's volumes was crossed.
			{spawn "proj_point_%missilename_high" offset 0 0 2400
				{tags add "cwps_ground_attack"}
				{delay 10 {delete}}
			}
		}
		{on overlap begin overload
			{if effector "%missilename_channel"
				{delay 0.3 {delete}}
				{with_effector {call "detonate"}}
			}
		}
	}
	{"%missilename_half"
		{on overlap begin overload
			{if effector "%missilename_channel"
				{delay 0.1 {delete}}
				{with_effector {call "bullseye_control"}}
			}
		}
	}
)
("bullseye_points" missilename(bullseye_idf))
("bullseye_points" missilename(bullseye_idf_01))
