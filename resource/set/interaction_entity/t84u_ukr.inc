;T-84U "Oplot" (2026-12-22): as the BM Oplot
{"t-84u"		("T64_sound")		("2a46_type_gun_nogilz")
	{on fire "mgun1" overload
		{view start "flashbarrel5"}
		("cw_check_shooting" weap_id(mgun1))
	}
	{on fire "mgun" overload
		{view start "flashbarrel4"}
		("cw_check_shooting" weap_id(mgun))
	}
	{on break overload
		{if component "APU"
			{if not tagged "destroyed"
				{damage_report "APU" "component/armored/APU_damaged"}
				{spawn "metal_hit_bul"}
			}
			{tags add "APU_damaged"}
			{call "update_power"}
			{delay 0.1
				{call "update_turret"}
			}
			{if rand 0.15
				{burn fx "smoke_dead_norm" fake}
			}
			else
			{inherited}
		}
		{call "update_lights"}
		{call "update_moveability"}
	}
}
