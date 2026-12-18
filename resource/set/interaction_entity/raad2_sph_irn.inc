{"raad2_sph_irn"
    ("T72_sound")
    ("zpu_params" gunner(gunner2) zpu_mgun(mgun) anim(into_hatch_high) pose(seat_gunner_stand))
    {on spawn
        {add_view "exhaust_dark" "engine_steam1" "FXsmoke1"}
        {add_view "smoke_zenit" "zenite_smoke" "foresight1"}
        {add_view "zenit_gilz" "shell_m1" "fxshell"}
        {add_view "flash_gun_big" "flashbarrel3" "Foresight4"}
    }
    {on fire "gun" overload
        ("cw_check_shooting" weap_id(gun))
        ("tank_gun")
        {ani_play "fire"}
        {spawn "dust_shot_big" "basis"}
        {spawn "canon_gaub_fire" "Foresight1" x}
    }
    {on fire "mgun"
        {view start "shell_m1"}
        {kill_delay "shell_m1"}
        {delay 0.2 "shell_m1" {view pause "shell_m1"}}
    }
}
