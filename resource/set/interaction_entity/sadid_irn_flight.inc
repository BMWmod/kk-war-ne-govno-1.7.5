{
    "sadid_irn_guided"
    {
        on "on_spawn_custom"
        {weapon_work "targeting_sys" 0}
        {weapon_work "targeting_sys_anti_jamming" 1}
        {impulse up -0.5 0.4 forward 28 3 com}
        {constrain_velocity 60}
        {gravity 0.2}
        {delay 0.2 {ik_enable "gun_rot" 1} {ik_enable "gun" 1}}
        {delay 1.6 {call "check_sadid_height"}}
        {delay 23 {call "fall"}}
    }
    ("proj_impulse_movement" cont_impulse(50) main_impulse(110) const_vel(60))
    {on "check_sadid_height"
        {if tagged "moving"
            {if altitude 0.6
                {delay 0.05 {call "check_sadid_height"}}
             else {call "stuff_detonate"}}
        }
    }
    {on ground_hit {call "stuff_detonate"}}
}
