{
 "boragh120_irn"
 ("bmp1_sound")
 ("commonzpu_params" gunner(commander) zpu_mgun(mgun) anim(into_hatch_high) pose(seat_gunner_stand))
 {on spawn
  {add_view "boragh_irn_flash" "boragh_flash" "foresight2"}
  {add_view "zenit_gilz" "boragh_shell" "fxshell"}
  {set "amv_settling" 0}
  {delay 0.1 {call "amv_check"}}
 }
 {on move on
  {kill_delay "boragh120_settle"}
  {set "boragh120_moving" 1}
  {set "amv_settling" 0}
  {weapon_work "gun" 0}
  {ani_stop "fire"}
 }
 {on move off
  {kill_delay "boragh120_settle"}
  {set "boragh120_moving" 0}
  {set "amv_settling" 1}
  {weapon_work "gun" 0}
  {delay 0.6 "boragh120_settle"
   {set "amv_settling" 0}
   {call "amv_check"}
  }
 }
 {on operatable on {call "amv_check"}}
 {on operatable off {weapon_work "gun" 0}}
 {on crew in {delay 0.1 {call "amv_check"}}}
 {on repair {delay 0.1 {call "amv_check"}}}
 {on "update_gun" overload {call "amv_check"}}
 {on "weapon_turn_on" overload
  {inherited}
  {call "amv_check"}
  {call "update_mgun"}
 }
 {on "amv_check"
  {if "boragh120_moving" {weapon_work "gun" 0}
   else "amv_settling" {weapon_work "gun" 0}
   else not operatable {weapon_work "gun" 0}
   else not work "body" {weapon_work "gun" 0}
   else not work "turret" {weapon_work "gun" 0}
   else not work "gun" {weapon_work "gun" 0}
   else not work "stabilizer" {weapon_work "gun" 0}
   else not work "gunner_panel" {weapon_work "gun" 0}
   else tagged "no_power" {weapon_work "gun" 0}
   else tagged "contusion" {weapon_work "gun" 0}
   else {weapon_work "gun" 1}}
 }
 {on fire "mgun" overload
  ("cw_check_shooting" weap_id(mgun))
  {view start "boragh_flash"}
  {view start "boragh_shell"}
  {kill_delay "boragh_flash"}
  {delay 0.08 "boragh_flash"
   {view pause "boragh_flash"}
   {view pause "boragh_shell"}
  }
 }
 {on fire "gun" overload
  ("cw_check_shooting" weap_id(gun))
  {spawn "tank_canon_fire_small" "foresight1" x}
  {ani_play "fire"}
 }
}
