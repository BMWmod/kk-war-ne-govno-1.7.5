{
 "su22m4_irn"
 {
  on spawn
  {add_view "flash_cannon_big" "aa_out_00" "aa_out_00"}
  {add_view "flash_cannon_big" "aa_out_01" "aa_out_01"}
  {add_view "flash_gun_big" "flashbarrel1" "nr30_00"}
  {add_view "flash_gun_big" "flashbarrel1" "nr30_01"}
 }
 {
  on "link_engine_effects" overload
  {add_view "airstream_exhaust" "engine_exhaust" "engine_exhaust"}
  {add_view "turbovent_overburn" "engine_overburn" "engine_exhaust"}
  ("link_damage_sound_rus")
 }
 ("air_multibarrel_launcher" weapon(ptur2) shooter(aa_out_) missile(r60_su25) flashbarrel(aa_out_))
}
