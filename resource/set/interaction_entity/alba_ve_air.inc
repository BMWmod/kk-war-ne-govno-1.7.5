{
 "alba_ve_flanker"
 {on "fonar_open" overload
  {if chassis "airborne" {ani_wind "open1" begin}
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
     ani_wind "open1" begin
    }
    {
     delay 0.01 {ani_wind "open1" begin}
    }
   }
  }
  {add_view "flash_gun_big" "flashbarrel1" "foresight1"}
  {add_view "flash_cannon_big" "shooter_x59_00" "shooter_x59_00"}
  {add_view "flash_cannon_big" "shooter_x59_01" "shooter_x59_01"}
  {add_view "flash_cannon_big" "shooter_x31_00" "shooter_x31_00"}
  {add_view "flash_cannon_big" "shooter_x31_01" "shooter_x31_01"}
  {add_view "flash_cannon_big" "shooter_x31_02" "shooter_x31_02"}
  {add_view "flash_cannon_big" "shooter_x31_03" "shooter_x31_03"}
  {add_view "flash_cannon_big" "shooter_r73rvvsd_00" "shooter_r73rvvsd_00"}
  {add_view "flash_cannon_big" "shooter_r73rvvsd_01" "shooter_r73rvvsd_01"}
  {add_view "flash_cannon_big" "shooter_r73rvvsd_02" "shooter_r73rvvsd_02"}
  {add_view "flash_cannon_big" "shooter_r73rvvsd_03" "shooter_r73rvvsd_03"}
  ("link_damage_sound_rus")
 }
 {
  on "u_w_electronics_damaged"
  {weapon_work "ptur" 0}
  {weapon_work "ptur1" 0}
  {weapon_work "ptur6" 0}
 }
 {
  on "u_w_radarX_damaged"
  {weapon_work "ptur1" 0}
  {weapon_work "ptur6" 0}
 }
 {
  on "u_w_hydrosystem_damaged"
  {weapon_work "gun" 0}
 }
 ("air_multibarrel_launcher" weapon(ptur6) shooter(shooter_x59_) missile(x59x) flashbarrel(shooter_x59_))
 ("air_multibarrel_launcher" weapon(ptur1) shooter(shooter_x31_) missile(x31p) flashbarrel(shooter_x31_))
 ("air_multibarrel_launcher" weapon(ptur) shooter(shooter_r73rvvsd_) missile(r-73) flashbarrel(shooter_r73rvvsd_))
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

{
    "alba_ve_mohajer"
    {on "link_flare_fx" overload}
    {on "link_engine_effects" overload}
    {on "eject_all" overload}
    {on "add_movement_sound" overload
        {link_sound "engine_start" "vehicle/airborne/small_uav/small_UAV_start"}
        {link_sound "engine_work" "vehicle/airborne/small_uav/small_UAV_work"}
        {link_sound "engine_stop" "vehicle/airborne/small_uav/small_UAV_stop"}
    }
    {on "air_attack" overload
        {tags add "air_attacking"}
        {delay 5 {tags remove "air_attacking"}}
    }
    {on "u_w_electronics_damaged"
        {ani_stop "ols_work"}
        {weapon_work "gun" 0}
        {weapon_work "bomber" 0}
        {call "fall"}
    }
    {on "update_weaponry" overload
        {inherited}
        {if not work "ptur" {weapon_work "bomber" 0}}
        {if not work "OLS1"
            {ani_stop "ols_work"}
            {weapon_work "gun" 0}
            {weapon_work "bomber" 0}
        }
        {if not work "OLS"
            {ani_stop "ols_work"}
            {weapon_work "gun" 0}
            {weapon_work "bomber" 0}
        }
    }
}

{
 "alba_ve_falcon"
 {on spawn
  {add_view "flash_cannon_big" "alba65_shooter_00" "alba65_shooter_00"}
  {add_view "flash_cannon_big" "alba65_shooter_01" "alba65_shooter_01"}
 }
 ("air_multibarrel_launcher" weapon(ptur6) shooter(alba65_shooter_) missile(agm-65d) flashbarrel(alba65_shooter_))
}
