{
 "su24mk_irn"
 {
  on spawn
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
