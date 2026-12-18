{"basij_at_finish"
 {on spawn
  {tags add "irn_paint_pending"}
  {delay 0.4
   {if tagged "irn_snow" {tex_mod "atend_w"}
    else terrain_fx "snow" {tex_mod "atend_w"}
    else tex_mod "winter" "snow" "win" "win1" "win2" "win3" {tex_mod "atend_w"}
    else rand 0.33333 {tex_mod "atend_g"}
    else rand 0.5 {tex_mod "atend_s"}
   }
   {tags remove "irn_paint_pending"}
   {tags remove "irn_snow"}
  }
 }
}