{
 "khordad3_irn_launch"
 {on spawn
  {call "kh_block"}
  {delay 0.4 {call "kh_check"}}
 }

 {on crew in {delay 0.1 {call "kh_check"}}}
 {on operatable on {delay 0.1 {call "kh_check"}}}
 {on operatable off {set "kh_recover" 1} {call "kh_block"}}
 {on move on {call "kh_block"}}
 {on move off {delay 0.1 {call "kh_check"}}}
 {on "kh_block" {weapon_work "radar" 0} {weapon_work "gun2" 0}}
 {on "kh_check"
  {if operatable
   {if "kh_recover"
    {if not tagged "cwsh_passive"
     {if not tagged "cwsh_tempdisable_radar"
      {if work "commander_triplex"
       {if not tagged "no_power"
        {set "kh_recover" 0} {call "cwsh_radar_on"}
       }
      }
     }
    }
   }
  }
  {call "update_radar"} {call "update_gun23"}
 }
 {on break
  {if component "commander_triplex" {set "kh_recover" 1} {call "cwsh_radar_off"}}
  {delay 0.1 {call "kh_check"}}
 }
 {on repair {delay 0.1 {call "kh_check"}}}
 {on "cwsh_radar_off"
  {call "kh_block"}
  {with_linked_entity "vehicle9" {call "stop"}}
 }
 {on "cwsh_radar_on"
  {if work "commander_triplex"
   {with_linked_entity "vehicle9" {call "start"}}
  }
  {delay 0.1 {call "kh_check"}}
 }
 {on "update_radar"
  {if not operatable {weapon_work "radar" 0}
   else velocity 0 {weapon_work "radar" 0}
   else tagged "radar_off" {weapon_work "radar" 0}
   else tagged "no_power" {weapon_work "radar" 0}
   else tagged "cwsh_passive" {weapon_work "radar" 0}
   else tagged "cwsh_tempdisable_radar" {weapon_work "radar" 0}
   else tagged "dont_see_anything" {weapon_work "radar" 0}
   else tagged "stabilizer_damaged" {weapon_work "radar" 0}
   else tagged "contusion" {weapon_work "radar" 0}
   else not work "radar" {weapon_work "radar" 0}
   else not work "body" {weapon_work "radar" 0}
   else not work "turret" {weapon_work "radar" 0}
   else not work "turret_move_engine" {weapon_work "radar" 0}
   else not work "commander_triplex" {weapon_work "radar" 0}
   else not work "stabilizer" {weapon_work "radar" 0}
   else not work "gunner_panel" {weapon_work "radar" 0}
   else {weapon_work "radar" 1}}
 }
 {on "update_gun23" overload
  {if not operatable {weapon_work "gun2" 0}
   else velocity 0 {weapon_work "gun2" 0}
   else tagged "radar_off" {weapon_work "gun2" 0}
   else tagged "no_power" {weapon_work "gun2" 0}
   else tagged "cwsh_passive" {weapon_work "gun2" 0}
   else tagged "cwsh_tempdisable_radar" {weapon_work "gun2" 0}
   else tagged "dont_see_anything" {weapon_work "gun2" 0}
   else tagged "stabilizer_damaged" {weapon_work "gun2" 0}
   else tagged "contusion" {weapon_work "gun2" 0}
   else not work "radar" {weapon_work "gun2" 0}
   else not work "body" {weapon_work "gun2" 0}
   else not work "turret" {weapon_work "gun2" 0}
   else not work "turret_move_engine" {weapon_work "gun2" 0}
   else not work "commander_triplex" {weapon_work "gun2" 0}
   else not work "stabilizer" {weapon_work "gun2" 0}
   else not work "gunner_panel" {weapon_work "gun2" 0}
   else not work "gun2" {weapon_work "gun2" 0}
   else "specability" {weapon_work "gun2" 0}
   else {weapon_work "gun2" 1}}
 }
 {on "init_gun2"
  {add_view "rok_tail" "tail00" "tail00"}
  {add_view "rok_tail" "tail01" "tail01"}
  {add_view "rok_tail" "tail02" "tail02"}
 }
 {on fire "gun2" overload
  ("low_speed_bullet")
  {if name "00" {call "khordad3_rail00"}
   else name "01" {call "khordad3_rail01"}
   else name "02" {call "khordad3_rail02"}
   else tagged "khordad3_next01" {call "khordad3_rail01"}
   else tagged "khordad3_next02" {call "khordad3_rail02"}
   else {call "khordad3_rail00"}
  }
  ("cw_check_shooting" weap_id(gun2))
 }
 {on "khordad3_rail00"
  {tags remove "khordad3_next01"}
  {tags remove "khordad3_next02"}
  {tags add "khordad3_next01"}
  {delay 0.1 {spawn "taer2b_irn_carrier" "shooter00" x}}
  {view start "tail00"}
  {spawn "startsmoke" "tail00" x}
  {delay 0.4 {view pause "tail00"}}
 }
 {on "khordad3_rail01"
  {tags remove "khordad3_next01"}
  {tags remove "khordad3_next02"}
  {tags add "khordad3_next02"}
  {delay 0.1 {spawn "taer2b_irn_carrier" "shooter01" x}}
  {view start "tail01"}
  {spawn "startsmoke" "tail01" x}
  {delay 0.4 {view pause "tail01"}}
 }
 {on "khordad3_rail02"
  {tags remove "khordad3_next01"}
  {tags remove "khordad3_next02"}
  {delay 0.1 {spawn "taer2b_irn_carrier" "shooter02" x}}
  {view start "tail02"}
  {spawn "startsmoke" "tail02" x}
  {delay 0.4 {view pause "tail02"}}
 }
}
