;Stugna-P (Ukraine, 2026-12-28): tripod launcher stugna_p_ukr fired by remote control from the panel stugna_pdu_ukr.
;The map triggers service/stugna/link<player> (/map/fpv_operators.inc) look every half second whether a manned panel of the same player stands
;within 20 m of the launcher and send "stugna_link_on" or "stugna_link_off": without the link the launcher's gun is switched off and its orders
;are dropped. The tag stg_manned says that a man sits in the place "loader": only then do the triggers service/stugna/load<player> move a
;missile from his pack into the launcher's box (the box is empty otherwise) while the tube is empty (tag stg_empty, from the shot to the effect
;"stugna_fed"), so the launcher reloads only with a man in it. stg_nomis = the man in it has no missiles (cleared on every change of crew).
;A launcher starts linked, so that it still works on a map without these triggers.
;2026-12-29 (user: range 160 m, more accurate): its own probe stugna_probe starts its own carriers stugna_cm/fg_carrier, which turn at 64 deg/s
;(the Barrier's p2c carriers: 38) and neither spin nor wobble (Barrier: rotation 1, rand_move 1); the missiles in the pack stay p2c cm / fg.
{"stugna_p_ukr"
	{on spawn
		{tags add "stg_link"}
		{call "init_gun"}
		{delay 0.5
			{call "stugna_loader"}	; the purchase card puts the loader in at once
		}
	}
	{on "init_gun"
		{add_view "rok_tail" "rok_tail_gun" "fxback"}
	}
	{on fire "gun" overload
		("low_speed_bullet")
		{view start "rok_tail_gun"}
		{spawn "startsmoke" "foresight1" x scale 0.3}
		{spawn "startsmoke" "fxback" x scale 0.6}
		{spawn "stugna_probe" "foresight1" x}
		{delay 0.4
			{view pause "rok_tail_gun"}
		}
		("cw_check_shooting" weap_id(gun))
		{tags add "stg_empty"}
	}
	{on "stugna_fed"
		{tags remove "stg_empty"}
	}
	{on "stugna_link_on"
		{if not tagged "stg_link"
			{tags add "stg_link"}
			{weapon_work "gun" 1}
		}
	}
	{on "stugna_link_off"
		{if tagged "stg_link"
			{tags remove "stg_link"}
			{weapon_work "gun" 0}
			{drop_orders}
			{reset_manual_control}
		}
	}
	{on crew in
		{call "stugna_loader"}
	}
	{on crew out
		{call "stugna_loader"}
	}
	{on "stugna_loader"
		{tags remove "stg_nomis"}
		{delay 0.1
			{if crew_in_place "loader"
				{tags add "stg_manned"}
			else not crew_in_place "loader"
				{tags remove "stg_manned"}
			}
		}
	}
}

;the probe: the shot (ammo p2c cm / fg) hits it in front of the tube, it starts the carrier at the launcher's bone foresight1 (as proj_probe in missile_settings2.inc)
{"stugna_probe"
	{on spawn
		{delay 0.2
			{impulse up -555 com}
			{delay 5.0 {delete}}
		}
	}
	{on bullet_hit overload
		{impulse up 0.01 com}
		{gravity 0.01}
		{volumes "body" disable all}
		{if stuff "p2c cm ammo"
			{with_effector {delay 0.03 {spawn "stugna_cm_carrier" "Foresight1" x}} {with_effector}}
		else stuff "p2c fg ammo"
			{with_effector {delay 0.03 {spawn "stugna_fg_carrier" "Foresight1" x}} {with_effector}}
		}
	}
}
{("CWPS_proj" missilename(stugna_cm) rotation(0) rand_move(0) smoke_vulnerable(1) decoyprob(0.02) range(40) tail(proj_jet_atgm) eng_time(1))}
{("CWPS_proj" missilename(stugna_fg) rotation(0) rand_move(0) smoke_vulnerable(1) decoyprob(0.02) range(40) tail(proj_jet_atgm) eng_time(1))}
