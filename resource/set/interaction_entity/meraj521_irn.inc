{"meraj521_tube"
 {on "onThrow"
  {bone hide "body"}
  {volumes disable all}
  {delay 0.25
   {spawn "meraj521_irn_air" "root" dir_velocity no_normal}
   {delete}
  }
 }
}
{"meraj521_irn_air"
 {on "add_movement_sound" overload
  {link_sound "engine_start" "vehicle/airborne/small_uav/small_UAV_start"}
  {link_sound "engine_work" "vehicle/airborne/small_uav/small_UAV_work"}
  {link_sound "engine_stop" "vehicle/airborne/small_uav/small_UAV_stop"}
 }
 {on "link_flare_fx" overload}
 {on "engine_on"
  {if not "engine_started" {set "engine_started" 1} {play_sound "engine_start"} {ani_play "engine_start" callback}}
 }
 {on animation_end "engine_start" {ani_play "engine_work" loop} {play_sound "engine_work" 1}}
 {on spawn {ani_play "on_start"}}
 {on fire "mark" overload
   {volumes disable all}
   {stop_sound "engine_work"}
   {bone hide "basis"}
   {delete}
 }
}
