{
 "kowsar_irn"
 ("air_multibarrel_launcher" weapon(ptur) shooter(aa_out_) missile(aim-9l) flashbarrel(aa_out_))
 {
  on spawn
  {add_view "flash_cannon_big" "aa_out_00" "aa_out_00"}
  {add_view "flash_cannon_big" "aa_out_01" "aa_out_01"}
  {add_view "flash_gun_big" "flashbarrel1" "m39_00"}
  {add_view "flash_gun_big" "flashbarrel1" "m39_01"}
  ("link_damage_sound_usa")
 }
 {
  on "u_w_electronics_damaged"
  {weapon_work "nar1" 0}
  {weapon_work "ptur" 0}
 }
 {
  on "u_w_hydrosystem_damaged"
  {weapon_work "gun" 0}
 }
}
{
    "fajr4_irn_release"
    {on fire "nar1" overload
        ("low_speed_bullet")
        ("cw_check_shooting" weap_id(nar1))
        {tags remove "launch_00"}
        {tags remove "launch_01"}
        {tags remove "launch_02"}
        {tags remove "launch_03"}
        {if name "00" {call "launch_fajr_00"}
         else name "01" {call "launch_fajr_01"}
         else tagged "next_nar1_right" {call "launch_fajr_01"}
         else {call "launch_fajr_00"}
        }
    }
    {on "launch_fajr_00"
        {tags add "next_nar1_right"}
        {tags add "launch_00"}
        {spawn "fajr4_irn_guided_00" "fajr_out_00" x}
        {kill_delay "clear_launch_00"}
        {delay 2.0 "clear_launch_00" {tags remove "launch_00"}}
    }
    {on "launch_fajr_01"
        {tags remove "next_nar1_right"}
        {tags add "launch_01"}
        {spawn "fajr4_irn_guided_01" "fajr_out_01" x}
        {kill_delay "clear_launch_01"}
        {delay 2.0 "clear_launch_01" {tags remove "launch_01"}}
    }
}
{
    "fajr4_irn_guided"
    {
        on "on_spawn_custom"
        {weapon_work "targeting_sys" 0}
        {weapon_work "targeting_sys_anti_jamming" 1}
        {impulse up -0.5 forward 42 com}
        {constrain_velocity 60}
        {delay 0.1
            {with_linked_entity "missile"
                {add_view "proj_jet_small" "fajr_jet" "tail"}
                {view start "fajr_jet"}
            }
        }
        {delay 0.4 {volumes "body" enable contact}}
        {delay 2 {with_linked_entity "missile" {view stop "fajr_jet"}}}
        {gravity 0}
        {delay 0.2 {ik_enable "gun_rot" 1} {ik_enable "gun" 1}}
        {delay 0.4 {call "check_fajr_height"}}
        {delay 10 {call "fall"}}
    }
    ("proj_impulse_movement" cont_impulse(50) main_impulse(12) const_vel(60))
    {on "check_fajr_height"
        {if tagged "moving"
            {if not tagged "stuff_detonate"
                {if altitude 0.45
                    {delay 0.05 {call "check_fajr_height"}}
                 else {call "stuff_detonate"}}
            }
        }
    }
    {on ground_hit {call "stuff_detonate"}}
}
