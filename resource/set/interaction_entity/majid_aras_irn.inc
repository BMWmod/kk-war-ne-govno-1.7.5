{
 "majid_aras_irn"
 {on spawn {ani_wind "outriggers" end}}
 {on move on {ani_play "outriggers" -1 resume}}
 {on move off {ani_play "outriggers" +1 resume}}
 {on fire "gun"
  {if name "00"
   {spawn "startsmoke" "tail00" x}
   {spawn "startsmoke" "muzzle00" x}
   {delay 0.1 {spawn "majid_ad08_irn_carrier" "shooter00" x}}
  else name "01"
   {spawn "startsmoke" "tail01" x}
   {spawn "startsmoke" "muzzle01" x}
   {delay 0.1 {spawn "majid_ad08_irn_carrier" "shooter01" x}}
  else name "02"
   {spawn "startsmoke" "tail02" x}
   {spawn "startsmoke" "muzzle02" x}
   {delay 0.1 {spawn "majid_ad08_irn_carrier" "shooter02" x}}
  else name "03"
   {spawn "startsmoke" "tail03" x}
   {spawn "startsmoke" "muzzle03" x}
   {delay 0.1 {spawn "majid_ad08_irn_carrier" "shooter03" x}}
  }
 }
}
