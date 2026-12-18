{"bmp2_sadid_irn"
    {on spawn
        {add_view "flash_gun_big" "flashbarrel3" "Foresight5"}
        {add_view "BMP2_canon_fire" "flashbarrel1" "Foresight1"}
    }
    ("bmp1_sound")
    {on fire "mgun" overload
        {view start "flashbarrel3"}
        ("cw_check_shooting" weap_id(mgun))
    }
    ("30mm_2a42")
    {on fire "gun2" overload
        {spawn "startsmoke" "sd_exhaust" x}
        {delay 0.1 {spawn "sadid365_carrier" "sd_launch" x}}
        ("cw_check_shooting" weap_id(gun2))
    }
}
