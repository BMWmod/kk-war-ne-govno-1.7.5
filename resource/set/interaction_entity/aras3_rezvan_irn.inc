{
 "aras3_rezvan_irn"
 {on fire "gun" overload
  {ani_play "fire"}
  {if name "00"
   {spawn "startsmoke" "shooter00" x}
   {spawn "startsmoke" "tail00" x}
   {spawn "aras3_rezvan_irn_air" "launch00" x}
  else name "01"
   {spawn "startsmoke" "shooter01" x}
   {spawn "startsmoke" "tail01" x}
   {spawn "aras3_rezvan_irn_air" "launch01" x}
  else name "02"
   {spawn "startsmoke" "shooter02" x}
   {spawn "startsmoke" "tail02" x}
   {spawn "aras3_rezvan_irn_air" "launch02" x}
  else name "03"
   {spawn "startsmoke" "shooter03" x}
   {spawn "startsmoke" "tail03" x}
   {spawn "aras3_rezvan_irn_air" "launch03" x}
  else name "04"
   {spawn "startsmoke" "shooter04" x}
   {spawn "startsmoke" "tail04" x}
   {spawn "aras3_rezvan_irn_air" "launch04" x}
  }
 }
}
