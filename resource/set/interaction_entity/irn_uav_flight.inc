{
    "irn_uav_flight"
    {on spawn
        {link_sound "irn_prop_loop" "vehicle/airborne/small_uav/small_UAV_work"}
        {delay 0.25 "irn_air_spawn" {call "irn_prop_check"}}
    }
    {on "check_alt" {call "irn_prop_check"}}
    {on "irn_prop_check"
        {if altitude 3
            {if chassis "airborne" {call "irn_prop_on"}}
        }
    }
    {on "takeoff_actions" {call "irn_prop_on"}}
    {on "takeoff_load" {call "irn_prop_on"}}
    {on animation_end "engine_start" overload {call "irn_prop_on"}}
    {on "irn_prop_on"
        {if not dead
            {if not tagged "irn_crashed"
                {if work "engine"
                    {if not tagged "irn_prop_active"
                        {tags add "irn_prop_active"}
                        {set "engine_started" 1}
                        {ani_stop "engine_stop"}
                        {ani_stop "engine_start"}
                        {stop_sound "engine_start"}
                        {stop_sound "engine_stop"}
                        {ani_play "engine_work" loop}
                        {play_sound "irn_prop_loop" 1}
                        {if work "OLS" {ani_play "ols_work" 0.3 loop}}
                    }
                }
            }
        }
    }
    {on "irn_prop_off"
        {kill_delay "irn_air_spawn"}
        {tags remove "irn_prop_active"}
        {ani_stop "engine_work"}
        {ani_stop "ols_work"}
        {stop_sound "irn_prop_loop"}
    }
    {on "engine_stop" {call "irn_prop_off"}}
    {on break {if component "engine" {call "irn_prop_off"}}}
    {on "mp_destroy" {tags add "irn_crashed"} {call "irn_prop_off"}}
    {on "fall" {tags add "irn_crashed"} {call "irn_prop_off"}}
    {on "landing" {ani_stop "ols_work"}}
    {on "landing_load" {ani_stop "ols_work"}}
    {on contact overload
        {if effector "tree"
            {if not tagged "irn_crashed"
                {tags add "irn_crashed"}
                {chassis_work 0}
                {components "engine" break}
                {call "irn_prop_off"}
                {call "mp_destroy"}
            }
        else {inherited}}
    }
}
