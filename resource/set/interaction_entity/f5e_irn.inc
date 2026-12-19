{
 "f5e_irn"
 ("air_multibarrel_launcher" weapon(ptur) shooter(aa_out_) missile(aim-9l) flashbarrel(aa_out_))
 {
  on spawn
  {add_view "flash_cannon_big" "aa_out_00" "aa_out_00"}
  {add_view "flash_cannon_big" "aa_out_01" "aa_out_01"}
  {add_view "flash_gun_big" "flashbarrel1" "m39_00"}
  {add_view "flash_gun_big" "flashbarrel1" "m39_01"}
  {add_view "rok_tail" "ffar_fx_00" "flashbarrel00"}
  {add_view "rok_tail" "ffar_fx_01" "flashbarrel01"}
  {add_view "rok_tail" "ffar_fx_02" "flashbarrel02"}
  {add_view "rok_tail" "ffar_fx_03" "flashbarrel03"}
  {add_view "rok_tail" "ffar_fx_04" "flashbarrel04"}
  {add_view "rok_tail" "ffar_fx_05" "flashbarrel05"}
  {add_view "rok_tail" "ffar_fx_06" "flashbarrel06"}
  {add_view "rok_tail" "ffar_fx_07" "flashbarrel07"}
  {add_view "rok_tail" "ffar_fx_08" "flashbarrel08"}
  {add_view "rok_tail" "ffar_fx_09" "flashbarrel09"}
  {add_view "rok_tail" "ffar_fx_10" "flashbarrel10"}
  {add_view "rok_tail" "ffar_fx_11" "flashbarrel11"}
  {add_view "rok_tail" "ffar_fx_12" "flashbarrel12"}
  {add_view "rok_tail" "ffar_fx_13" "flashbarrel13"}
  {add_view "rok_tail" "ffar_fx_14" "flashbarrel14"}
  {add_view "rok_tail" "ffar_fx_15" "flashbarrel15"}
  {add_view "rok_tail" "ffar_fx_16" "flashbarrel16"}
  {add_view "rok_tail" "ffar_fx_17" "flashbarrel17"}
  {add_view "rok_tail" "ffar_fx_18" "flashbarrel18"}
  {add_view "rok_tail" "ffar_fx_19" "flashbarrel19"}
  {add_view "rok_tail" "ffar_fx_20" "flashbarrel20"}
  {add_view "rok_tail" "ffar_fx_21" "flashbarrel21"}
  {add_view "rok_tail" "ffar_fx_22" "flashbarrel22"}
  {add_view "rok_tail" "ffar_fx_23" "flashbarrel23"}
  {add_view "rok_tail" "ffar_fx_24" "flashbarrel24"}
  {add_view "rok_tail" "ffar_fx_25" "flashbarrel25"}
  {add_view "rok_tail" "ffar_fx_26" "flashbarrel26"}
  {add_view "rok_tail" "ffar_fx_27" "flashbarrel27"}
  {add_view "rok_tail" "ffar_fx_28" "flashbarrel28"}
  {add_view "rok_tail" "ffar_fx_29" "flashbarrel29"}
  {add_view "rok_tail" "ffar_fx_30" "flashbarrel30"}
  {add_view "rok_tail" "ffar_fx_31" "flashbarrel31"}
  {add_view "rok_tail" "ffar_fx_32" "flashbarrel32"}
  {add_view "rok_tail" "ffar_fx_33" "flashbarrel33"}
  {add_view "rok_tail" "ffar_fx_34" "flashbarrel34"}
  {add_view "rok_tail" "ffar_fx_35" "flashbarrel35"}
  {add_view "rok_tail" "ffar_fx_36" "flashbarrel36"}
  {add_view "rok_tail" "ffar_fx_37" "flashbarrel37"}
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
 ("air_nar_launcher" weapon(nar1) flashbarrel(ffar_fx_))
}
