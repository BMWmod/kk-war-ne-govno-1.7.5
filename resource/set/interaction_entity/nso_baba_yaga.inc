{
    "nso_baba_yaga"
    {on "add_movement_sound" overload
        {link_sound "engine_start" "vehicle/airborne/small_UAV/small_UAV_start"}
        {link_sound "yaga_motor"   "vehicle/airborne/small_UAV/small_UAV_work"}
        {link_sound "engine_stop"  "vehicle/airborne/small_UAV/small_UAV_stop"}
    }
    {on "link_flare_fx" overload}
    {on "check_pilot_existance" overload}
    {on "specability" overload}

    ; MP's autotakeoff sets the altitude, then orders a move to a nearby
    ; entity. Clear that one order so the rotors settle into a hover.
    {on spawn
        {weapon_work "gun2" 0}
        {if not tagged "cw_autotakeoff_activated"
            {delay 0.1 "yaga_init" {call "yaga_start"}}
            {delay 1 {kill_delay "yaga_init"}}
        }
    }
    {on "yaga_start"
        {if not dead
            {if tagged "cw_autotakeoff_activated"
                {drop_orders}
                {call "yaga_flight"}
            else
                {delay 0.1 "yaga_init" {call "yaga_start"}}
            }
        }
    }

    ; A movement-engine notification can precede the airborne chassis change.
    ; The three motor clips each drive all six propellers and their blur discs.
    {on engine on overload {call "engine_on"}}
    {on "engine_on" overload
        {if not tagged "yaga_lost"
            {if not tagged "yaga_rotors"
                {if not tagged "yaga_starting"
                    {if work "engine"
                        {tags add "yaga_starting"}
                        {tags add "engine_started"}
                        {set "engine_started" 1}
                        {call "update_power"}
                        {ani_stop "engine_stop"}
                        {stop_sound "engine_stop"}
                        {play_sound "engine_start"}
                        {ani_play "engine_start" callback}
                    }
                }
            }
        }
    }
    {on animation_end "engine_start" overload
        {if tagged "yaga_starting" {call "yaga_sync"}}
    }

    ; Takeoff is a timer. Landing is immediate, and the skids can become
    ; active without a second engine-off notification.
    {on "takeoff" overload
        {tags add "cwfs_set_fuel"}
        {if chassis "airborne"
            {if not tagged "yaga_lost"
                ; Double L cancels a descent before touchdown. MP's initial
                ; autotakeoff can mark us in flight before this timer fires.
                {if tagged "cwhs_landing"
                    {if tagged "heli_in_flight"
                        {if user_control {call "cwsh_switch_hatch"}}
                     else {call "yaga_cruise"}}
                 else {call "yaga_cruise"}}
                {call "yaga_flight"}
                {call "update_lights"}
            }
        }
    }
    {on "yaga_cruise"
        {call "max_speed"}
        {kill_delay "yaga_hover"}
        {delay 0.1 "yaga_hover"
            {components "hover" break}
            {components "hover" repair}
            {if tagged "cwhs_hovering" {tags add "cwhs_speed_1"}}
        }
    }
    ; The stock heli_speed_40 steps end at velocity 9. A multicopter
    ; can already be slower when the player requests a hover.
    {on "cwhs_change_speed"
        {if tagged "cwhs_deccelerate_me"
            {if not velocity 9
                {tags remove "cwhs_deccelerate_me"}
                {tags add "cwhs_speed_1"}
                {tags add "cwhs_hovering"}
            }
        }
    }
    {on "takeoff_load" overload
        ; Tags survive a save, an audible loop does not necessarily survive.
        {delay 0.1 "yaga_load"
            {tags remove "yaga_rotors"}
            {call "yaga_sync"}
        }
    }
    {on "yaga_flight"
        {if not tagged "yaga_lost"
            {kill_delay "yaga_touchdown"}
            {tags remove "cwhs_landing"}
            {tags add "heli_in_flight"}
            {call "check_moveability"}
            {call "yaga_spin"}
            {kill_delay "yaga_arm"}
            {delay 0.15 "yaga_arm" {call "yaga_rack"}}
        }
    }
    ; Reuse the helicopter's one-second altitude check. In particular a
    ; ground-to-air switch need not generate another movement-engine event.
    {on "check_alt"
        {tags remove "cwhs_speed_changed"}
        {call "yaga_sync"}
    }
    {on "yaga_sync"
        {if not tagged "yaga_lost"
            {if not chassis "airborne" {call "yaga_stop"}
             else not work "engine" {call "yaga_stop"}
             else tagged "cwhs_landing"
                {if not altitude 0.5 {call "yaga_stop"}
                 else not tagged "heli_in_flight" {call "yaga_flight"}
                 else {call "yaga_spin"}}
             else altitude 0.5
                {if not tagged "heli_in_flight" {call "yaga_flight"}
                 else {call "yaga_spin"} {call "yaga_rack"}}
            }
        }
    }
    {on "yaga_spin"
        {if not tagged "yaga_lost"
            {if not tagged "yaga_rotors"
                {if work "engine"
                    {tags remove "yaga_starting"}
                    {tags add "yaga_rotors"}
                    {tags add "engine_started"}
                    {set "engine_started" 1}
                    {ani_stop "engine_stop"}
                    {ani_stop "engine_start"}
                    {stop_sound "engine_stop"}
                    {stop_sound "engine_start"}
                    {ani_play "engine_work" loop}
                    {play_sound "yaga_motor" 1}
                }
            }
        }
    }
    {on "landing" overload {call "yaga_land"}}
    {on "landing_load" overload {call "yaga_land"}}
    {on "yaga_land"
        {tags add "cwhs_landing"}
        {kill_delay "yaga_init"}
        {kill_delay "yaga_arm"}
        {weapon_work "gun2" 0}
        {kill_delay "yaga_touchdown"}
        {call "yaga_touchdown"}
    }
    {on "yaga_touchdown"
        {if tagged "cwhs_landing"
            {if not chassis "airborne" {call "yaga_stop"}
             else not altitude 0.5 {call "yaga_stop"}
             else {delay 0.15 "yaga_touchdown" {call "yaga_touchdown"}}}
        }
    }
    {on ground_hit overload
        {if tagged "cwhs_landing" {call "yaga_stop"}
         else chassis "airborne" {inherited}}
    }
    {on engine off overload
        {if tagged "heli_in_flight" {tags add "cwfs_set_fuel"}}
        {call "engine_stop"}
    }
    {on "engine_stop" overload
        ; Releasing movement controls while hovering must not mute the motors.
        {if tagged "yaga_lost" {call "yaga_stop"}
         else not chassis "airborne" {call "yaga_stop"}
         else not work "engine" {call "yaga_stop"}
         else not altitude 0.5 {call "yaga_stop"}}
    }
    {on "yaga_stop"
        {kill_delay "yaga_touchdown"}
        {kill_delay "yaga_arm"}
        {weapon_work "gun2" 0}
        {if tagged "heli_in_flight"
            {kill_delay "yaga_hover"}
            {tags remove "heli_in_flight"}
            {tags remove "cwhs_deccelerate_me"}
            {tags remove "cwhs_accelerate_me"}
            {tags remove "cwhs_hovering"}
            {tags remove "cwhs_speed_1"}
            {components "zpu_indicator" repair}
        }
        {if tagged "engine_started"
            {tags remove "yaga_rotors"}
            {tags remove "yaga_starting"}
            {tags remove "engine_started"}
            {set "engine_started" 0}
            {ani_stop "engine_start"}
            {ani_stop "engine_work"}
            {stop_sound "engine_start"}
            {stop_sound "yaga_motor"}
            {ani_play "engine_stop"}
            {play_sound "engine_stop"}
        }
    }

    ; This rack is independent of the helicopter's "gun" and "ptur" slots.
    {on "update_weaponry" {call "yaga_rack"}}
    {on "yaga_rack"
        {if tagged "yaga_lost" {weapon_work "gun2" 0}
         else not chassis "airborne" {weapon_work "gun2" 0}
         else not altitude 0.5 {weapon_work "gun2" 0}
         else not tagged "yaga_rotors" {weapon_work "gun2" 0}
         else tagged "cwhs_landing" {weapon_work "gun2" 0}
         else tagged "r17mp_suppressed" {weapon_work "gun2" 0}
         else tagged "dont_see_anything" {weapon_work "gun2" 0}
         else not work "engine" {weapon_work "gun2" 0}
         else not work "electronics" {weapon_work "gun2" 0}
         else {weapon_work "gun2" 1}}
    }
    ; End the current attack after one release, without leaving direct control.
    {on fire "gun2" {drop_orders}}

    ; A small one-piece wreck. Never switch to a full helicopter's _xx
    ; skeleton or run its landing-gear, tail and wing break-up sequences.
    {on "fall" overload {call "yaga_crash"}}
    {on "mp_destroy" overload {call "yaga_crash"}}
    {on "die" overload {call "yaga_crash"}}
    {on "_explosion" overload {call "yaga_crash"}}
    {on "_burnout" overload {call "yaga_crash"}}
    {on "yaga_crash"
        {if not tagged "yaga_lost"
            {tags add "yaga_lost"}
            {tags add "destroyed"}
            {tags remove "air"}
            {tags remove "heli_in_flight"}
            {call "stat_break"}
            {drop_orders}
            {reset_manual_control}
            {able select 0}
            {able repaired 0}
            {chassis_work 0}
            {call "engine_stop"}
            {stop_sound "engine_stop"}
            {ani_wind "engine_stop" end}
            {explosive 0}
            {burn stop}
            {clear_inventory}
            {spawn "tank_die_particle" "body"}
            {tear "piece_medium_steel" bone "body" {impulse up 2 1 dir 2 1}}
            {volumes disable all}
            {kick_entity_manager}
            {delay 0.1 {delete}}
        }
    }
}

; BombShooter copies the carrier's velocity after the spawn event. Clear it
; on the next tick, then give the object only a small, random lateral drift.
; The aim point and camera angle never enter the physical release.
{"nso_yaga_payload"
    {on spawn
        {if altitude 0.4
            {tags add "yaga_falling"}
            {delay 0.01
                {constrain_velocity 0}
                {impulse up -2 fx 0 0.75 fy 0 0.75 com}
            }
            {delay 0.16 {volumes "body" enable contact}}
        }
    }
    {on contact {call "yaga_impact"}}
    {on ground_hit {call "yaga_impact"}}
    {on "yaga_impact"
        {if tagged "yaga_falling"
            {tags remove "yaga_falling"}
            {stuff_detonate}
        }
    }
}
