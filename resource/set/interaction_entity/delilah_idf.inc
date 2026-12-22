;M270 with two Delilah of the IDF (2026-12-22). A shot goes in two parts: the weapon throws an invisible pointer that leaves a marker where it lands
;("proj_point_spawn_distributor" reads the tag launch_00 or launch_01 of the launcher to tell the two tubes apart), and this script launches the missile that flies to that marker (delilah_idf_flight.inc)
{"delilah_idf"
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
			{spawn "delilah_idf_01_carrier" "launch01" x}
		else
			{tags remove "launch_01"}
			{tags add "launch_00"}
			{delay 4 {tags remove "launch_00"}}
			{spawn "startsmoke_big" "shooter00" x}
			{spawn "startsmoke_big" "tail00" x}
			{spawn "delilah_idf_carrier" "launch00" x}
		}
		("cw_check_shooting" weap_id(gun))
	}
}
;The two points of a shot. Where the pointer lands the mod puts the marker, a point on the ground; it puts the point of the cruise 30 m above itself.
;The missile flies to the high point. When its range gate touches that point, 45 m before it, the missile gets "top_attack" and dives to the point on the ground (delilah_idf_flight.inc).
;The mod's own rule deletes a marker 0.1 s after anything touches it, and these have to live on: the tag of that rule goes at 0.3 s (at 0.2 s it has done its other work, the long life)
(define "delilah_points"
	{"%missilename_point"
		{on spawn
			{spawn "proj_point_%missilename_high" offset 0 0 600
				{tags add "cwps_ground_attack"}
				(mod "mp" {player 1})
				(mod not "mp" {player 7})
				{delay 25 {delete}}
			}
			{delay 0.3 {tags remove "cwps_ground_attack"}}
		}
		{on overlap begin {if effector "%missilename_carrier" {delay 5 {delete}}}}
	}
	{"%missilename_high"
		{on spawn {delay 0.3 {tags remove "cwps_ground_attack"}}}
		{on overlap begin
			{if effector "%missilename_carrier"
				{with_effector {call "top_attack"}}
				{delay 0.5 {delete}}
			}
		}
	}
)
("delilah_points" missilename(delilah_idf))
("delilah_points" missilename(delilah_idf_01))
