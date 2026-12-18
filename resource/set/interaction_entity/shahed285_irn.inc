{
 "shahed285_irn"
 {on spawn
  {add_view "flash_zenit" "flashbarrel1" "foresight1"}
  {add_view "smoke_zenit" "zenite_smoke" "foresight1"}
  {add_view "zenit_gilz" "shell" "fx_shell"}
  {add_view "exhaust_dark" "engine_steam1" "fxsmoke1"}
  {add_view "exhaust_dark" "engine_steam2" "fxsmoke2"}
  ("link_damage_sound_usa")
  {add_view "rok_tail" "sh285_l00" "shooter_l00"}
  {add_view "rok_tail" "sh285_l01" "shooter_l01"}
  {add_view "rok_tail" "sh285_l02" "shooter_l02"}
  {add_view "rok_tail" "sh285_l03" "shooter_l03"}
  {add_view "rok_tail" "sh285_l04" "shooter_l04"}
  {add_view "rok_tail" "sh285_l05" "shooter_l05"}
  {add_view "rok_tail" "sh285_l06" "shooter_l06"}
  {add_view "rok_tail" "sh285_r00" "shooter_r00"}
  {add_view "rok_tail" "sh285_r01" "shooter_r01"}
  {add_view "rok_tail" "sh285_r02" "shooter_r02"}
  {add_view "rok_tail" "sh285_r03" "shooter_r03"}
  {add_view "rok_tail" "sh285_r04" "shooter_r04"}
  {add_view "rok_tail" "sh285_r05" "shooter_r05"}
  {add_view "rok_tail" "sh285_r06" "shooter_r06"}
 }
 {on "add_movement_sound" overload
  {link_sound "fly" "vehicle/helicopter/AH-1Zengine"}
  {link_sound "engine_start" "vehicle/helicopter/AH-1Zen_start"}
  {link_sound "engine_work" "vehicle/helicopter/en_work"}
  {link_sound "engine_stop" "vehicle/helicopter/AH-1Zen_stop"}
 }
 {on "tear_propeller_up1" {bone cut "propeller_work"}}
 {on fire "nar1" overload
  {inherited}
  {ani_play "launch1"}
  {spawn "startsmoke" inv_normal}
  {if name "00" {view start "sh285_l00"} {delay 0.42 {view pause "sh285_l00"}}
   else name "01" {view start "sh285_l01"} {delay 0.42 {view pause "sh285_l01"}}
   else name "02" {view start "sh285_l02"} {delay 0.42 {view pause "sh285_l02"}}
   else name "03" {view start "sh285_l03"} {delay 0.42 {view pause "sh285_l03"}}
   else name "04" {view start "sh285_l04"} {delay 0.42 {view pause "sh285_l04"}}
   else name "05" {view start "sh285_l05"} {delay 0.42 {view pause "sh285_l05"}}
   else name "06" {view start "sh285_l06"} {delay 0.42 {view pause "sh285_l06"}}
  }
 }
 {on fire "nar2" overload
  {inherited}
  {ani_play "launch2"}
  {spawn "startsmoke" inv_normal}
  {if name "00" {view start "sh285_r00"} {delay 0.42 {view pause "sh285_r00"}}
   else name "01" {view start "sh285_r01"} {delay 0.42 {view pause "sh285_r01"}}
   else name "02" {view start "sh285_r02"} {delay 0.42 {view pause "sh285_r02"}}
   else name "03" {view start "sh285_r03"} {delay 0.42 {view pause "sh285_r03"}}
   else name "04" {view start "sh285_r04"} {delay 0.42 {view pause "sh285_r04"}}
   else name "05" {view start "sh285_r05"} {delay 0.42 {view pause "sh285_r05"}}
   else name "06" {view start "sh285_r06"} {delay 0.42 {view pause "sh285_r06"}}
  }
 }
}
