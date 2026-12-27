{"alba_rubezh"
    ("maz_sound")
    {on spawn {add_view "exhaust_dark_small" "exhaust" "FXsmoke1"}}
    ; The launcher controls rocket00/01 via fillingVisible, including late reloads.
    {on fire "gun" overload
        ("low_speed_bullet")
        {if name "01"
            {tags remove "launch_00"} {tags add "launch_01"}
            {delay 2 {tags remove "launch_01"}}
            {spawn "startsmoke_big" "tail01" x}
            {spawn "startsmoke" "muzzle01" x}
            {delay 0.1 {spawn "alba_p15m_01_carrier" "far15_start01" x}}
         else
            {tags remove "launch_01"} {tags add "launch_00"}
            {delay 2 {tags remove "launch_00"}}
            {spawn "startsmoke_big" "tail00" x}
            {spawn "startsmoke" "muzzle00" x}
            {delay 0.1 {spawn "alba_p15m_carrier" "far15_start" x}}
        }
        ("cw_check_shooting" weap_id(gun))
    }
}
; Both launch slots own a separate ground pointer.
{"alba_p15m_marker"
 {on spawn {delay 23 {delete}}}
}
