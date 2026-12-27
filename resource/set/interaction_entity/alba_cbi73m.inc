; ALBA CBI-73M. The loaded mesh is managed by fillingVisible on 9k14mrocket.
; A separate visual clone slides forward in cbi_launch until the stock carrier takes over.
{"alba_cbi_launcher"
	("btr60_sound")
	("73mm_2a28_grom")
	{on spawn
		{add_view "rok_tail" "mal_exhaust" "mal_tail"}
	}
	{on fire "gun2" overload
		("low_speed_bullet")
		{ani_play "cbi_launch"}
		{bone show "mal_depart"}
		{bone show "mal_tail"}
		{view start "mal_exhaust"}
		{spawn "startsmoke" "shooter00" x}
		{delay 0.1
			{view pause "mal_exhaust"}
			{bone hide "mal_tail"}
			{bone hide "mal_depart"}
			{spawn "9k14m_carrier" "mal_exit" x}
		}
		("cw_check_shooting" weap_id(gun2))
	}
}
