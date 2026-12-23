{
    "hadid110_irn"
    {on spawn
        {tags add "cannon_proj"}
    }
    {on fire "gun2" overload
        {ani_play "fire" callback}
        ("cw_check_shooting" weap_id(gun2))
    }
    {on animation_end "fire"
        {spawn "hadid110_irn_air" "spawn_level" x}
    }
}
