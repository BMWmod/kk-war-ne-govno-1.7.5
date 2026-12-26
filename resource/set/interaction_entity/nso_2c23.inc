{
    "2c23"
    ("btr80_sound")
    ("smokegun_nospread" smokegun(mgun18))
    ("smokegun_nospread" smokegun(mgun19))
    {on fire "gun" overload
        ("cw_check_shooting" weap_id(gun))
        {ani_play "fire"}
        {spawn "dust_shot_big" "basis"}
        {spawn "canon_gaub_fire" "foresight1" x}
    }
}
