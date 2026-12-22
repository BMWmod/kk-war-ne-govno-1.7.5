{"shahed238_prr_irn_air"
 {on spawn
  {weapon_work "mark" 0}
 }
 
 {on "takeoff" {weapon_work "mark" 1}}
 {on "specability" overload}
 {on "add_movement_sound" overload
  {link_sound "engine_start" "vehicle/airborne/jet_engine_start"}
  {link_sound "engine_work" "vehicle/airborne/jet_engine_work"}
  {link_sound "engine_stop" "vehicle/airborne/jet_engine_stop"}
 }
 {on "link_flare_fx" overload}
 {on "engine_on"
  {if not "engine_started"
   {set "engine_started" 1}
   {play_sound "engine_start"}
   {ani_play "engine_start" callback}
  }
 }
 {on animation_end "engine_start"
  {ani_play "engine_work" loop}
  {play_sound "engine_work" 1}
 }
 ("loitering_munition" missilename(shahed238_prr_irn))
 {on "detonate" overload {inherited} {stuff_detonate}}
 {on "underground_detonate" overload {inherited} {stuff_detonate}}
}
