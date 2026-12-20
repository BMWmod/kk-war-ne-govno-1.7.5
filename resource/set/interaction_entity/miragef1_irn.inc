{
 "miragef1_irn"
 ("air_multibarrel_launcher" weapon(ptur) shooter(aa_out_) missile(magic2) flashbarrel(aa_out_))
 {
  on spawn
  {add_view "flash_cannon_big" "aa_out_00" "aa_out_00"}
  {add_view "flash_cannon_big" "aa_out_01" "aa_out_01"}
  {add_view "flash_gun_big" "flashbarrel1" "defa_00"}
  {add_view "flash_gun_big" "flashbarrel1" "defa_01"}
  {add_view "flash_cannon_big" "kh_out_00" "kh_out_00"}
  {add_view "flash_cannon_big" "kh_out_01" "kh_out_01"}
 }
 {on "link_engine_effects" overload
  {add_view "airstream_exhaust" "engine_exhaust" "engine1_exhaust"}
  {add_view "turbovent_overburn" "engine_overburn" "engine1_exhaust"}
  ("link_damage_sound_usa")
 }
 {
  on "u_w_electronics_damaged"
  {weapon_work "ptur1" 0}
  {weapon_work "ptur" 0}
 }
 {
  on "u_w_hydrosystem_damaged"
  {weapon_work "gun" 0}
 }
 ("air_multibarrel_launcher" weapon(ptur1) shooter(kh_out_) missile(kh29l_irn) flashbarrel(kh_out_))
}
