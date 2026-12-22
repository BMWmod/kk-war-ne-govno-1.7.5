{
	"sabalan_irn tank"
	{on spawn
		{add_view "flash_gun_small" "flashbarrel3" "Foresight3"}
	}
	("m60_sound")
	("m68_type_gun")
	{on fire "mgun1" overload
		{view start "flashbarrel3"}
		("cw_check_shooting" weap_id(mgun1))
	}
}
