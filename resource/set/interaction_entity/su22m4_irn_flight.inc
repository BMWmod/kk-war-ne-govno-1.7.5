{
    "yasin_irn_guided"
    {
        on "on_spawn_custom"
        {weapon_work "targeting_sys" 0}
        {weapon_work "targeting_sys_anti_jamming" 1}
        {impulse up -0.5 0.4 forward 28 3 com}
        {constrain_velocity 60}
        {delay 0.5 {with_linked_entity "missile" {ani_play "open_wing" 1.0}}}
        {gravity 0}
        {delay 0.2 {ik_enable "gun_rot" 1} {ik_enable "gun" 1}}
        {delay 1.6 {call "check_yasin_height"}}
        {delay 23 {call "fall"}}
    }
    ("proj_impulse_movement" cont_impulse(50) main_impulse(168) const_vel(60))
    {on "check_yasin_height"
        {if tagged "moving"
            {if not tagged "stuff_detonate"
                {if altitude 0.45
                    {delay 0.05 {call "check_yasin_height"}}
                 else {call "stuff_detonate"}}
            }
        }
    }
    {on ground_hit {call "stuff_detonate"}}
}
{
    "nasr_irn_flight"
    {
        on "on_spawn_custom"
        {impulse up -0.5 forward 36 com}
        {constrain_velocity 40}
        {delay 0.4
            {call "engine_start_effects"}
            {volumes "body" enable contact}
            {volumes "cont_vol" enable contact}
            {call "move"}
        }
        {delay 1.5 {call "engine_stop_booster_effects"}}
        {gravity 0.2}
        {delay 0.2 {ik_enable "gun_rot" 1} {ik_enable "gun" 1}}
        {delay 36
            {tags remove "moving"}
            {call "engine_stop_effects"}
            {gravity 50}
        }
    }
    {on "engine_stop_booster_effects" overload
        {with_linked_entity "missile" {view stop "proj_jet"} {view start "proj_jet_main"}}
    }
    ("proj_impulse_movement" cont_impulse(50) main_impulse(230) const_vel(40))
    {on ground_hit {call "stuff_detonate"}}
}
