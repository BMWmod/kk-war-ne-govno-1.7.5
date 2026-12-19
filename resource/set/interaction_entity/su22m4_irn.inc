{
 "su22m4_irn"
 {
  on spawn
  {add_view "rok_tail" "b8_fx_00" "flashbarrel00"}
  {add_view "rok_tail" "b8_fx_01" "flashbarrel01"}
  {add_view "rok_tail" "b8_fx_02" "flashbarrel02"}
  {add_view "rok_tail" "b8_fx_03" "flashbarrel03"}
  {add_view "rok_tail" "b8_fx_04" "flashbarrel04"}
  {add_view "rok_tail" "b8_fx_05" "flashbarrel05"}
  {add_view "rok_tail" "b8_fx_06" "flashbarrel06"}
  {add_view "rok_tail" "b8_fx_07" "flashbarrel07"}
  {add_view "rok_tail" "b8_fx_08" "flashbarrel08"}
  {add_view "rok_tail" "b8_fx_09" "flashbarrel09"}
  {add_view "rok_tail" "b8_fx_10" "flashbarrel10"}
  {add_view "rok_tail" "b8_fx_11" "flashbarrel11"}
  {add_view "rok_tail" "b8_fx_12" "flashbarrel12"}
  {add_view "rok_tail" "b8_fx_13" "flashbarrel13"}
  {add_view "rok_tail" "b8_fx_14" "flashbarrel14"}
  {add_view "rok_tail" "b8_fx_15" "flashbarrel15"}
  {add_view "rok_tail" "b8_fx_16" "flashbarrel16"}
  {add_view "rok_tail" "b8_fx_17" "flashbarrel17"}
  {add_view "rok_tail" "b8_fx_18" "flashbarrel18"}
  {add_view "rok_tail" "b8_fx_19" "flashbarrel19"}
  {add_view "rok_tail" "b8_fx_20" "flashbarrel20"}
  {add_view "rok_tail" "b8_fx_21" "flashbarrel21"}
  {add_view "rok_tail" "b8_fx_22" "flashbarrel22"}
  {add_view "rok_tail" "b8_fx_23" "flashbarrel23"}
  {add_view "rok_tail" "b8_fx_24" "flashbarrel24"}
  {add_view "rok_tail" "b8_fx_25" "flashbarrel25"}
  {add_view "rok_tail" "b8_fx_26" "flashbarrel26"}
  {add_view "rok_tail" "b8_fx_27" "flashbarrel27"}
  {add_view "rok_tail" "b8_fx_28" "flashbarrel28"}
  {add_view "rok_tail" "b8_fx_29" "flashbarrel29"}
  {add_view "rok_tail" "b8_fx_30" "flashbarrel30"}
  {add_view "rok_tail" "b8_fx_31" "flashbarrel31"}
  {add_view "rok_tail" "b8_fx_32" "flashbarrel32"}
  {add_view "rok_tail" "b8_fx_33" "flashbarrel33"}
  {add_view "rok_tail" "b8_fx_34" "flashbarrel34"}
  {add_view "rok_tail" "b8_fx_35" "flashbarrel35"}
  {add_view "rok_tail" "b8_fx_36" "flashbarrel36"}
  {add_view "rok_tail" "b8_fx_37" "flashbarrel37"}
  {add_view "rok_tail" "b8_fx_38" "flashbarrel38"}
  {add_view "rok_tail" "b8_fx_39" "flashbarrel39"}
  {add_view "flash_cannon_big" "aa_out_00" "aa_out_00"}
  {add_view "flash_cannon_big" "aa_out_01" "aa_out_01"}
  {add_view "flash_gun_big" "flashbarrel1" "nr30_00"}
  {add_view "flash_gun_big" "flashbarrel1" "nr30_01"}
 }
 {
  on "link_engine_effects" overload
  {add_view "airstream_exhaust" "engine_exhaust" "engine_exhaust"}
  {add_view "turbovent_overburn" "engine_overburn" "engine_exhaust"}
  ("link_damage_sound_rus")
 }
 ("air_nar_launcher" weapon(nar1) flashbarrel(b8_fx_))
 ("air_gliding_bomber" weapon(bomber) bomb(simorgh_irn_impactor) bomber(release_) speed(36) spread(1))
 ("air_multibarrel_launcher" weapon(ptur2) shooter(aa_out_) missile(r60_su25) flashbarrel(aa_out_))
}

{
 "simorgh_irn_case"
 {on "dispence" overload
  {volumes disable all}
  {spawn "rbk250_cluster"}
  {spawn "aero_die_particle"}
  {delete}
 }
}
{
    "bina_irn_release"
    {on fire "ptur1" overload
        ("low_speed_bullet")
        ("cw_check_shooting" weap_id(ptur1))
        {tags remove "launch_00"}
        {tags remove "launch_01"}
        {tags remove "launch_02"}
        {tags remove "launch_03"}
        {if name "00" {call "drop_00"}
         else name "01" {call "drop_01"}
         else tagged "next_ptur1_right" {call "drop_01"}
         else {call "drop_00"}
        }
    }
    {on "drop_00"
        {tags add "next_ptur1_right"}
        {tags add "launch_00"}
        {spawn "bina_irn_guided_00" "bina_out_00" x}
        {kill_delay "clear_launch_00"}
        {delay 2.0 "clear_launch_00" {tags remove "launch_00"}}
    }
    {on "drop_01"
        {tags remove "next_ptur1_right"}
        {tags add "launch_01"}
        {spawn "bina_irn_guided_01" "bina_out_01" x}
        {kill_delay "clear_launch_01"}
        {delay 2.0 "clear_launch_01" {tags remove "launch_01"}}
    }
}
{
    "bina_irn_guided"
    {
        on "on_spawn_custom"
        {weapon_work "targeting_sys" 0}
        {weapon_work "targeting_sys_anti_jamming" 1}
        {impulse up -0.5 forward 42 com}
        {constrain_velocity 60}
        {delay 0.1
            {with_linked_entity "missile"
                {add_view "proj_jet_small" "bina_jet" "tail"}
                {view start "bina_jet"}
            }
        }
        {delay 0.4 {volumes "body" enable contact}}
        {delay 2 {with_linked_entity "missile" {view stop "bina_jet"}}}
        {gravity 0}
        {delay 0.2 {ik_enable "gun_rot" 1} {ik_enable "gun" 1}}
        {delay 0.4 {call "check_bina_height"}}
        {delay 10 {call "fall"}}
    }
    ("proj_impulse_movement" cont_impulse(50) main_impulse(168) const_vel(60))
    {on "check_bina_height"
        {if tagged "moving"
            {if not tagged "stuff_detonate"
                {if altitude 0.45
                    {delay 0.05 {call "check_bina_height"}}
                 else {call "stuff_detonate"}}
            }
        }
    }
    {on ground_hit {call "stuff_detonate"}}
}
