(define "f14a_launch"{
	on fire "%weapon"			("low_speed_bullet")			(define "f14a_barrel"				name "%0"
	{
		spawn "startsmoke" "%shooter%0" x
	}
	{
		delay 0.1
		{
			spawn "%missile_carrier" "%rail%0" x
		}
	}
	{
		view start "%flashbarrel%0"
	}
	{
		delay 0.4
		{
			view pause "%flashbarrel%0"
		}
	}
	)
	{
		if ("f14a_barrel" args 00) else ("f14a_barrel" args 01) else ("f14a_barrel" args 02) else ("f14a_barrel" args 03)
 }
	("cw_check_shooting" weap_id(%weapon))
}
)
{
 "f14a_irn"
 {on "fonar_open" overload
  {if chassis "airborne" {ani_wind "open" begin}
   else {inherited}}
 }
 {
  on spawn
  {
   if chassis "airborne"
   {
    if not linked
    {
     ani_wind "wheels" end
    }
    {
     ani_wind "basis" end
    }
    {
     delay 0.01 {ani_wind "open" begin}
    }
   }
  }
  {add_view "flash_gun_big" "flashbarrel1" "foresight1"}
  {add_view "flash_cannon_big" "launch_fakour_00" "launch_fakour_00"}
  {add_view "flash_cannon_big" "launch_fakour_01" "launch_fakour_01"}
  {add_view "flash_cannon_big" "launch_aim9_00" "launch_aim9_00"}
  {add_view "flash_cannon_big" "launch_aim9_01" "launch_aim9_01"}
  {add_view "flash_cannon_big" "launch_fakour_02" "launch_fakour_02"}
  {add_view "flash_cannon_big" "launch_fakour_03" "launch_fakour_03"}
  ("link_damage_sound_usa")
 }
 {
  on "u_w_electronics_damaged"
  {weapon_work "ptur" 0}
  {weapon_work "ptur1" 0}
 }
 {
  on "u_w_radarX_damaged"
  {weapon_work "ptur1" 0}
 }
 {
  on "u_w_hydrosystem_damaged"
  {weapon_work "gun" 0}
 }
 ("f14a_launch" rail(track_long_) weapon(ptur1) shooter(launch_fakour_) missile(fakour90_irn) flashbarrel(launch_fakour_))
 ("f14a_launch" rail(track_short_) weapon(ptur) shooter(launch_aim9_) missile(aim-9l) flashbarrel(launch_aim9_))
 {
  on "link_engine_effects" overload
  {
   add_view "airstream_exhaust" "engine1_exhaust" "engine1_exhaust"
  }
  {
   add_view "airstream_exhaust" "engine2_exhaust" "engine2_exhaust"
  }
  {
   add_view "turbovent_overburn" "engine1_overburn" "engine1_exhaust"
  }
  {
   add_view "turbovent_overburn" "engine2_overburn" "engine2_exhaust"
  }
 }
}
