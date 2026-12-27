{
    "alba_eleron_air"
    ; Keep the original relay, sensor, landing and parachute logic.
    ; Replace only the packed item returned to the ground.
    {on engine off overload
        {call "engine_stop"}
        {play_sound "engine_stop"}
        {if not chassis "airborne"
            {spawn "alba_eleron_ammo" "basis" x {impulse forward 3}}
            {delete}
        }
    }
}
{
    "alba_shahed_rail_air"
    ("loitering_aimed" missilename(alba_shahed_rail))
}
