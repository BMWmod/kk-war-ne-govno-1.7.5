{("CWPS_proj_2stage" missilename(shahed238_prr_irn) rotation(0) rand_move(0) smoke_vulnerable(0) decoyprob(0) range40plus(21) tail(none) eng_time(1))}
{"shahed238_prr_irn_carrier antirad"
 {on "link_effects" overload
  {tags add "cwps_extended_range"}
  {delay 0.1 {with_linked_entity "missile" {ani_play "move" loop}}}
 }
 {on "top_attack" overload}
 {on "spawn_second_stage" overload
  {spawn "shahed238_prr_irn_carrier" "missile_point" x
   {tags add "cwps_not_first_stage"}
   {delay 0.1 {tags remove "cwps_extended_range"}}
   {delay 0.2 {tags remove "cwps_extended_range"}}
   {delay 0.3 {tags remove "cwps_extended_range"}}
  }
  {with_linked_entity "missile" {delete}}
  {delete}
 }
}
{"shahed238_prr_irn_impactor"
 {on "detonate" overload
  {if altitude 0
   {spawn "proj_restrictor" "root" x}
   {delay 0.05 {stuff_detonate}}
   else
   {gravity 0}
   {impulse up 2}
   {call "underground_detonate"}
  }
 }
}
{"shahed238_prr_irn_impactor_link"
 {on "link_sound" overload
  {if linked
   {link_sound "fly" "vehicle/airborne/jet_engine_work"}
   {play_sound "fly" 1}
   {tags add "cwps_missile_minimap"}
  }
 }
}
