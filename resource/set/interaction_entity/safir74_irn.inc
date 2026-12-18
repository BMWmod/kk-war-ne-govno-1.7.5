; doublezpu_params handles the commander and shared updates in the next rule.
{
	"safir74_irn tank"
	{on operatable on  ("update_hatch" wind(false) place(charger))}
	{on operatable off ("update_hatch" wind(false) place(charger))}
	{on crew in        ("update_hatch" wind(false) place(charger))}
	{on crew out       ("update_hatch" wind(false) place(charger))}
}
{
	"safir74_irn tank"
	{
		on spawn
		{
			add_view "flash_gun_big" "flashbarrel2" "Foresight2"
		}
		{
			add_view "flash_gun_small" "flashbarrel3" "Foresight3"
		}
	}
	("doublezpu_params" gunner(charger) zpu_mgun(mgun) anim(into_hatch_common) pose(t72_zpy) hatch_anim(open)
   secgunner(commander) seczpu_mgun(spot) secanim(into_hatch_abrams) secpose(seat_gunner_stand) sechatch_anim(open2))
 ("T62_sound")		("m68_type_gun")
	{
		on fire "mgun" overload
		{
			view start "flashbarrel2"
		}
		{
			ani_play "fire_mgun"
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
