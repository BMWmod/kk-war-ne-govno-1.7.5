{
 "su22m4_nasr_irn"
 {
  on spawn
  {add_view "flash_cannon_big" "Shooter_nasr_00" "Shooter_nasr_00"}
  {add_view "flash_cannon_big" "Shooter_nasr_01" "Shooter_nasr_01"}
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
 ("air_multibarrel_launcher" weapon(ptur2) shooter(aa_out_) missile(r60_su25) flashbarrel(aa_out_))
 {on fire "ptur4"
  {tags remove "launch_00"} {tags remove "launch_01"}
  {if name "00" {call "nasr_drop_00"}
   else name "01" {call "nasr_drop_01"}
   else tagged "nasr_right" {call "nasr_drop_01"}
   else {call "nasr_drop_00"}}
  ("cw_check_shooting" weap_id(ptur4))
 }
 {on "nasr_drop_00"
  {tags add "nasr_right"}
  {tags add "launch_00"}
  {spawn "startsmoke" "Shooter_nasr_00" x}
  {delay 0.1 {spawn "nasr_irn_carrier" "Shooter_nasr_00" x}}
  {view start "Shooter_nasr_00"}
  {delay 0.4 {view pause "Shooter_nasr_00"}}
  {delay 2 {tags remove "launch_00"}}
 }
 {on "nasr_drop_01"
  {tags remove "nasr_right"}
  {tags add "launch_01"}
  {spawn "startsmoke" "Shooter_nasr_01" x}
  {delay 0.1 {spawn "nasr_irn_01_carrier" "Shooter_nasr_01" x}}
  {view start "Shooter_nasr_01"}
  {delay 0.4 {view pause "Shooter_nasr_01"}}
  {delay 2 {tags remove "launch_01"}}
 }
}
