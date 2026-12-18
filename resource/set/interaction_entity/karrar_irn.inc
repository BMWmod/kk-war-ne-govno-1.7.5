{
    "karrar_irn tank"
    {
        on spawn
        {
            add_view "exhaust_dark" "engine_steam1" "fxsmoke1"
        }
        {
            add_view "flash_gun_small" "kar_remote" "foresight3"
        }
        {
            add_view "flash_gun_small" "kar_coax" "foresight5"
        }
    }
    ("T72_sound")
    ("2a46_type_gun")
    {
        on fire "mgun" overload
        {
            view start "kar_remote"
        }
        ("cw_check_shooting" weap_id(mgun))
    }
    {
        on fire "mgun2" overload
        {
            view start "kar_coax"
        }
        ("cw_check_shooting" weap_id(mgun2))
    }
    ("smokegun_nospread" smokegun(mgun20))
    ("smokegun_nospread" smokegun(mgun21))
}
