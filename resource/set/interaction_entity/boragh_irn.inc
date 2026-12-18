{
	"boragh_irn"
	("bmp1_sound")
	("commonzpu_params" gunner(gunner) zpu_mgun(mgun) anim(into_hatch_high) pose(seat_gunner_stand))
	{on spawn
		{add_view "boragh_irn_flash" "boragh_flash" "foresight1"}
		{add_view "zenit_gilz" "boragh_shell" "fxshell"}
	}
	{on fire "mgun" overload
		("cw_check_shooting" weap_id(mgun))
		{view start "boragh_flash"}
		{view start "boragh_shell"}
		{kill_delay "boragh_flash"}
		{delay 0.08 "boragh_flash"
			{view pause "boragh_flash"}
			{view pause "boragh_shell"}
		}
	}
}
