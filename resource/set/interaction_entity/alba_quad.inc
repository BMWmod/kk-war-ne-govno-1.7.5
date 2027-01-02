{
    "alba_quad_ammo"
    ; Use the event position only. The throw trajectory and the inventory
    ; item's rotating root are not attitude references for a rotorcraft.
    {on "onThrow"
        {spawn "alba_quad_air" no_normal}
        {delete}
    }
}
{
    ; Both paint schemes use the same airframe. Their return and packing
    ; actions remain on the individual aircraft.
    "quad_rotorcraft"
    {on "link_flare_fx" overload}
    ; Map scripts set altitude and also issue a move towards a nearby entity.
    ; Cancel only that initial move, once. Never clear later player orders.
    {on spawn
        {if not tagged "alba_quad_initialized"
            {tags add "alba_quad_initialized"}
            {delay 0.1 "alba_quad_init" {call "alba_quad_start"}}
            {delay 1.0 "alba_quad_expire" {kill_delay "alba_quad_init"}}
        }
    }
    {on "alba_quad_start"
        {if not dead
            {if tagged "cw_autotakeoff_activated"
                {drop_orders}
                {call "alba_quad_spin"}
            else
                {delay 0.1 "alba_quad_init" {call "alba_quad_start"}}
            }
        }
    }
    ; Override the fixed-wing small_UAV callbacks. In particular there is no
    ; horizontal impulse, wheel separation, takeoff-speed gate or fly animation.
    {on "check_takeoff_speed" overload}
    {on "check_wings" overload}
    {on "takeoff" overload
        {tags add "cwfs_set_fuel"}
        {if chassis "airborne"
            ; Two altitude toggles while still airborne invoke CW hover.
            ; A delayed first takeoff or save reload must not toggle it.
            {if tagged "heli_in_flight"
                {if tagged "cwhs_landing"
                    {if user_control {call "cwsh_switch_hatch"}}
                }
             else
                {call "max_speed"}
                {delay 0.1 "quad_hover"
                    {components "hover" break}
                    {components "hover" repair}
                    {if tagged "cwhs_hovering" {tags add "cwhs_speed_1"}}
                }
            }
            {call "alba_quad_flight"}
            {call "update_weaponry"}
        }
    }
    ; Finish the standard heli_speed_30 sequence even below its last
    ; velocity check, e.g. when switching to hover straight after launch.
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
        {tags remove "alba_rotors"}
        {call "alba_quad_flight"}
    }
    {on "alba_quad_flight"
        {kill_delay "quad_touchdown"}
        {tags remove "cwhs_landing"}
        {tags add "heli_in_flight"}
        {call "alba_quad_spin"}
        {call "check_moveability"}
    }
    {on "alba_quad_spin"
        {if not dead
            {if work "engine"
                {if not tagged "alba_rotors"
                    {tags add "alba_rotors"}
                    {set "engine_started" 1}
                    {tags add "engine_started"}
                    {ani_stop "engine_stop"}
                    {ani_stop "engine_start"}
                    {stop_sound "engine_start"}
                    {ani_play "engine_work" loop}
                    {play_sound "engine_work" 1}
                }
            }
        }
    }
    {on animation_end "engine_start" overload {call "alba_quad_spin"}}
    {on "alba_quad_stop"
        {kill_delay "alba_quad_init"}
        {kill_delay "quad_touchdown"}
        {kill_delay "quad_hover"}
        {if tagged "heli_in_flight"
            {tags remove "heli_in_flight"}
            {tags remove "cwhs_deccelerate_me"}
            {tags remove "cwhs_accelerate_me"}
            {tags remove "cwhs_hovering"}
            {tags remove "cwhs_speed_1"}
            {components "zpu_indicator" repair}
        }
        {tags remove "alba_rotors"}
        {tags remove "engine_started"}
        {set "engine_started" 0}
        {ani_stop "engine_start"}
        {ani_stop "engine_work"}
        {ani_play "engine_stop"}
        {stop_sound "engine_start"}
        {stop_sound "engine_work"}
    }
    {on "fall" {call "alba_quad_stop"}}
    {on "mp_destroy" {call "alba_quad_stop"}}
    {on "landing" overload {call "quad_touchdown"}}
    {on "landing_load" overload {call "quad_touchdown"}}
    {on "quad_touchdown"
        {tags add "cwhs_landing"}
        {kill_delay "quad_touchdown"}
        {if not chassis "airborne" {call "alba_quad_stop"}
         else not altitude 0.5 {call "alba_quad_stop"}
         else {delay 0.2 "quad_touchdown" {call "quad_touchdown"}}}
    }
    {on ground_hit overload
        {if tagged "cwhs_landing" {call "alba_quad_stop"}
         else {inherited}}
    }
    {on engine off overload
        {if tagged "heli_in_flight" {tags add "cwfs_set_fuel"}}
        ; Releasing movement controls in the air does not stop the rotors.
        {if dead {call "alba_quad_stop"}
         else not chassis "airborne" {call "alba_quad_stop"}
         else not work "engine" {call "alba_quad_stop"}
         else not altitude 0.5 {call "alba_quad_stop"}}
    }
}
{
    "alba_quad_air"
    {on "add_movement_sound" overload
        {link_sound "engine_start" "vehicle/airborne/small_UAV/small_UAV_start"}
        {link_sound "engine_work"  "vehicle/airborne/small_UAV/small_UAV_work"}
        {link_sound "engine_stop"  "vehicle/airborne/small_UAV/small_UAV_stop"}
    }
    ; The original USA relay checks rq11_control and handles return orders.
    ; On the ground the same ability turns the aircraft back into the pack.
    {on "specability" overload
        {if chassis "wheel"
            {if not dead
                {spawn "alba_quad_ammo" "basis" x}
                {delete}
            }
        else {inherited}}
    }
}
