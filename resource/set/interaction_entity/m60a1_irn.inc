{
	"m60a1_irn tank"
	{
		on spawn
		{
			add_view "flash_gun_big" "flashbarrel2" "Foresight2"
		}
		{
			add_view "flash_gun_small" "flashbarrel3" "Foresight3"
		}
	}
	("m60_sound")		("m68_type_gun")
	{
		on fire "mgun" overload
		{
			view start "flashbarrel2"
		}
		("cw_check_shooting" weap_id(mgun))
	}
	{
		on fire "mgun1" overload
		{
			view start "flashbarrel3"
		}
		("cw_check_shooting" weap_id(mgun1))
	}
}
{
	"m60a1_irn_v2 tank"
	{
		on spawn
		{
			add_view "flash_gun_big" "flashbarrel2" "Foresight2"
		}
		{
			add_view "flash_gun_small" "flashbarrel3" "Foresight3"
		}
	}
	("m60_sound")		("m68_type_gun")
	{
		on fire "mgun" overload
		{
			view start "flashbarrel2"
		}
		("cw_check_shooting" weap_id(mgun))
	}
	{
		on fire "mgun1" overload
		{
			view start "flashbarrel3"
		}
		("cw_check_shooting" weap_id(mgun1))
	}
}
