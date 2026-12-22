;IAI Barak MX (2026-12-21): launcher of eight BARAK MR interceptors with a vertical start and its radar ELM-2084 MMR, both on the MAN KAT1 8x8 truck.
;The motor flame hangs on the bone tailv, which is hidden in the model ({visibility 0}): its sprites burn all the time, so the bone is shown only for the launch.
;The tube that fires loses its lid (the engine hides missileNN), our own missile missile_vis climbs out of it by the clip launchNN and after half a second
;the guidance carrier takes over at the same height and speed (launch_point); the carrier tips the missile over by its clip barak_vls (missile_settings2.inc).
(define "barakmx_tube"
	name "%0"
	{ani_play "launch%0"}
	{bone show "missile_vis"}
	{bone show "tailv"}
	{view start "tailv"}
	{spawn "startsmoke_vert" "shooter%0" x}
	{spawn "startsmoke" "tail%0" x}
)
{"barakmx_launcher"
	("man_kat_sound")
	{on spawn
		{add_view "proj_jet_sam" "tailv" "tailv"}
	}
	{on fire "gun2"
		{ani_play "fire"}
		{spawn "dust_shot_big_2" "basis"}
		{if
			("barakmx_tube" args 00)
			else ("barakmx_tube" args 01)
			else ("barakmx_tube" args 02)
			else ("barakmx_tube" args 03)
			else ("barakmx_tube" args 04)
			else ("barakmx_tube" args 05)
			else ("barakmx_tube" args 06)
			else ("barakmx_tube" args 07)
		}
		{delay 0.5
			{bone hide "tailv"}
			{bone hide "missile_vis"}
			{view pause "tailv"}
			{spawn "barak_mrad_carrier" "launch_point" x}
		}
		("cw_check_shooting" weap_id(gun2))
	}
}

;Radar: as the Arabel of the SAMP/T, on while the commander sits at his console (the machine stands and the aerial is up), off on the move.
;The turntable turns by the clip "radar"; before the aerial folds the same clip runs back to the start, so that the aerial lies down along the truck.
{"barakmx_radar"
	("man_kat_sound")
	{on spawn
		{delay 5 {call "update_antiradar"}}
	}
	{on "update_radar"
		{if tagged "radar_off"
			{weapon_work "radar" 0}
		else not work "commander_triplex"
			{weapon_work "radar" 0}
		else not work "body"
			{weapon_work "radar" 0}
		else not work "turret"
			{weapon_work "radar" 0}
		else tagged "no_power"
			{weapon_work "radar" 0}
		else
			{weapon_work "radar" 1}
		}
	}
	{on crew out
		{if crew_in_place "driver"
			{tags add "arabel_moves"}
			{call "update_antiradar"}
		}
		{if not crew_in_place "commander"
			{call "update_antiradar"}
		}
	}
	{on crew in
		{if crew_in_place "commander"
			{delay 5 {call "update_antiradar"}}
		}
	}
	{on break
		{if component "commander_triplex" {call "update_antiradar"}}
	}
	{on repair
		{if component "commander_triplex" {call "update_antiradar"}}
	}
	{on "update_antiradar" overload
		{if not crew_in_place "commander"
			{call "cwsh_radar_off"}
		else tagged "no_power"
			{call "cwsh_radar_off"}
		else tagged "cwsh_passive"
			{call "cwsh_radar_off"}
		else not work "commander_triplex"
			{call "cwsh_radar_off"}
		else tagged "arabel_moves"
			{call "cwsh_radar_on"}
		else not tagged "radar_off"
			{call "cwsh_radar_on"}
		else
			{call "cwsh_radar_off"}
		}
	}
	{on "specability" overload}
	{on "cwsh_radar_on"
		{tags remove "arabel_moves"}
		{if work "commander_triplex"
			{if crew_in_place "commander"
				{if not tagged "barakmx_turns"
					{tags add "barakmx_turns"}
					{ani_play "radar" loop}
					{ani_play "visor1" -1}
				}
			}
			{with_linked_entity "vehicle9" {call "start"}}
		}
	}
	{on "cwsh_radar_off"
		{if tagged "barakmx_turns"
			{tags remove "barakmx_turns"}
			{ani_play "radar" -4 resume}
			{ani_play "visor1"}
		}
		{with_linked_entity "vehicle9" {call "stop"}}
	}
}
