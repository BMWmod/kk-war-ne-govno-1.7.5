{
 "chieftain5p_irn tank"
 ("challenger_2_sound")
 {on spawn
  {add_view "flash_gun_small" "flashbarrel3" "Foresight2"}
  {add_view "flash_gun_small" "flashbarrel4" "Foresight3"}
 }
 {on fire "mgun" overload
  {view start "flashbarrel3"}
  {ani_play "fire_mgun"}
  ("cw_check_shooting" weap_id(mgun))
 }
 {on fire "mgun1" overload
  {view start "flashbarrel4"}
  ("cw_check_shooting" weap_id(mgun1))
 }

{
	on "init_burnout"
	{
		if rand 0.3
		{
			add_view "fire_ammo_burnout_barr1" "ammo_burnout1" "Foresight1"
		}
		{
			add_view "fire_ammo_burnout_barr2" "ammo_burnout2" "Foresight1"
		}
		{
			add_view "fire_ammo_burnout_barr3" "ammo_burnout3" "Foresight1"
		}
		{
			add_view "fire_ammo_burnout_barr4" "ammo_burnout4" "Foresight1"
		}
	}
}
{
	on "init_gun"
	{
		add_view 	"smoke_ejector_fast" 	"zenite_smoke" 		"foresight1"
	}
}
{
     on fire "gun"
     {delay 0.2 "shell_off"
      {view start "zenite_smoke"}
      {delay 0.8 {view pause "zenite_smoke"}}
     }
     {if not tagged "no_power"
      {spawn "proj_probe" "Foresight1" x}
      else
      {spawn "proj_probe" "Foresight1" x {tags add "no_power"}}
     }
    }
}
