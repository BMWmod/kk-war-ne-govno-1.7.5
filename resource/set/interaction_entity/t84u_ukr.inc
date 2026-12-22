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
		;a spent section of the side armour takes its whole skirt block with it (the block comes off by the same rule as after a blast)
		{if component "d_a18"
			{components "shieldl2" break}
		else component "d_a19"
			{components "shieldl3" break}
		else component "d_a20"
			{components "shieldl4" break}
		else component "d_a21"
			{components "shieldl4" break}
		else component "d_a22"
			{components "shieldr2" break}
		else component "d_a23"
			{components "shieldr3" break}
		else component "d_a24"
			{components "shieldr4" break}
		else component "d_a25"
			{components "shieldr4" break}
		}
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
