;Stugna-P (Ukraine, 2026-12-28): tripod launcher stugna_p_ukr fired by remote control from the panel stugna_pdu_ukr.
;The map triggers service/stugna/link<player> (/map/fpv_operators.inc) look every half second whether a manned panel of the same player stands
;within 20 m of the launcher and send "stugna_link_on" or "stugna_link_off": without the link the launcher's gun is switched off and its orders
;are dropped. The tag stg_manned says that a man sits in the place "loader": only then do the triggers service/stugna/load<player> move a
;missile from his pack into the launcher's box (the box is empty otherwise) while the tube is empty (tag stg_empty, from the shot to the effect
;"stugna_fed"), so the launcher reloads only with a man in it. stg_nomis = the man in it has no missiles (cleared on every change of crew).
;A launcher starts linked, so that it still works on a map without these triggers.
{"stugna_p_ukr"
	{on spawn
		{tags add "stg_link"}
		{call "init_gun"}
	}
	{on "init_gun"
		{add_view "rok_tail" "rok_tail_gun" "fxback"}
	}
	{on fire "gun" overload
		("low_speed_bullet")
		{view start "rok_tail_gun"}
		{spawn "startsmoke" "foresight1" x scale 0.3}
		{spawn "startsmoke" "fxback" x scale 0.6}
		{spawn "proj_probe" "foresight1" x
			{tags add "foresight1"}
		}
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
