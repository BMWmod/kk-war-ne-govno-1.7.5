{
    "shahed129_irn"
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
        {weapon_work "bomber" 0} {weapon_work "bomber1" 0}
        {call "fall"}
    }
    {on "update_weaponry" overload
        {inherited}
        {if not work "ptur" {weapon_work "bomber" 0} {weapon_work "bomber1" 0}}
        {if tagged "OLS_break"
            {ani_stop "ols_work"}
            {weapon_work "gun" 0}
            {weapon_work "bomber" 0} {weapon_work "bomber1" 0}
        }
    }
}
