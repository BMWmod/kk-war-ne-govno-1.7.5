{
 "f4e_aa_irn"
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
   }
  }
  {add_view "flash_gun_big" "flashbarrel1" "foresight1"}
  {add_view "flash_cannon_big" "launch_aim7_00" "launch_aim7_00"}
  {add_view "flash_cannon_big" "launch_aim7_01" "launch_aim7_01"}
  {add_view "flash_cannon_big" "launch_aim9_00" "launch_aim9_00"}
  {add_view "flash_cannon_big" "launch_aim9_01" "launch_aim9_01"}
  {add_view "flash_cannon_big" "launch_aim9_02" "launch_aim9_02"}
  {add_view "flash_cannon_big" "launch_aim9_03" "launch_aim9_03"}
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
 ("air_multibarrel_launcher" weapon(ptur1) shooter(launch_aim7_) missile(r_27er) flashbarrel(launch_aim7_))
 ("air_multibarrel_launcher" weapon(ptur) shooter(launch_aim9_) missile(aim-9l) flashbarrel(launch_aim9_))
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
