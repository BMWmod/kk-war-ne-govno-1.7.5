{
    "fath360_irn"
    ("maz_sound")
    {on spawn
        {add_view "exhaust_dark_small" "exhaust" "FXsmoke1"}
    }
    {on fire "gun" overload
        ("cw_check_shooting" weap_id(gun))
        {if name "00"
            {spawn "startsmoke_big" "tail00" x}
            {spawn "startsmoke" "muzzle00" x}
        else name "01"
            {spawn "startsmoke_big" "tail01" x}
            {spawn "startsmoke" "muzzle01" x}
        else name "02"
            {spawn "startsmoke_big" "tail02" x}
            {spawn "startsmoke" "muzzle02" x}
        else
            {spawn "startsmoke_big" "tail03" x}
            {spawn "startsmoke" "muzzle03" x}
        }
        {spawn "dust_shot_big_2" "basis"}
        {ani_play "fire"}
    }
}
