{
 "bell214a_irn"
 {on spawn
  {add_view "exhaust_dark" "engine_steam1" "fxsmoke1"}
  {add_view "exhaust_dark" "engine_steam2" "fxsmoke2"}
  ("link_damage_sound_usa")
 }
 {on "tear_propeller_up1" {bone cut "propeller_work"}}
 {on "link_flare_fx" overload}
 {on "add_movement_sound" overload
  {link_sound "fly" "vehicle/helicopter/UH-1engine"}
  {link_sound "engine_start" "vehicle/helicopter/UH-1en_start"}
  {link_sound "engine_work" "vehicle/helicopter/en_work"}
  {link_sound "engine_stop" "vehicle/helicopter/UH-1en_stop"}
 }
}
