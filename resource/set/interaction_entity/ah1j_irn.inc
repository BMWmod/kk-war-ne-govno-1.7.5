{
 "ah1j_irn"
 {on spawn
  {add_view "flash_cannon_big" "flashbarrel2" "foresight2"}
  {add_view "flash_cannon_big" "flashbarrel3" "foresight3"}
  {add_view "flash_zenit" "flashbarrel1" "foresight1"}
  {add_view "smoke_zenit" "zenite_smoke" "foresight1"}
  {add_view "autocannon_gilz" "shell" "fx_shell"}
  {add_view "exhaust_dark" "engine_steam1" "fxsmoke1"}
  {add_view "exhaust_dark" "engine_steam2" "fxsmoke2"}
  ("link_damage_sound_usa")
  {add_view "rok_tail" "ah1j_l00" "shooter_l00"}
  {add_view "rok_tail" "ah1j_l01" "shooter_l01"}
  {add_view "rok_tail" "ah1j_l02" "shooter_l02"}
  {add_view "rok_tail" "ah1j_l03" "shooter_l03"}
  {add_view "rok_tail" "ah1j_l04" "shooter_l04"}
  {add_view "rok_tail" "ah1j_l05" "shooter_l05"}
  {add_view "rok_tail" "ah1j_l06" "shooter_l06"}
  {add_view "rok_tail" "ah1j_l07" "shooter_l07"}
  {add_view "rok_tail" "ah1j_l08" "shooter_l08"}
  {add_view "rok_tail" "ah1j_l09" "shooter_l09"}
  {add_view "rok_tail" "ah1j_l10" "shooter_l10"}
  {add_view "rok_tail" "ah1j_l11" "shooter_l11"}
  {add_view "rok_tail" "ah1j_l12" "shooter_l12"}
  {add_view "rok_tail" "ah1j_l13" "shooter_l13"}
  {add_view "rok_tail" "ah1j_l14" "shooter_l14"}
  {add_view "rok_tail" "ah1j_l15" "shooter_l15"}
  {add_view "rok_tail" "ah1j_l16" "shooter_l16"}
  {add_view "rok_tail" "ah1j_l17" "shooter_l17"}
  {add_view "rok_tail" "ah1j_l18" "shooter_l18"}
  {add_view "rok_tail" "ah1j_r00" "shooter_r00"}
  {add_view "rok_tail" "ah1j_r01" "shooter_r01"}
  {add_view "rok_tail" "ah1j_r02" "shooter_r02"}
  {add_view "rok_tail" "ah1j_r03" "shooter_r03"}
  {add_view "rok_tail" "ah1j_r04" "shooter_r04"}
  {add_view "rok_tail" "ah1j_r05" "shooter_r05"}
  {add_view "rok_tail" "ah1j_r06" "shooter_r06"}
  {add_view "rok_tail" "ah1j_r07" "shooter_r07"}
  {add_view "rok_tail" "ah1j_r08" "shooter_r08"}
  {add_view "rok_tail" "ah1j_r09" "shooter_r09"}
  {add_view "rok_tail" "ah1j_r10" "shooter_r10"}
  {add_view "rok_tail" "ah1j_r11" "shooter_r11"}
  {add_view "rok_tail" "ah1j_r12" "shooter_r12"}
  {add_view "rok_tail" "ah1j_r13" "shooter_r13"}
  {add_view "rok_tail" "ah1j_r14" "shooter_r14"}
  {add_view "rok_tail" "ah1j_r15" "shooter_r15"}
  {add_view "rok_tail" "ah1j_r16" "shooter_r16"}
  {add_view "rok_tail" "ah1j_r17" "shooter_r17"}
  {add_view "rok_tail" "ah1j_r18" "shooter_r18"}
 }
 {on "add_movement_sound" overload
  {link_sound "fly" "vehicle/helicopter/AH-1Zengine"}
  {link_sound "engine_start" "vehicle/helicopter/AH-1Zen_start"}
  {link_sound "engine_work" "vehicle/helicopter/en_work"}
  {link_sound "engine_stop" "vehicle/helicopter/AH-1Zen_stop"}
 }
 {on "irn_rotors_stop" {ani_stop "ah1j_burst"} {tags remove "ah1j_firing"}}
 {on "tear_propeller_up1" {bone cut "propeller_work"}}
 {on fire "gun" overload
  {inherited}
  {kill_delay "ah1j_release"}
  {if not tagged "ah1j_firing"
   {tags add "ah1j_firing"}
   {ani_play "ah1j_burst" loop}
  }
  {delay 0.19 "ah1j_release"
   {tags remove "ah1j_firing"}
   {ani_stop "ah1j_burst"}
  }
 }
 {on fire "ptur1" overload
  ("low_speed_bullet")
  ("cw_check_shooting" weap_id(ptur1))
  {view start "flashbarrel3"}
  {spawn "startsmoke" "foresight3" x}
  {spawn "tow_carrier" "foresight3" x}
  {delay 0.42 {view pause "flashbarrel3"}}
 }
 {on fire "nar1" overload
  {inherited}
  {ani_play "ah1j_launch1"}
  {spawn "startsmoke" inv_normal}
  {if name "00" {view start "ah1j_l00"} {delay 0.42 {view pause "ah1j_l00"}}
   else name "01" {view start "ah1j_l01"} {delay 0.42 {view pause "ah1j_l01"}}
   else name "02" {view start "ah1j_l02"} {delay 0.42 {view pause "ah1j_l02"}}
   else name "03" {view start "ah1j_l03"} {delay 0.42 {view pause "ah1j_l03"}}
   else name "04" {view start "ah1j_l04"} {delay 0.42 {view pause "ah1j_l04"}}
   else name "05" {view start "ah1j_l05"} {delay 0.42 {view pause "ah1j_l05"}}
   else name "06" {view start "ah1j_l06"} {delay 0.42 {view pause "ah1j_l06"}}
   else name "07" {view start "ah1j_l07"} {delay 0.42 {view pause "ah1j_l07"}}
   else name "08" {view start "ah1j_l08"} {delay 0.42 {view pause "ah1j_l08"}}
   else name "09" {view start "ah1j_l09"} {delay 0.42 {view pause "ah1j_l09"}}
   else name "10" {view start "ah1j_l10"} {delay 0.42 {view pause "ah1j_l10"}}
   else name "11" {view start "ah1j_l11"} {delay 0.42 {view pause "ah1j_l11"}}
   else name "12" {view start "ah1j_l12"} {delay 0.42 {view pause "ah1j_l12"}}
   else name "13" {view start "ah1j_l13"} {delay 0.42 {view pause "ah1j_l13"}}
   else name "14" {view start "ah1j_l14"} {delay 0.42 {view pause "ah1j_l14"}}
   else name "15" {view start "ah1j_l15"} {delay 0.42 {view pause "ah1j_l15"}}
   else name "16" {view start "ah1j_l16"} {delay 0.42 {view pause "ah1j_l16"}}
   else name "17" {view start "ah1j_l17"} {delay 0.42 {view pause "ah1j_l17"}}
   else name "18" {view start "ah1j_l18"} {delay 0.42 {view pause "ah1j_l18"}}
  }
 }
 {on fire "ptur2" overload
  ("low_speed_bullet")
  ("cw_check_shooting" weap_id(ptur2))
  {view start "flashbarrel2"}
  {spawn "startsmoke" "foresight2" x}
  {spawn "tow_carrier" "foresight2" x}
  {delay 0.42 {view pause "flashbarrel2"}}
 }
 {on fire "nar2" overload
  {inherited}
  {ani_play "ah1j_launch2"}
  {spawn "startsmoke" inv_normal}
  {if name "00" {view start "ah1j_r00"} {delay 0.42 {view pause "ah1j_r00"}}
   else name "01" {view start "ah1j_r01"} {delay 0.42 {view pause "ah1j_r01"}}
   else name "02" {view start "ah1j_r02"} {delay 0.42 {view pause "ah1j_r02"}}
   else name "03" {view start "ah1j_r03"} {delay 0.42 {view pause "ah1j_r03"}}
   else name "04" {view start "ah1j_r04"} {delay 0.42 {view pause "ah1j_r04"}}
   else name "05" {view start "ah1j_r05"} {delay 0.42 {view pause "ah1j_r05"}}
   else name "06" {view start "ah1j_r06"} {delay 0.42 {view pause "ah1j_r06"}}
   else name "07" {view start "ah1j_r07"} {delay 0.42 {view pause "ah1j_r07"}}
   else name "08" {view start "ah1j_r08"} {delay 0.42 {view pause "ah1j_r08"}}
   else name "09" {view start "ah1j_r09"} {delay 0.42 {view pause "ah1j_r09"}}
   else name "10" {view start "ah1j_r10"} {delay 0.42 {view pause "ah1j_r10"}}
   else name "11" {view start "ah1j_r11"} {delay 0.42 {view pause "ah1j_r11"}}
   else name "12" {view start "ah1j_r12"} {delay 0.42 {view pause "ah1j_r12"}}
   else name "13" {view start "ah1j_r13"} {delay 0.42 {view pause "ah1j_r13"}}
   else name "14" {view start "ah1j_r14"} {delay 0.42 {view pause "ah1j_r14"}}
   else name "15" {view start "ah1j_r15"} {delay 0.42 {view pause "ah1j_r15"}}
   else name "16" {view start "ah1j_r16"} {delay 0.42 {view pause "ah1j_r16"}}
   else name "17" {view start "ah1j_r17"} {delay 0.42 {view pause "ah1j_r17"}}
   else name "18" {view start "ah1j_r18"} {delay 0.42 {view pause "ah1j_r18"}}
  }
 }
}
