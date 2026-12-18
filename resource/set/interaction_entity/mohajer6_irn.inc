{
    "mohajer6_irn"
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
        {weapon_work "ptur" 0}
        {call "fall"}
    }
    {on "update_weaponry" overload
        {inherited}
        {if not work "ptur" {weapon_work "ptur" 0}}
        {if not work "OLS1"
            {ani_stop "ols_work"}
            {weapon_work "gun" 0}
            {weapon_work "ptur" 0}
        }
        {if not work "OLS"
            {ani_stop "ols_work"}
            {weapon_work "gun" 0}
            {weapon_work "ptur" 0}
        }
    }
    {on fire "ptur" overload
        ("low_speed_bullet")
        {if name "00" {call "m6_fire_left"}
         else name "01" {call "m6_fire_right"}
         else tagged "m6_next_right" {call "m6_fire_right"}
         else {call "m6_fire_left"}
        }
        ("cw_check_shooting" weap_id(ptur))
    }
    {on "m6_fire_left"
        {tags add "m6_next_right"}
        {spawn "startsmoke" "almas_out_00" x}
        {delay 0.1 {spawn "almas_irn_carrier" "almas_out_00" x}}
    }
    {on "m6_fire_right"
        {tags remove "m6_next_right"}
        {spawn "startsmoke" "almas_out_01" x}
        {delay 0.1 {spawn "almas_irn_carrier" "almas_out_01" x}}
    }
}
