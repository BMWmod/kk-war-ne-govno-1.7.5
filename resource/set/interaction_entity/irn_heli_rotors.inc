{
 "irn_heli_rotors"
 ; MP can create a helicopter already airborne, bypassing engine_start.
 {on spawn
  {delay 0.35 {call "irn_check_rotors"}}
 }
 {on "check_alt" {call "irn_check_rotors"}}
 {on "irn_check_rotors"
  {if tagged "irn_pending_stop"
   {if not altitude 3 {call "irn_rotors_stop"}}
  }
  {if altitude 3
   {if not tagged "cwhs_landing"
    {if not tagged "irn_rotors_running" {call "irn_rotors_run"}}
   }
  }
 }
 {on "takeoff"
  {tags remove "irn_pending_stop"}
  {delay 0.1 "irn_takeoff" {call "irn_rotors_run"}}
 }
 {on "takeoff_load"
  {tags remove "irn_rotors_running"}
  {delay 0.1 "irn_takeoff" {call "irn_rotors_run"}}
 }
 {on "engine_on" overload
  {kill_delay "irn_shutdown"}
  {tags remove "irn_pending_stop"}
  {if not tagged "irn_rotors_running"
   {if not tagged "irn_rotors_starting"
    {tags add "irn_rotors_starting"}
    {set "engine_started" 1}
    {tags add "engine_started"}
    {call "update_power"}
    {ani_stop "engine_stop"}
    {stop_sound "engine_stop"}
    {play_sound "engine_start"}
    {ani_play "engine_start" callback}
    {view start "engine_exhaust"}
    {delay 1 {view pause "engine_exhaust"}}
    {delay 2.4 "irn_start_timeout" {call "irn_rotors_run"}}
   }
  }
 }
 {on animation_end "engine_start" overload
  {if tagged "irn_rotors_starting" {call "irn_rotors_run"}}
 }
 {on "irn_rotors_run"
  {if not dead
   {if not tagged "irn_rotors_failed"
    {if not tagged "irn_rotors_running"
     {kill_delay "irn_shutdown"}
     {tags remove "irn_pending_stop"}
     {kill_delay "irn_start_timeout"}
     {tags remove "irn_rotors_starting"}
     {tags add "irn_rotors_running"}
     {set "engine_started" 1}
     {tags add "engine_started"}
     {ani_stop "engine_start"}
     {ani_stop "engine_stop"}
     {stop_sound "engine_start"}
     {stop_sound "engine_stop"}
     {ani_play "engine_work" loop}
     {play_sound "engine_work" 1}
     {kill_delay "check_altitude"}
     {kill_delay "start_check_altitude"}
     {delay 0.3 "start_check_altitude" {call "check_altitude"}}
    }
   }
  }
 }
 {on "engine_stop" overload
  {kill_delay "irn_shutdown"}
  {if dead {call "irn_rotors_stop"}
   else {delay 0.35 "irn_shutdown"
    {if not altitude 3 {call "irn_rotors_stop"}
     else tagged "cwhs_landing" {call "irn_rotors_stop"}
     else tagged "irn_rotors_failed" {call "irn_rotors_stop"}
     else {tags add "irn_pending_stop"}
    }
   }
  }
 }
 {on "irn_rotors_stop"
  {tags remove "irn_pending_stop"}
  {kill_delay "irn_takeoff"}
  {kill_delay "irn_start_timeout"}
  {kill_delay "start_check_altitude"}
  {kill_delay "check_altitude"}
  {tags remove "irn_rotors_starting"}
  {tags remove "irn_rotors_running"}
  {tags remove "engine_started"}
  {set "engine_started" 0}
  {ani_stop "engine_start"}
  {ani_stop "engine_work"}
  {stop_sound "fly"}
  {stop_sound "engine_start"}
  {stop_sound "engine_work"}
  {play_sound "engine_stop"}
  {ani_play "engine_stop" 0.6}
 }
 {on "fall" {tags add "irn_rotors_failed"}}
 {on "tear_propeller_up" {tags add "irn_rotors_failed"}}
 {on "tear_propeller_down" {tags add "irn_rotors_failed"}}
 {on "tear_propeller_tail" {tags add "irn_rotors_failed"}}
 {on ground_hit {tags remove "irn_rotors_running"}}
 {on repair {if work "propeller" {if work "engine" {tags remove "irn_rotors_failed"}}}}
}
