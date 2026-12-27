{
    "alba_eleron_launch"
    {on spawn {tags add "cannon_proj"}}
    {on fire "gun" overload
        {ani_play "fire" callback}
        ("cw_check_shooting" weap_id(gun))
    }
    {on animation_end "fire"
        {spawn "alba_eleron_air" "foresight1" x}
    }
}
{
    "alba_shahed_rail"
    {on spawn
        {tags add "cannon_proj"}
    }
    {on fire "gun" overload
        {ani_play "fire" callback}
        ("cw_check_shooting" weap_id(gun))
    }
    {on animation_end "fire"
        {spawn "alba_shahed_rail_air" "spawn_level" x}
    }
}
