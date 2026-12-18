{
 "safir_m40_irn"
 {
  on fire "gun" overload
  {spawn "startsmoke" "muzzle_fx" x}
  {spawn "startsmoke" "tail" x}
  {if rand 0.5 {spawn "dust_shot_norm" "basis"}}
 }
}
