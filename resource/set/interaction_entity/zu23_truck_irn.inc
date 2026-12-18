{
 "zu23_truck_irn"
 {on spawn
  {link_sound "rotate_turret" "vehicle/turret/light_m1"}
  {add_view "circledust_norm2" "dust" "basis"}
  {add_view "light_flash_zenit" "light00" "muzzle00"}
  {add_view "flash_zenit" "flashbarrel00" "muzzle00"}
  {add_view "smoke_zenit" "smoke00" "muzzle00"}
  {add_view "zenit_gilz" "shell00" "fxshell00"}
  {add_view "light_flash_zenit" "light01" "muzzle01"}
  {add_view "flash_zenit" "flashbarrel01" "muzzle01"}
  {add_view "smoke_zenit" "smoke01" "muzzle01"}
  {add_view "zenit_gilz" "shell01" "fxshell01"}
 }
 {on fire "gun"
  {if name "00"
   {ani_play "fire00"}
   {view start "light00"}
   {view start "flashbarrel00"}
   {view start "shell00"}
   {view start "smoke00"}
   {delay 0.045 {view pause "light00"} {view pause "flashbarrel00"}}
   {delay 0.07 {view pause "shell00"}}
   {kill_delay "zu_smoke00"}
   {delay 0.15 "zu_smoke00" {view pause "smoke00"}}
  }
  {if name "01"
   {ani_play "fire01"}
   {view start "light01"}
   {view start "flashbarrel01"}
   {view start "shell01"}
   {view start "smoke01"}
   {delay 0.045 {view pause "light01"} {view pause "flashbarrel01"}}
   {delay 0.07 {view pause "shell01"}}
   {kill_delay "zu_smoke01"}
   {delay 0.15 "zu_smoke01" {view pause "smoke01"}}
  }
  {view start "dust"}
  {kill_delay "zu_dust"}
  {delay 0.06 "zu_dust" {view pause "dust"}}
 }
}
