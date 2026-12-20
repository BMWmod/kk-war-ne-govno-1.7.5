{
    "shahed181_irn"
    {on "link_flare_fx" overload}
    {on "link_engine_effects" overload}
    {on "eject_all" overload}
    {on "add_movement_sound" overload
        {link_sound "engine_start" "vehicle/airborne/small_uav/small_UAV_start"}
        {link_sound "engine_work" "vehicle/airborne/small_uav/small_UAV_work"}
        {link_sound "engine_stop" "vehicle/airborne/small_uav/small_UAV_stop"}
    }
    {on "air_attack" overload
        {tags add "air_attacking"}
        {delay 5 {tags remove "air_attacking"}}
    }
    {on "u_w_electronics_damaged"
        {ani_stop "ols_work"}
        {weapon_work "gun" 0}
        {weapon_work "bomber" 0} {weapon_work "ptur" 0}
        {call "fall"}
    }
    {on "update_weaponry" overload
        {inherited}
        {if not work "ptur" {weapon_work "bomber" 0} {weapon_work "ptur" 0}}
        {if tagged "OLS_break"
            {ani_stop "ols_work"}
            {weapon_work "gun" 0}
            {weapon_work "bomber" 0} {weapon_work "ptur" 0}
        }
    }

    {on fire "bomber" overload
        ("low_speed_bullet")
        ("cw_check_shooting" weap_id(bomber))
        {tags remove "launch_00"}
        {tags remove "launch_01"}
        {tags remove "launch_02"}
        {tags remove "launch_03"}
        {if name "00" {call "drop_00"}
         else name "01" {call "drop_01"}
         else tagged "next_bomber_right" {call "drop_01"}
         else {call "drop_00"}
        }
    }
    {on "drop_00"
        {tags add "next_bomber_right"}
        {tags add "launch_00"}
        {spawn "sadid_irn_guided_00" "release_00" x}
        {kill_delay "clear_launch_00"}
        {delay 2.0 "clear_launch_00" {tags remove "launch_00"}}
    }
    {on "drop_01"
        {tags remove "next_bomber_right"}
        {tags add "launch_01"}
        {spawn "sadid_irn_guided_01" "release_01" x}
        {kill_delay "clear_launch_01"}
        {delay 2.0 "clear_launch_01" {tags remove "launch_01"}}
    }
    {on fire "ptur" overload
        ("low_speed_bullet")
        {if name "00" {call "s181_fire_left"}
         else name "01" {call "s181_fire_right"}
         else tagged "s181_next_right" {call "s181_fire_right"}
         else {call "s181_fire_left"}
        }
        ("cw_check_shooting" weap_id(ptur))
    }
    {on "s181_fire_left"
        {tags add "s181_next_right"}
        {spawn "startsmoke" "sadid_out_00" x}
        {delay 0.1 {spawn "sadid1_irn_carrier" "sadid_out_00" x}}
    }
    {on "s181_fire_right"
        {tags remove "s181_next_right"}
        {spawn "startsmoke" "sadid_out_01" x}
        {delay 0.1 {spawn "sadid1_irn_carrier" "sadid_out_01" x}}
    }
}
