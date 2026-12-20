{"qader_irn"
    ("maz_sound")
    {on spawn {add_view "exhaust_dark_small" "exhaust" "FXsmoke1"}}
    {on fire "gun" overload
        ("low_speed_bullet")
        {if name "01"
            {tags remove "launch_00"} {tags add "launch_01"}
            {delay 2 {tags remove "launch_01"}}
            {bone hide "rocket01"}
            {delay 240 "qader_reload"
                {bone show "rocket00"}
                {bone show "rocket01"}
            }
            {spawn "startsmoke_big" "tail01" x}
            {spawn "startsmoke" "muzzle01" x}
            {delay 0.1 {spawn "qader_irn_01_carrier" "qader_start01" x}}
         else
            {kill_delay "qader_reload"}
            {tags remove "launch_01"} {tags add "launch_00"}
            {delay 2 {tags remove "launch_00"}}
            {bone hide "rocket00"}
            {spawn "startsmoke_big" "tail00" x}
            {spawn "startsmoke" "muzzle00" x}
            {delay 0.1 {spawn "qader_irn_carrier" "qader_start" x}}
        }
        ("cw_check_shooting" weap_id(gun))
    }
}

; Both launch slots own a separate ground pointer.
{"qader_irn_marker"
 {on spawn {delay 23 {delete}}}
}

