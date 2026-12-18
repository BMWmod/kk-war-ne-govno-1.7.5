{"m110_irn"
    ("paladin_sound")
    {on spawn
        {ani_wind "set" end}
        {add_view "exhaust_dark" "engine_steam1" "fxsmoke1"}
        {add_view "flash_gun_big" "m110_flash" "fx_muzzle"}
        {add_view "smoke_zenit" "m110_smoke" "fx_muzzle"}
    }
    {on move on {ani_play "set" -1 resume}}
    {on move off {ani_play "set" +1 resume}}
    {on fire "gun"
        {view start "m110_flash"}
        {spawn "canon_gaub_fire" "fx_muzzle" x}
        {spawn "dust_shot_big" "basis"}
        {delay 0.16
            {view pause "m110_flash"}
            {view start "m110_smoke"}
        }
        {delay 2.1 {view pause "m110_smoke"}}
    }
}
