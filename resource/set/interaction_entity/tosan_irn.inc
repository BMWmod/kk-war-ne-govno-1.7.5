{
 "tosan_irn"
 {on spawn
  {add_view "flash_gun_big" "flashbarrel2" "foresight3"}
 }
 ("bmp1_sound")
 {on "init_burnout"
  {if rand 0.3
   {add_view "fire_ammo_burnout_barr1" "ammo_burnout1" "foresight1"}
   {add_view "fire_ammo_burnout_barr2" "ammo_burnout2" "foresight1"}
  }
 }
 {on fire "gun" ("tank_gun")
  {if tagged "no_power"
    {spawn "proj_probe" "foresight1" x {tags add "no_power"}}
   else
    {spawn "proj_probe" "foresight1" x}
  }
  {spawn "tank_canon_fire_3" "foresight1" x}
 }
 ("no_gilza_ejection")
}
