{
    "shahed238_prr_irn"
    {on spawn
        {tags add "cannon_proj"}
    }
    {on fire "gun" overload
        {ani_play "fire" callback}
        ("cw_check_shooting" weap_id(gun))
    }
    {on animation_end "fire"
        {spawn "shahed238_prr_irn_air" "spawn_level" x}
    }
}
