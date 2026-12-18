{
 "pirooz_irn_launch"
    {on spawn
        {tags add "irn_paint_pending"}
        {delay 0.4
            {if tagged "irn_snow"
                {tex_mod "pirooz_irn_w"}
             else terrain_fx "snow"
                {tex_mod "pirooz_irn_w"}
             else tex_mod "winter" "snow" "win" "win1" "win2" "win3"
                {tex_mod "pirooz_irn_w"}
             else rand 0.75
                {if rand 0.5
                    {tex_mod "pirooz_irn_s"}
                 else
                    {tex_mod "pirooz_irn_g"}
                }
            }
            {tags remove "irn_paint_pending"}
            {tags remove "irn_snow"}
        }
    }
 {on fire "gun"
  {if name "00"
   {spawn "startsmoke" "tail00" x}
   {spawn "startsmoke" "muzzle00" x}
   {delay 0.03 {spawn "9m133_1_cm_carrier" "shooter00" x}}
  else name "01"
   {spawn "startsmoke" "tail01" x}
   {spawn "startsmoke" "muzzle01" x}
   {delay 0.03 {spawn "9m133_1_cm_carrier" "shooter01" x}}
  else name "02"
   {spawn "startsmoke" "tail02" x}
   {spawn "startsmoke" "muzzle02" x}
   {delay 0.03 {spawn "9m133_1_cm_carrier" "shooter02" x}}
  else name "03"
   {spawn "startsmoke" "tail03" x}
   {spawn "startsmoke" "muzzle03" x}
   {delay 0.03 {spawn "9m133_1_cm_carrier" "shooter03" x}}
  }
 }
}
