; Reuse the Cold War engineering effect. The vehicle itself turns towards the ordered point.
{
    "nso_ur77"
    ("bmp1_sound")
    {on spawn
        {add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
    }
    {on fire "gun"
        {call "ur77_raise"}
    }
    {on "ur77_raise"
        {ani_play "nso_ur77_deploy" 1 callback}
    }
    {on animation_end "nso_ur77_deploy"
        {if not able "exploded"
            {spawn "dust_shot_big_2" "basis"}
            {spawn "startsmoke_big" "foresight1"}
            {spawn "ur83p_charge" "basis" x}
            {delay 2.5
                {ani_play "nso_ur77_deploy" -1}
            }
        }
    }
}
