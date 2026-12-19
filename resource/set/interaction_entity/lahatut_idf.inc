; Lahatut TOW (2026-12-19): the TOW weapon only fires the invisible guidance pointer;
; the missile itself is spawned here, as in ah1j_irn.inc (same weapon ah1j_tow_*_irn)
{
 "lahatut_tow_idf"
 {on spawn
  {add_view "flash_cannon_big" "flashbarrel2" "foresight2"}
  {add_view "flash_cannon_big" "flashbarrel3" "foresight3"}
 }
 {on fire "ptur1" overload
  ("low_speed_bullet")
  ("cw_check_shooting" weap_id(ptur1))
  {view start "flashbarrel3"}
  {spawn "startsmoke" "foresight3" x}
  {spawn "tow_carrier" "foresight3" x}
  {delay 0.42 {view pause "flashbarrel3"}}
 }
 {on fire "ptur2" overload
  ("low_speed_bullet")
  ("cw_check_shooting" weap_id(ptur2))
  {view start "flashbarrel2"}
  {spawn "startsmoke" "foresight2" x}
  {spawn "tow_carrier" "foresight2" x}
  {delay 0.42 {view pause "flashbarrel2"}}
 }
}
