{"dideban_irn_case"
 {on "onthrow"
  {bone hide "body"}
  {volumes disable all}
  {delay 0.25
   {spawn "dideban_irn_air" "root" dir_velocity no_normal}
   {delete}
  }
 }
}
{"dideban_irn_air"
 {on "add_movement_sound" overload
  {link_sound "engine_start" "vehicle/airborne/small_uav/small_UAV_start"}
  {link_sound "engine_work" "vehicle/airborne/small_uav/small_UAV_work"}
  {link_sound "engine_stop" "vehicle/airborne/small_uav/small_UAV_stop"}
 }
 {on "link_flare_fx" overload}
 {on spawn
  {ani_play "on_start"}
  {if terrain_fx "snow" {tex_mod "dideban_irn_w"}
   else tex_mod "winter" "snow" "win" "win1" "win2" "win3" {tex_mod "dideban_irn_w"}
   else rand 0.75
    {if terrain_fx "sand" {tex_mod "dideban_irn_s"}
     else tex_mod "sand" "desert" {tex_mod "dideban_irn_s"}
     else {tex_mod "dideban_irn_g"}
    }
  }
 }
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
 {on "landing"
  {call "engine_stop"}
  {drop_orders}
  {reset_manual_control}
  {able select 0}
  {able repaired 0}
  {delay 15 {if chassis "airborne" {call "fall"}}}
 }
 {on engine off
  {call "engine_stop"}
  {play_sound "engine_stop"}
  {if not chassis "airborne"
   {if not dead
    {spawn "dideban_irn_case" "basis" x}
    {delete}
   }
  }
 }
 {on "engine_stop"
  {kill_delay "engine_stopped"}
  {if "engine_started"
   {set "engine_started" 0}
   {ani_stop "engine_start"}
   {ani_stop "engine_work"}
   {ani_play "engine_stop"}
   {stop_sound "engine_start"}
   {stop_sound "engine_work"}
   {stop_sound "fly"}
  }
 }
}
