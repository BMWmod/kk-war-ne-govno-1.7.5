{
 "su24mk_irn"
 ("air_multibarrel_launcher" weapon(ptur2) shooter(aa_out_) missile(r60_su25) flashbarrel(aa_out_))
 {
  on spawn
  {add_view "flash_cannon_big" "aa_out_00" "aa_out_00"}
  {add_view "flash_cannon_big" "aa_out_01" "aa_out_01"}
  {
   add_view "flash_gun_big" "flashbarrel1" "foresight1"
  }
 }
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
  ("link_damage_sound_rus")
 }
}
