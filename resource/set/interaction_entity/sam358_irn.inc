{
 "sam358_irn"
 {on spawn {ani_wind "outriggers" end}}
 {on move on {ani_play "outriggers" -1}}
 {on move off {ani_play "outriggers" +1}}
 {on fire "gun"
  {if name "00"
   {spawn "startsmoke" "tail00" x}
   {spawn "startsmoke" "muzzle00" x}
   {delay 0.1 {spawn "sam358_irn_carrier" "shooter00" x}}
  else name "01"
   {spawn "startsmoke" "tail01" x}
   {spawn "startsmoke" "muzzle01" x}
   {delay 0.1 {spawn "sam358_irn_carrier" "shooter01" x}}
  }
 }
}
