{"heidar41_irn"
 {on engine on
  {stop_sound "h41_stop"} {play_sound "h41_start"} {play_sound "h41_idle" 1}
 }
 {on engine off
  {stop_sound "h41_start"} {stop_sound "h41_idle"} {stop_sound "h41_roll"} {play_sound "h41_stop"}
 }
 {on spawn
  {link_sound "h41_roll" "vehicle/wheels/Truck_loop_3"}
  {link_sound "h41_idle" "vehicle/engine/Ural4320_work"}
  {link_sound "h41_stop" "vehicle/engine/Ural4320_stop"}
  {link_sound "h41_start" "vehicle/engine/Ural4320_start"}
  {link_sound "h41_traverse" "vehicle/turret/light1"}
  {tags add "irn_paint_pending"}
  {set "h41_ready" 0}
  {weapon_work "gun" 0}
  {delay 0.4
   {if tagged "irn_snow" {tex_mod "heidar41_irn_w"}
    else terrain_fx "snow" {tex_mod "heidar41_irn_w"}
    else tex_mod "winter" "snow" "win" "win1" "win2" "win3" {tex_mod "heidar41_irn_w"}
    else rand 0.33333 {tex_mod "heidar41_irn_s"}
    else rand 0.5 {tex_mod "heidar41_irn_g"}
   }
   {tags remove "irn_snow"} {tags remove "irn_paint_pending"}
  }
  {delay 0.1 "h41_spawn" {call "h41_deploy"}}
 }
 {on move on
  {play_sound "h41_roll" 1}
  {kill_delay "h41_spawn"} {kill_delay "h41_settle"}
  {set "h41_ready" 0} {weapon_work "gun" 0}
  {ani_play "deploy" -1}
 }
 {on move off {stop_sound "h41_roll"} {call "h41_deploy"}}
 {on "h41_deploy"
  {kill_delay "h41_settle"}
  {ani_play "deploy"}
  {delay 2 "h41_settle" {set "h41_ready" 1} {call "h41_check"}}
 }
 {on operatable on {call "h41_check"}}
 {on operatable off {stop_sound "h41_roll"} {stop_sound "h41_idle"} {stop_sound "h41_traverse"} {weapon_work "gun" 0}}
 {on crew in {delay 0.1 {call "h41_check"}}}
 {on repair {delay 0.1 {call "h41_check"}}}
 {on "update_gun" overload {call "h41_check"}}
 {on "weapon_turn_on" overload {call "h41_check"}}
 {on "h41_check"
  {if not "h41_ready" {weapon_work "gun" 0}
   else not operatable {weapon_work "gun" 0}
   else not work "body" {weapon_work "gun" 0}
   else not work "gun" {weapon_work "gun" 0}
   else not work "turret" {weapon_work "gun" 0}
   else tagged "no_power" {weapon_work "gun" 0}
   else tagged "contusion" {weapon_work "gun" 0}
   else {weapon_work "gun" 1}}
 }
 {on ik begin "turret" {play_sound "h41_traverse" 1}}
 {on ik end "turret" {stop_sound "h41_traverse"}}
 {on fire "gun" overload
  ("cw_check_shooting" weap_id(gun))
  {ani_play "fire"}
  {spawn "canon_gaub_fire" "foresight1" x}
  {spawn "dust_shot_big" "basis"}
 }
}
