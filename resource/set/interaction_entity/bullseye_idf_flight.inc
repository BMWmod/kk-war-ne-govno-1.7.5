;Bullseye climbs and cruises level. At half range the same seeker can
;follow the ground marker or the player's aim, without a second IK lock.
(define "bullseye_cruise" "%missilename_carrier"
	{on spawn
		{able select 0}
		{volumes "select" disable select touch}
		{weapon_work "targeting_sys" 0}
		{volumes "warhead" disable contact blast}
		{delay 0.7
			{volumes "warhead" enable contact}
			{volumes "target" enable contact}
		}	;well clear of its own launcher
		{call "spawn2"}
		{call "bullseye_awake"}
		;Fallback for a missed sweep at the maximum launch distance.
		{delay 7 {call "bullseye_control"}}
	}
	;The chain hangs on a body that stays at the launcher. The engine puts a body that does not move to sleep after about a second, and two sleeping things do not touch each other:
	;neither the range gate nor the fuse would notice a marker or a standing tank. A push of 0.25 m/s every half a second keeps it awake
	{on "bullseye_awake"
		{impulse forward 0.25 com}
		{delay 0.5 {call "bullseye_awake"}}
	}
	("missile_missed" decoyprob(0))
	;Manual retargeting can take the missile far from its marker. Sample
	;the moving link between the much slower checks at stage boundaries.
	{on "bullseye_ground"
		{with_linked_entity "missile"
			{if not altitude 0.45
				{spawn "proj_deleter" "root" {delay 0.1 {delete}}}
			}
		}
		{delay 0.04 {call "bullseye_ground"}}
	}
	{on "spawn_missile"
		{spawn "bullseye_idf_impactor" "missile_point" x {impulse forward 31 com}}
	}
	{on "spawn_missile_ground"
		{spawn "bullseye_idf_impactor" "missile_point" x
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
		{ani_play "bullseye_rise"}
		;Same scale as speed_normal's center_fast. The leading edge sweeps
		;2 * (137.8 * frame - 359.53) units along the launch bearing.
		{ani_play "bullseye_half" (* 0.5625 0.6)}
		{with_linked_entity "missile" {ani_play "on_start"}}
		{delay 1.45
			{with_linked_entity "missile"
				{view stop "proj_jet"}
				{view hide "proj_jet"}
				{tear "piece_missile_booster" bone "starter" {impulse forward 20}}
			}
		}
	}
	{on "bullseye_control"
		{if not tagged "bullseye_control_ready"
			{tags add "bullseye_control_ready"}
			{volumes "rangefinder2" disable overlap}
			{volumes "select" enable select touch}
			{weapon_work "targeting_sys" 1}
			{able select 1}
			{call "bullseye_ground"}
		}
	}
	("speed_normal" coeff(0.6))
	{on "destroyed_by_kaz" overload}
)
{("bullseye_cruise" missilename(bullseye_idf))}
{("bullseye_cruise" missilename(bullseye_idf_01))}
;The warhead goes off once, at the first contact
{"bullseye_idf_contact"
	{on "detonate" overload
		{if not tagged "bullseye_spent"
			{tags add "bullseye_spent"}
			{volumes disable all}
			{spawn "proj_restrictor" "root" x}
			{stuff_detonate}
			{delete}
		}
	}
}
