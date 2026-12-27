{("qader_cruise" impactor(alba_p15m_impactor) missilename(alba_p15m) rotation(0) rand_move(0) smoke_vulnerable(0) decoyprob(0) range80plus(40) tail(proj_jet) eng_time(5))
    ; Keep the model on one carrier during the dive.
    ("speed_normal" coeff(0.65))
    {on "launch_procedures"
        {delay 0.02
            {if not tagged "cwps_not_first_stage"
                {ani_play "sopka_rise" 0.73125}
                {with_linked_entity "missile" {ani_play "on_start" 0.73125}}
            }
        }
    }
    {on "top_attack" {delay 0.45 {call "detonate"}}}
    {on "destroyed_by_kaz" overload}
}



{("qader_cruise" impactor(alba_p15m_impactor) missilename(alba_p15m_01) rotation(0) rand_move(0) smoke_vulnerable(0) decoyprob(0) range80plus(40) tail(proj_jet) eng_time(5))
    ; Keep the model on one carrier during the dive.
    ("speed_normal" coeff(0.65))
    {on "launch_procedures"
        {delay 0.02
            {if not tagged "cwps_not_first_stage"
                {ani_play "sopka_rise" 0.73125}
                {with_linked_entity "missile" {ani_play "on_start" 0.73125}}
            }
        }
    }
    {on "top_attack" {delay 0.45 {call "detonate"}}}
    {on "destroyed_by_kaz" overload}
}



{"alba_p15m_contact"
    {on "detonate" overload
        {if not tagged "far15_spent"
            {tags add "far15_spent"}
            {volumes disable all}
            {spawn "proj_restrictor" "root" x}
            {stuff_detonate}
            {delete}
        }
    }
}
