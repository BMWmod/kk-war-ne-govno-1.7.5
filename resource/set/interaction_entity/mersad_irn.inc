{
 "mersad_irn_launch"
 {on "add_movement_sound" overload
  {link_sound "rotate_turret" "vehicle/turret/light_m1"}
 }
 {on spawn
  {delay 0.15 {call "mersad_check_link"}}
 }
 {on "mersad_check_link"
  {kill_delay "mersad_tow_poll"}
  {if not tagged "destroyed"
   {if linked
    {tags add "mersad_towed"}
    {weapon_work "gun" 0} {weapon_work "radar" 0}
   else tagged "mersad_towed"
    {tags remove "mersad_towed"}
    {call "update_gun"}
   }
   {delay 0.5 "mersad_tow_poll" {call "mersad_check_link"}}
  }
 }
 {on move on {weapon_work "gun" 0} {weapon_work "radar" 0}}
 {on move off {delay 0.1 {call "update_gun"}}}
 {on crew in {delay 0.1 {call "update_gun"}}}
 {on operatable on {delay 0.1 {call "update_gun"}}}
 {on operatable off {weapon_work "gun" 0} {weapon_work "radar" 0}}
 {on repair {delay 0.1 {call "update_gun"}}}
 {on break {delay 0.1 {call "update_gun"}}}
 {on "update_gun" overload
  {if not operatable {weapon_work "gun" 0} {weapon_work "radar" 0}
   else linked {weapon_work "gun" 0} {weapon_work "radar" 0}
   else velocity 0 {weapon_work "gun" 0} {weapon_work "radar" 0}
   else not work "body" {weapon_work "gun" 0} {weapon_work "radar" 0}
   else not work "turret" {weapon_work "gun" 0} {weapon_work "radar" 0}
   else not work "gun" {weapon_work "gun" 0} {weapon_work "radar" 0}
   else not work "radar" {weapon_work "gun" 0} {weapon_work "radar" 0}
   else tagged "contusion" {weapon_work "gun" 0} {weapon_work "radar" 0}
   else {weapon_work "gun" 1} {weapon_work "radar" 1}}
 }
 {on "init_gun" overload
  {call "update_gun"}
  {add_view "rok_tail" "tail00" "tail00"}
  {add_view "rok_tail" "tail01" "tail01"}
  {add_view "rok_tail" "tail02" "tail02"}
 }
 {on fire "gun" overload
  ("low_speed_bullet")
  {if name "00" {call "mersad_rail00"}
   else name "01" {call "mersad_rail01"}
   else name "02" {call "mersad_rail02"}
   else tagged "mersad_next01" {call "mersad_rail01"}
   else tagged "mersad_next02" {call "mersad_rail02"}
   else {call "mersad_rail00"}
  }
  ("cw_check_shooting" weap_id(gun))
 }
 {on "mersad_rail00"
  {tags remove "mersad_next01"}
  {tags remove "mersad_next02"}
  {tags add "mersad_next01"}
  {delay 0.1 {spawn "shahin_irn_carrier" "shooter00" x}}
  {view start "tail00"}
  {spawn "startsmoke" "tail00" x}
  {delay 0.4 {view pause "tail00"}}
 }
 {on "mersad_rail01"
  {tags remove "mersad_next01"}
  {tags remove "mersad_next02"}
  {tags add "mersad_next02"}
  {delay 0.1 {spawn "shahin_irn_carrier" "shooter01" x}}
  {view start "tail01"}
  {spawn "startsmoke" "tail01" x}
  {delay 0.4 {view pause "tail01"}}
 }
 {on "mersad_rail02"
  {tags remove "mersad_next01"}
  {tags remove "mersad_next02"}
  {delay 0.1 {spawn "shahin_irn_carrier" "shooter02" x}}
  {view start "tail02"}
  {spawn "startsmoke" "tail02" x}
  {delay 0.4 {view pause "tail02"}}
 }
}
