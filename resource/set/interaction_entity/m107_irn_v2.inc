;M107 with the new model (2026-12-23): the entry of m107_irn, same ready delay after a drive
{"m107_irn_v2"
    ("paladin_sound")
    {on spawn
        {ani_wind "dig" end}
        {set "m107_irn_ready" 1}
        {add_view "exhaust_dark" "engine_steam1" "fxsmoke1"}
        {add_view "flash_cannon_medium" "m107_flash" "m107_muzzle"}
        {add_view "smoke_zenit" "m107_smoke" "m107_muzzle"}
    }
    {on move on
        {kill_delay "m107_irn_wait"}
        {set "m107_irn_ready" 0}
        {weapon_work "gun" 0}
        {ani_play "dig" -1 resume}
    }
    {on move off
        {kill_delay "m107_irn_wait"}
        {set "m107_irn_ready" 0}
        {weapon_work "gun" 0}
        {ani_play "dig" +1 resume}
        {delay 2.1 "m107_irn_wait"
            {set "m107_irn_ready" 1}
            {call "m107_irn_check"}
        }
    }
    {on operatable on {call "m107_irn_check"}}
    {on crew in {delay 0.1 {call "m107_irn_check"}}}
    {on "m107_irn_check"
        {if "m107_irn_ready"
            {if operatable {weapon_work "gun" 1}}
         else {weapon_work "gun" 0}}
    }
    {on fire "gun"
        {ani_wind "fire" begin}
        {ani_play "fire"}
        {spawn "canon_gaub_fire" "m107_muzzle" x}
        {spawn "dust_shot_big" "basis"}
        {view start "m107_flash"}
        {delay 0.16
            {view pause "m107_flash"}
            {view start "m107_smoke"}
        }
        {delay 2.16 {view pause "m107_smoke"}}
    }
}
