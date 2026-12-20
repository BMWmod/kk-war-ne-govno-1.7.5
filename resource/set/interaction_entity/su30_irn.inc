{
 "su30_irn"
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
  {add_view "flash_cannon_big" "shooter_x31_00" "shooter_x31_00"}
  {add_view "flash_cannon_big" "shooter_x31_01" "shooter_x31_01"}
  {add_view "flash_cannon_big" "shooter_x31_02" "shooter_x31_02"}
  {add_view "flash_cannon_big" "shooter_x31_03" "shooter_x31_03"}
  {add_view "flash_cannon_big" "shooter_x31_04" "shooter_x31_04"}
  {add_view "flash_cannon_big" "shooter_x31_05" "shooter_x31_05"}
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
 }
 {
  on "u_w_radarX_damaged"
  {weapon_work "ptur1" 0}
 }
 {
  on "u_w_hydrosystem_damaged"
  {weapon_work "gun" 0}
 }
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
