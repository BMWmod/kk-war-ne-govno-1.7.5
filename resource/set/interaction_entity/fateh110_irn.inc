{
    "fateh110_irn"
    ("maz_sound")
    {on spawn
        {add_view "exhaust_dark_small" "exhaust" "FXsmoke1"}
    }
    {on fire "gun" overload
        ("cw_check_shooting" weap_id(gun))
        {spawn "startsmoke_big" "tail00" x}
        {spawn "startsmoke" "muzzle00" x}
        {spawn "dust_shot_big_2" "basis"}
        {ani_play "fire"}
    }
}
