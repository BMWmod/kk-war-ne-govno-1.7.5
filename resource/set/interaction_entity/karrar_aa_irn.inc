{
    "karrar_aa_irn"
    {on spawn
        {add_view "flash_cannon_big" "majid_flash" "aam_shooter_00"}
    }
    {on "link_flare_fx" overload}
    {on "link_engine_effects" overload
        {add_view "airstream_exhaust" "engine_exhaust" "engine_exhaust"}
    }
    {on "eject_all" overload}
    {on "u_w_electronics_damaged"
        {weapon_work "ptur" 0}
        {call "fall"}
    }
    {on "update_weaponry" overload
        {inherited}
        {if tagged "karrar_aa_landing" {weapon_work "ptur" 0}}
        {if tagged "OLS_break" {weapon_work "ptur" 0}}
        {if tagged "karrar_aa_spent" {weapon_work "ptur" 0} {bone hide "aam_00"}}
    }
    {on fire "ptur" overload
        ("low_speed_bullet")
        {if not tagged "karrar_aa_spent"
            {tags add "karrar_aa_spent"}
            {bone hide "aam_00"}
            {view start "majid_flash"}
            {spawn "startsmoke" "aam_shooter_00" x}
            {delay 0.1 {spawn "majid_air_irn_carrier" "aam_shooter_00" x}}
            {delay 0.4 {view pause "majid_flash"}}
            {delay 0.2 {weapon_work "ptur" 0}}
        }
        ("cw_check_shooting" weap_id(ptur))
    }
    {on "landing" overload
        {if not "fall"
            {if not tagged "karrar_aa_landing"
                {tags add "karrar_aa_landing"}
                {weapon_work "ptur" 0}
                {call "karrar_aa_check_ground"}
            }
            else {inherited}
        }
    }
    {on "karrar_aa_check_ground"
        {if not dead
            {if not "fall"
                {if altitude 1
                    {delay 0.15 {call "karrar_aa_check_ground"}}
                    else {call "karrar_aa_touchdown"}
                }
            }
        }
    }
    {on ground_hit overload
        {if "fall" {inherited}
            else tagged "karrar_aa_landing" {call "karrar_aa_touchdown"}
            else tagged "karrar_aa_spent" {call "karrar_aa_touchdown"}
            else {inherited}
        }
    }
    {on "karrar_aa_touchdown"
        {if not tagged "karrar_aa_landed"
            {if not tagged "destroyed"
                {if not dead
                    {tags add "karrar_aa_landed"}
                    {weapon_work "ptur" 0}
                    {spawn "ex_air_norm" "body" x}
                    {call "karrar_aa_remove"}
                }
            }
        }
    }
    {on "karrar_aa_remove"
        {if not "fall"
            {if not tagged "destroyed"
                {if not dead
                    {delete}
                }
            }
        }
    }
}
