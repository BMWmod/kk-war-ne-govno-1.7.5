{
    "zelzal2_irn" ("Kamaz_sound")
    {on spawn {ani_wind "outriggers" end}}
    {on move on {ani_play "outriggers" -1 resume}}
    {on move off {ani_play "outriggers" +1 resume}}
    {on ik begin "turret" {play_sound "rotate_turret" 1}}
    {on ik end "turret" {stop_sound "rotate_turret"}}
    {on fire "gun" overload
        ("cw_check_shooting" weap_id(gun))
        {spawn "startsmoke" "muzzle00" x}
        {spawn "startsmoke_big" "tail00" x}

        {ani_play "fire"}
    }
}
