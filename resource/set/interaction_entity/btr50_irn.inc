{
    "btr50_irn"
    ("bmp1_sound")
    {
        on "update_hatch_on_spawn" ("update_hatch" wind(true) place(gunner))
    }
    ("update_hatch_event" event(operatable on) place(gunner))
    ("update_hatch_event" event(operatable off) place(gunner))
    ("update_hatch_event" event(crew in) place(gunner))
    ("update_hatch_event" event(crew out) place(gunner))
    ("zpu_params" gunner(gunner) zpu_mgun(mgun) anim(into_hatch_high) pose(seat_gunner_stand))
}
