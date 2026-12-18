{
 "khordad15_irn_launch"
 {on spawn
  {call "kh15_block"}
  {delay 0.4 {call "kh15_check"}}
 }

 {on crew in {delay 0.1 {call "kh15_check"}}}
 {on operatable on {delay 0.1 {call "kh15_check"}}}
 {on operatable off {set "kh15_recover" 1} {call "kh15_block"}}
 {on move on {call "kh15_block"}}
 {on move off {delay 0.1 {call "kh15_check"}}}
 {on "kh15_block" {weapon_work "radar" 0} {weapon_work "gun2" 0}}
 {on "kh15_check"
  {if operatable
   {if "kh15_recover"
    {if not tagged "cwsh_passive"
     {if not tagged "cwsh_tempdisable_radar"
      {if work "commander_triplex"
       {if not tagged "no_power"
        {set "kh15_recover" 0} {call "cwsh_radar_on"}
       }
      }
     }
    }
   }
  }
  {call "update_radar"} {call "update_gun23"}
 }
 {on break
  {if component "commander_triplex" {set "kh15_recover" 1} {call "cwsh_radar_off"}}
  {delay 0.1 {call "kh15_check"}}
 }
 {on repair {delay 0.1 {call "kh15_check"}}}
 {on "cwsh_radar_off"
  {call "kh15_block"}
  {with_linked_entity "vehicle9" {call "stop"}}
 }
 {on "cwsh_radar_on"
  {if work "commander_triplex"
   {with_linked_entity "vehicle9" {call "start"}}
  }
  {delay 0.1 {call "kh15_check"}}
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
  {add_view "rok_tail" "tail03" "tail03"}
 }
 {on fire "gun2" overload
  ("low_speed_bullet")
  {if name "00" {call "k15_00"}
   else name "01" {call "k15_01"}
   else name "02" {call "k15_02"}
   else name "03" {call "k15_03"}
   else tagged "k15_next01" {call "k15_01"}
   else tagged "k15_next02" {call "k15_02"}
   else tagged "k15_next03" {call "k15_03"}
   else {call "k15_00"}
  }
  ("cw_check_shooting" weap_id(gun2))
 }
 {on "k15_00"
  {tags remove "k15_next01"}
  {tags remove "k15_next02"}
  {tags remove "k15_next03"}
  {tags add "k15_next01"}
  {delay 0.1 {spawn "sayyad3_irn_carrier" "shooter00" x}}
  {view start "tail00"}
  {spawn "startsmoke" "tail00" x}
  {delay 0.4 {view pause "tail00"}}
 }
 {on "k15_01"
  {tags remove "k15_next01"}
  {tags remove "k15_next02"}
  {tags remove "k15_next03"}
  {tags add "k15_next02"}
  {delay 0.1 {spawn "sayyad3_irn_carrier" "shooter01" x}}
  {view start "tail01"}
  {spawn "startsmoke" "tail01" x}
  {delay 0.4 {view pause "tail01"}}
 }
 {on "k15_02"
  {tags remove "k15_next01"}
  {tags remove "k15_next02"}
  {tags remove "k15_next03"}
  {tags add "k15_next03"}
  {delay 0.1 {spawn "sayyad3_irn_carrier" "shooter02" x}}
  {view start "tail02"}
  {spawn "startsmoke" "tail02" x}
  {delay 0.4 {view pause "tail02"}}
 }
 {on "k15_03"
  {tags remove "k15_next01"}
  {tags remove "k15_next02"}
  {tags remove "k15_next03"}
  {delay 0.1 {spawn "sayyad3_irn_carrier" "shooter03" x}}
  {view start "tail03"}
  {spawn "startsmoke" "tail03" x}
  {delay 0.4 {view pause "tail03"}}
 }
}
