{"soumar_irn"
    ("maz_sound")
    {on spawn {add_view "exhaust_dark_small" "exhaust" "FXsmoke1"}}
    {on fire "gun" overload
        ("low_speed_bullet")
        {if name "01"
            {tags remove "launch_00"} {tags add "launch_01"}
            {delay 2 {tags remove "launch_01"}}
            {bone hide "rocket01"}
            {delay 240 "soumar_reload"
                {bone show "rocket00"}
                {bone show "rocket01"}
            }
            {spawn "startsmoke_big" "tail01" x}
            {spawn "startsmoke" "muzzle01" x}
            {delay 0.1 {spawn "soumar_irn_01_carrier" "soumar_start01" x}}
         else
            {kill_delay "soumar_reload"}
            {tags remove "launch_01"} {tags add "launch_00"}
            {delay 2 {tags remove "launch_00"}}
            {bone hide "rocket00"}
            {spawn "startsmoke_big" "tail00" x}
            {spawn "startsmoke" "muzzle00" x}
            {delay 0.1 {spawn "soumar_irn_carrier" "soumar_start" x}}
        }
        ("cw_check_shooting" weap_id(gun))
    }
}

; Both launch slots own a separate ground pointer.
{"soumar_irn_marker"
 {on spawn {delay 23 {delete}}}
}

{"soumar_marker_00"
 {on overlap begin overload
  {if effector "soumar_channel_00"
   {with_effector {call "top_attack"}}
   ; The marker expires on its own. The effector must survive the final dive.
  }
 }
}
{"soumar_marker_01"
 {on overlap begin overload
  {if effector "soumar_channel_01"
   {with_effector {call "top_attack"}}
   ; The marker expires on its own. The effector must survive the final dive.
  }
 }
}
