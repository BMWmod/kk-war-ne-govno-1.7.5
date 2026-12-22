;Delilah: the flight. The carrier is the mod's chain of 40 links (551 m), after qader_irn_flight.inc.
; 1. climb: no guidance, the clip delilah_rise takes the missile out of the tube at 45 degrees and over into level flight; the booster drops off at the end of it;
; 2. cruise: "targeting_sys_anti_jamming" (satellite) leads to the high point, 30 m above the marker (delilah_idf.inc);
; 3. dive: the range gate touches the high point ("top_attack"), the seeker "targeting_sys" takes over: a vehicle near the point if it sees one, else the point itself
(define "delilah_cruise" "%missilename_carrier"
	{on spawn
		{weapon_work "targeting_sys" 0}
		{weapon_work "targeting_sys_anti_jamming" 0}
		{volumes "warhead" disable contact blast}
		{delay 0.7 {volumes "warhead" enable contact} {volumes "target" enable contact}}	;well clear of its own launcher
		{call "spawn2"}
		{call "delilah_awake"}
	}
	;The chain hangs on a body that stays at the launcher. The engine puts a body that does not move to sleep after about a second, and two sleeping things do not touch each other:
	;neither the range gate nor the fuse would notice a marker or a standing tank. A push of 0.25 m/s every half a second keeps it awake
	{on "delilah_awake"
		{impulse forward 0.25 com}
		{delay 0.5 {call "delilah_awake"}}
	}
	("missile_missed" decoyprob(0))
	{on "spawn_missile"
		{spawn "delilah_idf_impactor" "missile_point" x {impulse forward 45 com}}
	}
	{on "spawn_missile_ground"
		{spawn "delilah_idf_impactor" "missile_point" x
			{bone hide "root"}
			{delay 0.01
				{impulse up 0.1 com}
				{call "detonate"}
			}
		}
	}
	{on "link_effects"
		{delay 0
			{with_linked_entity "missile"
				{add_view "proj_jet_sam" "proj_jet" "tail_start"}
				{view start "proj_jet"}
			}
		}
	}
	{on "manage_effects" overload
		{call "launch_procedures"}
	}
	{on "launch_procedures"
		{ani_play "delilah_rise"}
		{with_linked_entity "missile" {ani_play "on_start"}}
		{delay 1.45
			{with_linked_entity "missile"
				{view stop "proj_jet"}
				{view hide "proj_jet"}
				{tear "piece_missile_booster" bone "starter" {impulse forward 20}}
			}
		}
		{delay 1.75 {weapon_work "targeting_sys_anti_jamming" 1}}
	}
	{on "top_attack"
		{weapon_work "targeting_sys_anti_jamming" 0}
		{weapon_work "targeting_sys" 1}
	}
	("speed_normal" coeff(0.6))
	{on "destroyed_by_kaz" overload}
)
{("delilah_cruise" missilename(delilah_idf))}
{("delilah_cruise" missilename(delilah_idf_01))}
;The warhead goes off once, at the first contact
{"delilah_idf_contact"
	{on "detonate" overload
		{if not tagged "delilah_spent"
			{tags add "delilah_spent"}
			{volumes disable all}
			{spawn "proj_restrictor" "root" x}
			{stuff_detonate}
			{delete}
		}
	}
}
