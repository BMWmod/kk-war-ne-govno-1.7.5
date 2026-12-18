{
 "kavosh_irn"
 ("mercedes_sound")
 {on spawn
  {tags add "radar_off"}
  {tags add "kv_travel"}
  {ani_wind "travel" end}
  {ani_wind "visor1" end}
  {delay 1.0 "kv_spawn" {call "kv_park"}}
 }
 {on move on
  {kill_delay "kv_spawn"}
  {kill_delay "kv_ready"}
  {tags add "kv_moving"}
  {tags add "kv_travel"}
  {if tagged "kv_scan" {call "cwsh_radar_off"}}
  {ani_wind "radar_loop" begin}
  {ani_play "travel" +1 resume}
 }
 {on move off
  {kill_delay "kv_spawn"}
  {tags remove "kv_moving"}
  {call "kv_park"}
 }
 {on "kv_park"
  {if not tagged "kv_moving"
   {ani_play "travel" -1 resume}
   {kill_delay "kv_ready"}
   {delay 2.0 "kv_ready"
    {tags remove "kv_travel"}
    {call "kv_update"}
   }
  }
 }
 {on crew in {delay 0.2 {call "kv_update"}}}
 {on crew out {delay 0.1 {call "kv_update"}}}
 {on operatable on {delay 0.2 {call "kv_update"}}}
 {on repair {delay 0.2 {call "kv_update"}}}
 {on break
  {if component "commander_triplex" {call "cwsh_radar_off"}}
 }
 {on "update_antiradar" overload {call "kv_update"}}
 {on "kv_update"
  {if not operatable {call "kv_block"}
   else not crew_in_place "commander" {call "kv_block"}
   else tagged "kv_travel" {call "kv_block"}
   else tagged "no_power" {call "kv_block"}
   else tagged "cwsh_passive" {call "kv_block"}
   else tagged "cwsh_tempdisable_radar" {call "kv_block"}
   else not work "commander_triplex" {call "kv_block"}
   else tagged "kv_scan"
    {with_linked_entity "vehicle9" {call "start"}}
   else {call "cwsh_radar_on"}
  }
 }
 {on "kv_block"
  {if not tagged "radar_off" {call "cwsh_radar_off"}}
 }
 {on "cwsh_radar_on"
  {if not operatable {call "kv_stop"}
   else not crew_in_place "commander" {call "kv_stop"}
   else tagged "kv_travel" {call "kv_stop"}
   else tagged "no_power" {call "kv_stop"}
   else tagged "cwsh_passive" {call "kv_stop"}
   else tagged "cwsh_tempdisable_radar" {call "kv_stop"}
   else not work "commander_triplex" {call "kv_stop"}
   else
    {if not tagged "kv_scan"
     {tags add "kv_scan"}
     {ani_play "radar_loop" loop}
     {ani_play "visor1" -1}
    }
    {with_linked_entity "vehicle9" {call "start"}}
  }
 }
 {on "cwsh_radar_off" {call "kv_stop"}}
 {on "kv_stop"
  {tags remove "kv_scan"}
  {ani_stop "radar_loop"}
  {ani_play "visor1"}
  {with_linked_entity "vehicle9" {call "stop"}}
 }
}
