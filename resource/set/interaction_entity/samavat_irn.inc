{
 "cannon samavat_irn"
 {
  on "add_movement_sound" overload
  {link_sound "rotate_turret" "vehicle/turret/light_m1"}
 }
 {
  on "init_gun" overload
  {add_view "light_flash_zenit" "flashbarrel" "foresight1"}
  {add_view "circledust_norm2" "dust" "basis"}
  {add_view "flash_zenit" "flashbarrel00" "shooter00"}
  {add_view "smoke_zenit" "smoke00" "shooter00"}
  {add_view "zenit_gilz" "shell00" "fxshell00"}
  {add_view "flash_zenit" "flashbarrel01" "shooter01"}
  {add_view "smoke_zenit" "smoke01" "shooter01"}
  {add_view "zenit_gilz" "shell01" "fxshell01"}
  {call "update_gun"}
 }
 {
  on fire "gun" overload
  {
   if name "00"
   {ani_play "fire00"}
   {view start "flashbarrel00"}
   {view start "shell00"}
   {view start "smoke00"}
   {delay 0.07 {view pause "flashbarrel00"} {view pause "shell00"}}
   {delay 0.15 {view pause "smoke00"}}
  }
  {
   if name "01"
   {ani_play "fire01"}
   {view start "flashbarrel01"}
   {view start "shell01"}
   {view start "smoke01"}
   {delay 0.07 {view pause "flashbarrel01"} {view pause "shell01"}}
   {delay 0.15 {view pause "smoke01"}}
  }
  {view start "flashbarrel"}
  {view start "dust"}
  {delay 0.06 {view pause "flashbarrel"} {view pause "dust"}}
 }
}
