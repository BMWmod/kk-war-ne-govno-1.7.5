{
    "falaq2_irn" ("Kamaz_sound")
    {on ik begin "turret" {play_sound "rotate_turret" 1}}
    {on ik end "turret" {stop_sound "rotate_turret"}}
    (define "falaq2_irn_tube"
        name "%0"
        {spawn "startsmoke" "muzzle%0" x}
        {spawn "startsmoke_big" "tail%0" x}
    )
    {on fire "gun" overload
        ("cw_check_shooting" weap_id(gun))
        {
            if ("falaq2_irn_tube" args 00)
            else ("falaq2_irn_tube" args 01)
        }
        {spawn "dust_shot_big_2" "basis"}
        {ani_play "fire"}
    }
}
