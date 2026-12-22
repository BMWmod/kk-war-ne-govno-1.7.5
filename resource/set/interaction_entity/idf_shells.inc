;Israeli 155 mm shells of the Ro'em and the Paladin (2026-12-22). The shells open in grenade.inc ("cw_rocket_cl_detector": bullet155_IDF_m454, bullet155_IDF_m999); this is what comes out of them.
;Both leave with the speed of the shell along its path and are slowed down by height, not by time: so they come down where the shell itself would have, on a steep path and on a flat one.
{"m454_idf_warhead"	;Super-HE: comes down on a drogue parachute, bursts about 3 m over the ground
	{on spawn
		{volumes "body" disable contact blast}
		{bone hide "chute0"}
		{bone hide "chute"}
		{gravity 2}
		{delay 0.08
			{bone show "chute0"}
			{call "loop_detect"}
		}
		{delay 0.32
			{bone hide "chute0"}
			{bone show "chute"}
			{volumes "body" enable contact}
		}
		{delay 15
			{stuff_detonate}
		}
	}
	{on "loop_detect"
		{delay 0.04
			{call "loop_detect"}
		}
		{if altitude 19
			{constrain_velocity 200}
		else altitude 16
			{constrain_velocity 140}
		else altitude 13
			{constrain_velocity 100}
		else altitude 10.5
			{constrain_velocity 72}
		else altitude 8.5
			{constrain_velocity 54}
		else altitude 6.5
			{constrain_velocity 40}
		else altitude 3.2
			{constrain_velocity 28}
		else
			{stuff_detonate}
		}
	}
	{on ground_hit
		{stuff_detonate}
	}
	{on contact
		{if effector "m454_idf_warhead"
		else effector "cluster_shell"
		else
			{stuff_detonate}
		}
	}
}
{"m99_idf_element"	;nine of them in an M999: each falls on its ribbon and bursts 1.5 .. 2 m over the ground
	{on spawn
		{volumes "body" disable contact blast}
		{gravity 2}
		{delay 0.08
			{call "loop_detect"}
		}
		{delay 0.2
			{volumes "body" enable contact}
		}
		{delay 12
			{stuff_detonate}
		}
	}
	{on "loop_detect"
		{delay 0.04
			{call "loop_detect"}
		}
		{if altitude 15
			{constrain_velocity 190}
		else altitude 10
			{constrain_velocity 140}
		else altitude 5
			{constrain_velocity 100}
		else altitude 2.2
			{constrain_velocity 72}
		else
			{spawn "splitters_ground_m99" no_normal}
			{stuff_detonate}
		}
	}
	{on ground_hit
		{stuff_detonate}
	}
	{on contact
		{if effector "m99_idf_element"
		else effector "cluster_shell"
		else
			{stuff_detonate}
		}
	}
}
